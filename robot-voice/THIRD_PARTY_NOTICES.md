# Third-Party Notices

Robot Voice's original source code is licensed under MIT (see `LICENSE`).
The components below are third-party works with their own licences. They are
either referenced as external dependencies or bundled inside the iPlug2
submodule. Original copyright notices are preserved in place.

This inventory lists what is actually used on Linux. It is not a licence for
anything it does not name.

## Build-time dependencies

| Component | Version | Licence | Location |
|---|---|---|---|
| iPlug2 | commit `7fd5f85f66f1af184523a80ff01002a4cc49b9b7` | Zlib-like (see `LICENSE.txt` in the submodule) | `robot-voice/modules/iPlug2` (git submodule) |
| VST3 SDK | tag `v3.8.0_build_66` | MIT | fetched into `modules/iPlug2/Dependencies/IPlug/VST3_SDK`, not committed |
| CLAP | tag `1.2.11` (commit `e065777`) | MIT | fetched into `modules/iPlug2/Dependencies/IPlug/CLAP_SDK`, not committed |
| clap-helpers | commit `a380c978f429103e08afc1d17e9efbf3e3c96ee2` | MIT | fetched into `modules/iPlug2/Dependencies/IPlug/CLAP_HELPERS`, not committed |

## Bundled inside iPlug2

These are not modified and are not redistributed separately; their licence
texts live in the submodule.

| Component | Licence |
|---|---|
| Cockos WDL (including LICE and SWELL) | Zlib-like |
| NanoVG, NanoSVG | Zlib |
| STB (`stb_image_write`, `stb_textedit`) | Public domain |
| glad (GL loader) | MIT |
| Yoga (FlexBox) | MIT |
| MetalNanoVG | MIT |
| RtAudio, RtMidi | MIT |
| libpng | libpng/zlib |
| giflib | MIT |
| zlib | Zlib |
| jpeglib | IJG |

## Assets

| Asset | Licence | Notes |
|---|---|---|
| Roboto Regular (`resources/fonts/Roboto-Regular.ttf`) | SIL Open Font License 1.1 | Copyright 2011 The Roboto Project Authors. Full text in `licenses/OFL-1.1.txt`. Not modified. |

## Not included

| Component | Why not |
|---|---|
| AAX SDK | Proprietary, obtained from Avid under a developer agreement. Never committed. |
| VST2 SDK | Proprietary and no longer distributable. Not used. |
| iPlug2OOS template | Not used. No template files are copied; the project scaffolding is original MIT code. |

## Verification status

Licences above were checked against the pinned sources on 2026-12-12. The VST3
SDK is MIT only from version 3.8.x onward; pinning an older tag would change
this answer, which is one reason the tag is pinned.
