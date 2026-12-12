# ADR 0001: Build the project scaffold directly on iPlug2, not on iPlug2OOS

- Status: accepted
- Date: 2026-12-12

## Context

iPlug2OOS is the maintained out-of-source template for iPlug2: CMake presets,
submodule management, SDK download scripts, CI, packaging scripts and a
`duplicate.py` that clones the template into a new project. It was the
recommended starting point in the brief.

Its repository declares no licence. There is no root `LICENSE`; the only
licence file is `TemplateProject/installer/license.md`, which states that it is
a placeholder with no legal basis. The iPlug2 framework itself is zlib-like and
unproblematic, but the template's own files have no grant attached.

## Decision

Write the project scaffolding by hand, using iPlug2's CMake modules
(`iPlug2.cmake`, `iplug_add_plugin`) and a pinned `modules/iPlug2` submodule.
Use iPlug2OOS only as a reference for structure and preset conventions. Copy no
template files.

## Consequences

- Clean MIT provenance for every first-party file.
- Roughly ten project files instead of a template tree with legacy Xcode and
  Visual Studio projects.
- The project must maintain its own presets, CI and packaging scripts.
- Upstream improvements to the template are not inherited automatically; they
  are read and adopted deliberately.
- `duplicate.py` (WTFPL) is unnecessary and unused.
