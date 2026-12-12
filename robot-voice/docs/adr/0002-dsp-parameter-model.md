# ADR 0002: Four parameters; "Robot Amount" retired

- Status: accepted
- Date: 2026-12-12

## Context

The original brief listed five parameters: Robot Amount, Carrier Frequency,
Modulation Depth, Dry/Wet and Output Gain.

Ring modulation has one meaningful control: the blend between the input and the
product of input and carrier. Three of the five proposed parameters act on that
single axis. Implemented literally, the user turns three knobs that fight each
other, and no documentation can explain which one "wins".

## Decision

Ship four parameters:

1. **Carrier** — oscillator frequency, 20–2000 Hz, exponential.
2. **Depth** — `x · (1 − d + d · carrier)`; shapes the modulated signal.
3. **Mix** — parallel blend between dry and processed; independent of Depth.
4. **Output Gain** — final trim.

"Robot Amount" is retired until the chain contains a second stage. It then
returns as a macro that scales Depth and the formant stage together.

## Consequences

- Every control has an audible, explainable job.
- Saved state has four values; adding Robot Amount later appends a parameter
  and requires a state-version bump.
- Users cannot automate a single "amount" knob in 0.1.0; they automate Depth.
- The vocabulary is fixed in `GLOSSARY.md`, so "Amount" cannot silently come
  back meaning Depth.
