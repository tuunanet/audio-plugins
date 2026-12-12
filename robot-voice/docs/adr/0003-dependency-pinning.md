# ADR 0003: Pin iPlug2 and every SDK

- Status: accepted
- Date: 2026-12-12

## Context

Reproducible audio binaries matter: a compiler or SDK change can alter
floating-point results, plugin identifiers or bundle layout. iPlug2's own
download scripts default to `master` for the VST3 SDK and `main` for CLAP,
and iPlug2OOS pins its submodule but not the SDKs.

The brief requires pinning external dependencies to known commits or releases.

## Decision

- iPlug2: git submodule pinned to `7fd5f85f66f1af184523a80ff01002a4cc49b9b7`.
- VST3 SDK: tag `v3.8.0_build_66` (the first MIT-licensed line).
- CLAP: tag `1.2.11` (commit `e0657772aac32bb40ab383d9bc2e342ee77aab6a`).
- clap-helpers: commit `a380c978f429103e08afc1d17e9efbf3e3c96ee2`.
- SDKs are downloaded by `scripts/fetch-deps.sh`, live inside the iPlug2
  submodule's ignored dependency directory, and are never committed.
- Upgrades are deliberate commits that update the script and
  `THIRD_PARTY_NOTICES.md` together.

## Consequences

- A clean clone plus `fetch-deps.sh` produces the same build inputs.
- Security or bug fixes upstream are not picked up automatically.
- The VST3 SDK licence answer is tied to the pin: older tags were not MIT.
- CI must run `fetch-deps.sh`; it cannot rely on a cached SDK.
