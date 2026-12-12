# Glossary

**Ring modulation** — multiplication of the input signal by a carrier
oscillator. Produces sum and difference sidebands; the carrier itself is
suppressed when the modulation is full-depth.

**Carrier** — the sine oscillator multiplied with the input. Its frequency
determines the character of the effect: low frequencies sound like tremolo,
mid frequencies like a robot, high frequencies like metallic noise.

**Depth** — how much of the carrier is applied. At 0% the output is the dry
signal; at 100% the output is the pure product of input and carrier. Between
the two, the carrier leaks through, producing amplitude modulation.

**Mix** — the parallel blend between the dry input and the output of the
modulated chain. Independent of Depth: Depth shapes the modulated signal, Mix
decides how much of it reaches the output.

**Output Gain** — final level trim in decibels, applied after Mix.

**Stage** — one processing unit in the chain (ring modulation, formant,
vocoder). Stages are composed in a fixed order; each can be bypassed.

**Robot Amount** — retired. An overall intensity macro from the original
brief. It has no meaning while the chain contains a single stage, so it is
not exposed. It returns when a second stage exists for it to control.
