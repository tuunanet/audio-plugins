# Framework Investigation

Date: 2026-12-12. Every claim is marked **verified** (checked in the pinned
source, official docs, or on this machine) or **assumption**.

## Summary

iPlug2 is a usable base: C++17, CMake, CLAP and VST3 on Linux, zlib-like
licence. Its editor backend is X11-only, which works here because the desktop
session provides XWayland.

The iPlug2OOS template was investigated and **rejected as a source of files**.
It is maintained and well structured, but it declares no licence for its own
scaffolding — only a placeholder that states it has no legal basis. Reusing its
files in an MIT project would create untraceable provenance. The project
therefore uses iPlug2 directly, with a hand-written CMake project.

## iPlug2 architecture (verified)

- `iplug::Plugin` is a typedef for the per-format API class
  (`IPlugCLAP`, `IPlugVST3`, …), see
  `IPlug/IPlug_include_in_plug_hdr.h`.
- `IPlugProcessor` is the DSP base and knows nothing about parameters or UI;
  `IPlugAPIBase` adds host plumbing; `IPlugPluginBase` adds parameters, presets
  and state.
- Callbacks: `ProcessBlock(sample**, sample**, int)` on the audio thread;
  `OnParamChange(int, EParamSource, int sampleOffset)`; `OnReset()` on
  sample-rate change; `OnIdle()` on the main-thread timer.
- State: `SerializeState`/`UnserializeState` default to raw doubles in
  parameter order, with no version or magic. The project adds both.
- Smoothing: `IPlug/Extras/Smoothers.h` provides `LogParamSmooth` and
  `SmoothedGain`; nothing is wired automatically. The project uses its own
  one-pole smoother so the DSP stays framework-free.
- Automation offsets differ by format (verified in the wrappers): CLAP passes
  every event's sample offset, AUv2 passes a frame offset, VST3 applies only
  the last point per block, AAX and VST2 pass none.

## iPlug2OOS assessment (verified)

- Repository is current (last commit 2026-11-26), is a GitHub template, and
  pins iPlug2 to `7fd5f85` rather than tracking `master`.
- Structure: `modules/iPlug2` submodule, `TemplateProject/` with sources,
  `config.h`, resources, legacy IDE projects, packaging scripts, and
  `duplicate.py` for creating new projects.
- CMake presets require CMake 3.25 and cover Linux Ninja/Make, macOS
  Ninja/Make/Xcode, Windows Ninja/VS2022, iOS, visionOS and Wasm.
- CI builds and validates on macOS and Windows; Linux builds without
  validation.
- **Licence: none.** The repository has no root `LICENSE`; the only licence
  file is `TemplateProject/installer/license.md`, which says it is a
  placeholder with no legal basis.
- Its CMake build omits AAX, VST2 and AUv3 by default; adding a second plugin
  requires a manual `add_subdirectory` and CI edits.

Decision: use the *architecture* as a reference, copy no files. See
`docs/adr/0001-scaffold-without-iplug2oos.md`.

## Supported formats (verified)

| Format | Linux | macOS | Windows | Notes |
|---|---|---|---|---|
| CLAP | yes | yes | yes | SDK fetched separately |
| VST3 | yes | yes | yes | SDK fetched separately |
| Standalone | yes | yes | yes | RtAudio/ALSA on Linux |
| VST2 | no | yes | yes | Proprietary SDK, not usable |
| AAX | **no code path** | yes | yes | Avid SDK, PACE signing |
| AU/AUv3 | no | yes | no | Apple only |

AAX on Linux is not "limited"; there is no implementation. `AAX.cmake` only
handles `WIN32` and `APPLE`, and deployment returns early on Linux.

## Linux build requirements (verified on this machine)

- Ubuntu 26.04, GCC 15.2.0, CMake 4.2.3, Ninja 1.13.2, glibc 2.43, 12 cores.
- iPlug2 requires C++17 and its bundled Yoga object library compiles as C++20.
- CMake: iPlug2 itself declares 3.14; the OOS presets declare 3.25. CMake 4.x
  works because the declared minimum is 3.14.
- Required dev libraries: X11, XCB (including `libx11-xcb-dev`), OpenGL, GTK3,
  fontconfig, freetype, ALSA. `libxcb-util-dev` is needed only when building
  the VST3 validator with VSTGUI.
- Optional, not required for this build: JACK, PulseAudio, libcurl, OpenSSL,
  libjpeg.

## Wayland / XWayland (verified)

- iPlug2's Linux editor is X11-only. `IGraphicsLinux.cpp` includes
  `X11/Xlib-xcb.h` and uses GLX; GTK is forced to the X11 backend with
  `gdk_set_allowed_backends("x11")`.
- Documentation states native Wayland is unsupported and editors run under
  XWayland.
- This machine runs a Wayland session with XWayland on `:0`; SoundCraft also
  runs on XWayland by default (`SOUNDCRAFT_WAYLAND` opts into native Wayland).
- Verified: the standalone app initialises GTK/X11 and runs. Verified: the
  plugin binary loads and processes audio under `clap-validator` and
  `pluginval`. **Not verified:** editor open/close/resize/HiDPI/focus inside a
  DAW, which needs an interactive session.

## AAX / Pro Tools requirements (verified)

- The AAX SDK is not shipped and not downloadable by the iPlug2 scripts. It is
  obtained from Avid under a click-through developer agreement.
- iPlug2 expects it at `Dependencies/IPlug/AAX_SDK` (or `IPLUG2_AAX_SDK_PATH`).
- Building requires Windows or macOS; output is `.aaxplugin` with `PkgInfo`
  `TDMwPTul`.
- Testing unsigned builds requires Pro Tools Developer (free, iLok).
- Distribution in shipping Pro Tools requires PACE signing tools and an iLok 2
  or newer. iPlug2 provides no signing integration; `wraptool` is external.
- No AAX compatibility is claimed until an actual build runs in Pro Tools.

## Licensing compatibility (verified)

- iPlug2: zlib-like (`LICENSE.txt`), compatible with MIT project code. It must
  not be relabelled as MIT.
- Bundled in iPlug2: WDL, NanoVG/NanoSVG, STB, glad, Yoga, MetalNanoVG,
  RtAudio/RTMidi, libpng, giflib, zlib, jpeglib — permissive; notices stay in
  the submodule.
- VST3 SDK `v3.8.0_build_66`: MIT. Older tags were GPLv3-or-proprietary, which
  is why the tag is pinned.
- CLAP `1.2.11` and clap-helpers: MIT.
- Roboto: SIL Open Font License 1.1, text included in `licenses/`.
- AAX, VST2: proprietary; excluded from the repository.

## Dependency inventory

Exact pins and licences: `THIRD_PARTY_NOTICES.md`.

## Testing strategy

- Framework-free DSP tests (`Tests/dsp_tests.cpp`, CTest).
- `clap-validator` on the CLAP binary.
- `pluginval` on the VST3 bundle.
- SoundCraft engine commands for real host discovery.
- SoundCraft bounce comparison for audio: insert on the master, bounce dry and
  wet, compare correlation. Verified: 0.0086 with the effect, 1.000000 after
  the smoothing ramp when depth and mix are zero.
- Interactive DAW session for the editor — still outstanding.
- Sample rates covered by tests: 44.1, 48, 88.2, 96, 192 kHz.

## Technical risks

1. **Snap confinement.** SoundCraft is a strict snap on this machine; `home`
   does not expose hidden directories, so `~/.clap` and `~/.vst3` are
   invisible. Mitigated by `CLAP_PATH`/`VST3_PATH` and a visible plugin
   directory; a native package would remove the constraint entirely.
2. **glibc mismatch.** Plugins built against glibc 2.43 must resolve symbols
   inside the snap's `core26` runtime. No failure observed; the plugin loads
   in the engine. Not proven for every future dependency.
3. **XWayland variability.** Focus, HiDPI scaling and editor embedding depend
   on the compositor. Only X11-under-Xvfb and a Wayland session's XWayland
   exist here; KDE was not available to test.
4. **CMake 4.x.** Works with iPlug2 today; third-party projects declaring
   `cmake_minimum_required` below 3.5 would fail.
5. **Unpinned upstream defaults.** iPlug2's own download scripts track
   `master`/`main`. The project wraps them with explicit pins.
6. **NVIDIA GLX teardown.** Closing an editor during playback blocks the main
   thread in `drmSyncobjTimelineWait` (driver 580.196.07, XWayland). Software
   GL avoids it; tracked as `ap-dxm`. Not a plugin defect, but it will look
   like a crash to a user.
