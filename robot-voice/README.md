# Robot Voice

A real-time ring-modulation voice effect, built as a reusable DSP engine behind
iPlug2 plugin wrappers. Linux CLAP and VST3 are the current targets; AAX is a
documented future target, not a claimed one.

**Version 0.1.0** — MIT licensed.

## Status

| Claim | Status |
|---|---|
| Linux CLAP builds | **Verified** (`cmake --build --preset linux-ninja`) |
| Linux VST3 builds | **Verified** |
| Standalone app builds and opens an X11 editor | **Verified** (runs under Xvfb) |
| DSP unit tests | **Verified** (9 test groups, green) |
| `clap-validator` | **Verified**: 36 passed, 0 failed, 0 warnings, 8 skipped |
| `pluginval` on the VST3 | **Verified**: SUCCESS |
| SoundCraft discovers the CLAP | **Verified** via SoundCraft's engine command |
| SoundCraft discovers the VST3 | **Verified** via SoundCraft's engine command |
| SoundCraft instantiates and processes audio | **Verified** by bounce comparison (see below) |
| GitHub Actions CI | **Verified**: run 48978523018, Linux build + CLAP validation + pluginval + guardrails |
| Plugin editor inside a DAW | **Not yet verified** interactively |
| macOS / Windows builds | **Not built** |
| AAX / Pro Tools | **Not built, not claimed** |

## Features

- Ring modulation with a phase-continuous sine carrier.
- One carrier shared by both channels, so stereo coherence is preserved.
- Mono and stereo I/O configurations.
- Per-sample parameter smoothing (10 ms), so automation does not click.
- Overshoot, NaN and infinity containment on input and output.
- Versioned state chunks; unknown state is rejected instead of half-loaded.
- Functional IGraphics editor: carrier, depth, mix, output.

## Parameters

| Parameter | Range | Default | Meaning |
|---|---|---|---|
| Carrier | 20–2000 Hz, exponential | 220 Hz | Carrier oscillator frequency |
| Depth | 0–100% | 100% | Blend between unmodulated and fully ring-modulated signal |
| Mix | 0–100% | 100% | Parallel blend between dry input and the processed chain |
| Output | −24 to +12 dB | 0 dB | Final gain |

`y = x · (1 − d + d · sin(2πft))`, then `out = x + (y − x) · mix`, then gain.

Depth and Mix are deliberately distinct: Depth changes *what the modulated
signal is*, Mix decides *how much of it you hear*. "Robot Amount" from the
original brief is retired until there is more than one stage for it to macro
control; see `docs/adr/0002-dsp-parameter-model.md`.

## Requirements

- Linux x86_64, CMake ≥ 3.25, Ninja, GCC or Clang with C++17 and C++20 support
  (the bundled Yoga library compiles as C++20).
- Development packages: X11, XCB (`libx11-xcb-dev`, `libxcb-util-dev` for the
  VST3 validator), OpenGL, GTK3, fontconfig, freetype, ALSA.
- No JACK or PulseAudio development packages are required for ALSA builds.

On Ubuntu/Kubuntu:

```
sudo apt install -y cmake ninja-build libx11-xcb-dev libxcb-util-dev \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxinerama-dev \
  libxi-dev libgl1-mesa-dev libglu1-mesa-dev libfreetype6-dev \
  libfontconfig1-dev libgtk-3-dev libasound2-dev
```

## Build

```
git submodule update --init --recursive
./robot-voice/scripts/fetch-deps.sh
cd robot-voice
cmake --preset linux-ninja
cmake --build --preset linux-ninja
```

`fetch-deps.sh` downloads the pinned VST3 and CLAP SDKs into the iPlug2
submodule's ignored dependency directory.

Artifacts land in `robot-voice/build/linux-ninja/out/` and are copied to
`~/.vst3/RobotVoice.vst3` and `~/.clap/RobotVoice.clap` by iPlug2's deploy
step. Disable that with `-DIPLUG_DEPLOY_PLUGINS=OFF`.

## Test

```
ctest --test-dir robot-voice/build/linux-ninja --output-on-failure
```

Validation (binaries fetched separately, not project dependencies):

```
clap-validator validate ~/.clap/RobotVoice.clap
pluginval --skip-gui-tests --validate-in-process --validate ~/.vst3/RobotVoice.vst3
```

Source guardrails (also runs from the pre-push hook and CI):

```
python3 scripts/check-source-limits.py
```

## SoundCraft

With a native package, SoundCraft reads `~/.clap` and `~/.vst3` directly and
needs no workaround.

If SoundCraft is installed as a **strictly confined snap**, snaps cannot read
hidden directories in `$HOME`, so they cannot see `~/.clap` or `~/.vst3` by
default. SoundCraft honours `CLAP_PATH` and `VST3_PATH`, so use a visible
directory:

```
mkdir -p ~/SoundCraftPlugins/clap
cp -r ~/.clap/RobotVoice.clap ~/.clap/RobotVoice.clap.resources ~/SoundCraftPlugins/clap/
CLAP_PATH=~/SoundCraftPlugins/clap snap run soundcraft.cli run --cmd 'engine.clap_plugins={"rescan":true}'
```

Verified output:

```
{"id":"clap:com.Tuunanet.RobotVoice","name":"Robot Voice","vendor":"Tuunanet",
 "version":"0.1.0","path":".../RobotVoice.clap"}
```

The same works for VST3 through `VST3_PATH` and `engine.vst3_plugins`.
SoundCraft runs on XWayland by default, which matches iPlug2's X11-only editor.

### Known issue: closing the editor on NVIDIA + XWayland

With NVIDIA driver `580.196.07`, closing a plugin editor while audio is playing
can freeze SoundCraft's UI (audio keeps playing). A captured stack shows the
main thread blocked in:

```
drmSyncobjTimelineWait ← libnvidia-glcore ← libGLX_nvidia
```

i.e. the GPU driver never signals the fence during GL context teardown. It is
not a plugin lock and not the DSP. Closing while stopped does not reproduce it.

Workaround: run the host with software GL. This affects libGL/GLX consumers,
i.e. the plugin editor; how much of SoundCraft's own UI goes through GLX is
its own business:

```
LIBGL_ALWAYS_SOFTWARE=1 soundcraft
```

Tracked as `ap-dxm`.

Audio processing was verified by inserting on the master bus and bouncing:

```
soundcraft-cli run --demo \
  --cmd 'mix.insert={"track":28,"slot":1,"plugin":"clap:com.Tuunanet.RobotVoice"}' \
  --bounce wet.wav --start 0 --end 4
```

With the defaults (depth 100%, mix 100%) the bounce correlates **0.0086** with
the dry bounce — the sidebands replace the original content. Setting depth and
mix to 0 through `mix.insert_params` restores the dry signal: correlation 0.992
over the first 20 ms and **1.000000** from 50 ms onward, which is the 10 ms
parameter smoothing ramp doing its job instead of stepping.

## Repository layout

```
robot-voice/
├── CMakeLists.txt
├── CMakePresets.json
├── config.h                 plugin metadata and identifiers
├── Source/
│   ├── Plugin/              iPlug2 wrapper (thin)
│   ├── DSP/                 format-independent engine
│   ├── Parameters/          stable parameter IDs and state constants
│   └── UI/                  IGraphics layout
├── Tests/                   DSP tests (no framework dependency)
├── resources/               font, RC dialog/menu scripts
├── scripts/fetch-deps.sh    pinned SDK fetcher
├── docs/                    investigation, architecture, audio notes, ADRs
└── THIRD_PARTY_NOTICES.md
```

## Licensing

Original code: MIT (`LICENSE`). Third-party components and their licences:
`THIRD_PARTY_NOTICES.md`. iPlug2 itself is zlib-like, not MIT, and is not
relicensed here. No iPlug2OOS template files are used.

## Roadmap

1. Interactive DAW test of the editor (open/close/resize/HiDPI/focus, multiple
   instances). Audio processing in SoundCraft is already verified.
2. Formant stage and a real "Robot Amount" macro once there are two stages.
3. Vocoder as an optional multi-band stage.
4. macOS/Windows CI builds.
5. AAX: Avid developer account, AAX SDK, PACE signing, Pro Tools Developer
   testing. No AAX claim before that.
