# Architecture

## Goals

1. DSP does not depend on the plugin format.
2. Wrapper code stays thin enough to audit in one sitting.
3. Parameter identifiers are stable across formats and versions.
4. The same engine serves CLAP, VST3, standalone, and later AAX.
5. GUI and audio processing are separate concerns.

## Layers

```
Host (CLAP / VST3 / standalone / AAX)
        │
   iPlug2 wrapper class            Source/Plugin/RobotVoice.*
        │   parameters, state, editor lifecycle
        ▼
   RobotVoiceProcessor            Source/DSP/*
        │   format-independent, iPlug2-free
        ▼
   Stages (ring modulation, …)    Source/DSP/*
```

`RobotVoiceProcessor` includes no iPlug2 header. That is what makes it testable
without a host and portable to a future AAX build without reconstruction.

## DSP architecture

The processor is a stage chain, even though it currently has one stage. A stage
is a unit with `Prepare`, `Reset`, and per-sample or per-block processing. The
chain order is fixed:

```
input → ring modulation → [formant] → [vocoder] → mix → output gain
```

Ring modulation:

```
carrier = sin(2π · phase)
wet     = x · (1 − depth + depth · carrier)
mixed   = x + (wet − x) · mix
out     = mixed · gain
```

Key properties:

- **Phase continuity.** One oscillator advances by `f / sampleRate` per sample
  and wraps in `[0, 1)`. Block boundaries never reset it, so concatenated
  blocks are bit-identical to one long block (tested).
- **One carrier for all channels.** Both channels multiply by the same carrier
  value, preserving inter-channel phase relationships. A per-channel phase
  offset would widen the image at the cost of mono compatibility; it is not
  enabled.
- **Smoothing.** Carrier, depth, mix and gain are one-pole smoothed over 10 ms
  and advanced per sample. Host automation is read once per block (Q10), which
  is sufficient because smoothing removes the steps.
- **Containment.** Non-finite input becomes zero; the output is checked again
  before writing. No denormal-specific handling is needed at these gain
  levels, but the cost of a flush-to-zero build flag is documented as a
  future option.

## Parameter architecture

Stable IDs in `Source/Parameters/ParameterIDs.h`:

| Index | ID | Type | Range | Mapping |
|---|---|---|---|---|
| 0 | `kCarrierHz` | double | 20–2000 | exponential |
| 1 | `kDepth` | double | 0–1 | linear |
| 2 | `kMix` | double | 0–1 | linear |
| 3 | `kOutputGain` | double | −24–12 dB | linear |

The indexes are part of the persisted state and must not be reordered. Adding
a parameter appends; removing one leaves a gap or bumps the state version.

## Plugin wrapper

`RobotVoice` derives from `iplug::Plugin` and does four things:

1. Declares parameters in the constructor.
2. Builds the editor through `BuildEditor` (UI layout lives in `Source/UI`).
3. Maps `OnParamChange` to processor setters.
4. Serializes state.

Nothing else. There is no DSP in the wrapper.

The class must qualify `iplug::Plugin` in the initializer list: with the CLAP
build, an unqualified `Plugin` can resolve to `clap::helpers::Plugin`, which is
a base of the CLAP helper, not of the plugin class.

## State

```
magic "RV1!" (uint32) | version (uint32) | parameter doubles
```

Unknown or newer state returns `-1`, which CLAP treats as a failed load. Without
that check the plugin accepted random bytes and clap-validator warned about it.

## Build strategy

- CMake ≥ 3.25 with presets (`linux-ninja`, `linux-debug`).
- iPlug2 is a pinned submodule; SDKs are fetched by `scripts/fetch-deps.sh`
  with explicit versions and are never committed.
- Targets: `RobotVoice-app`, `RobotVoice-clap`, `RobotVoice-vst3`, plus
  `robotvoice-dsp-tests`.
- Deployment is iPlug2's POST_BUILD copy to `~/.clap` and `~/.vst3`.
- CI: source guardrails, Linux build, CLAP validation, pluginval. macOS and
  Windows jobs are intentionally disabled until runners exist.

## Extension points

- New stage: add a class under `Source/DSP`, own it in the processor, place it
  in the chain, add parameters at the end of the enum.
- New format: add it to `FORMATS`; no DSP change.
- New editor: replace `BuildEditor`; no DSP change.

## Non-goals for 0.1.0

- Machine-learning voice conversion.
- Sample-accurate automation (the format support is inconsistent; smoothing
  covers the audible gap).
- Per-channel carrier offset.
- Bitcrushing, pitch shifting, saturation. Evaluated in
  `docs/audio-processing.md`.
