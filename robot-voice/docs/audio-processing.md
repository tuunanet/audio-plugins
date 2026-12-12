# Audio Processing Notes

## Ring modulation

Multiplication in the time domain produces sum and difference frequencies:

```
sin(2πf_c t) · sin(2πf_m t) = ½[cos(2π(f_c − f_m)t) − cos(2π(f_c + f_m)t)]
```

For a voice, each partial at `f` is replaced by energy at `f ± f_c`. The
carrier itself disappears at full depth, which is why full ring modulation
sounds hollow and "metallic": no energy remains at the original frequencies.

Partial depth keeps the carrier in the output:

```
wet = x · (1 − d + d · sin(2πf_c t))
```

At `d = 1` this is true ring modulation; at `d = 0` it is the dry signal; in
between it behaves like amplitude modulation with carrier leak. This is a
useful musical range and is why `d` is a parameter rather than a switch.

## Choosing the carrier range

- Below ~20 Hz the sidebands stay close to the partials: audible as tremolo,
  not as a change of timbre.
- 20–200 Hz gives the classic robotic, vocoder-adjacent character on speech.
- 200–2000 Hz becomes bell-like and metallic, useful on drums and on sustained
  material; intelligibility drops.
- Above ~2 kHz the effect approaches broadband noise modulation.

The parameter is exponential over 20–2000 Hz. Exponential mapping gives equal
musical distance per unit of knob travel, which linear mapping does not.

## Phase continuity

The oscillator is a phase accumulator, not `sin(2πf · n / sampleRate)`:

```
value = sin(2π · phase)
phase += f / sampleRate
if (phase >= 1) phase -= 1
```

The increment form costs one add and one branch per sample and keeps phase
continuous across block boundaries. The absolute-time form would jump whenever
`f` changes and would drift with block size. A test asserts that 4 × 64-sample
blocks and 1 × 256-sample block produce identical output.

The carrier is clamped to below Nyquist (0.5 · sampleRate). Ring modulation is
a multiplication, not a resampling operation, so it does not alias the input;
the only aliasing risk is the carrier itself, which is a sine and therefore
band-limited.

## Stereo

One oscillator serves both channels. Multiplying L and R by the same scalar
preserves every inter-channel relationship, including phase and level
differences, so the stereo image survives and mono compatibility is exact.

A per-channel phase offset would decorrelate the channels and widen the image,
but it destroys mono compatibility and can cancel content. It is a documented
future option, not a default.

## Smoothing

All continuous parameters are one-pole smoothed with a 10 ms time constant:

```
current = target + retention · (current − target)
retention = exp(−1 / (0.001 · ms · sampleRate))
```

The first target after reset snaps rather than glides, so the plugin is at the
right value on the first sample. Host automation is read per block, which is
standard practice and inaudible once smoothing is in place. Formats differ:
CLAP supplies sample offsets for every event, VST3 only the last point per
block, AAX none.

## Formant processing (design, not implemented)

A formant stage shifts the spectral envelope independently of pitch. The
practical options:

1. **Parallel band-pass bank.** Three to five resonant band-passes at vowel
   formants (F1 ~ 500 Hz, F2 ~ 1500 Hz, F3 ~ 2500 Hz), summed with the dry
   signal. Cheap, stable, and the frequencies can be automated. Needs
   per-band gain normalisation or it booms.
2. **All-pass chain.** Cascaded second-order all-pass sections produce a
   frequency-dependent group delay; the classic "frequency warping" approach.
   More natural than a filter bank, harder to tune by ear.
3. **Spectral envelope estimation and resynthesis.** Requires an FFT and a
   lifter; the most control and the highest complexity.

Recommendation for the next stage: (1), because it is testable, stable at all
sample rates, and maps directly to three UI parameters.

## Vocoder (design, not implemented)

Traditional architecture:

```
modulator ─► analysis band-pass bank ─► envelope followers ─┐
                                                            ├─► synthesis band-pass bank ─► sum
carrier   ─────────────────────────────────────────────────┘
```

Decisions that matter:

- **Band count.** 16 is the classic minimum for intelligibility; 24–32 is
  smoother but costs proportionally more CPU.
- **Filter type.** Constant-Q band-passes (log-spaced) match voice better than
  linear spacing.
- **Envelope follower.** Rectify + one-pole; attack 1–5 ms, release 20–50 ms.
  Asymmetric attack/release is what makes it sound like speech rather than
  noise.
- **Carrier.** Noise for whispered intelligibility, a saw for a classic robot,
  or the ring-modulated signal for a hybrid.
- **Latency.** Zero if implemented with per-sample filters; an FFT variant adds
  a block of latency and must report it to the host.

This is a multi-week feature and is deliberately not started before the ring
modulation path is proven.

## Additional effects, evaluated

| Technique | Distinction | Cost | Verdict |
|---|---|---|---|
| Frequency shifting (single-sideband) | True inharmonic shift; more "alien" than ring mod | Hilbert transform or complex heterodyne; moderate | Strong candidate after formant |
| Saturation / waveshaping | Adds harmonics; makes the robot aggressive | One `tanh` per sample | Cheap, good as a post-stage |
| Bitcrushing / quantisation | Digital, lo-fi character; aliasing by design | Trivial | Cheap, but overlaps with "robot" only loosely |
| Distortion (hard clip) | Harsher than saturation | Trivial | Same slot as saturation |
| Pitch shifting | Changes the voice's fundamental, not its timbre | Phase vocoder or PSOLA; high | Out of scope for the robot effect |

Ranking by character per unit of complexity: ring modulation, then saturation,
then frequency shifting, then the vocoder. Bitcrushing is the easiest to add
and the easiest to overuse.
