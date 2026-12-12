#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

VST3_TAG="v3.8.0_build_66"
CLAP_TAG="1.2.11"
CLAP_HELPERS_SHA="a380c978f429103e08afc1d17e9efbf3e3c96ee2"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IPLUG="$ROOT/modules/iPlug2"
DEPS="$IPLUG/Dependencies/IPlug"

if [ ! -d "$DEPS" ]; then
  echo "iPlug2 submodule missing. Run: git submodule update --init --recursive" >&2
  exit 1
fi

fetch_vst3() {
  rm -rf "$DEPS/VST3_SDK"
  git clone --depth 1 --branch "$VST3_TAG" https://github.com/steinbergmedia/vst3sdk.git "$DEPS/VST3_SDK"
  git -C "$DEPS/VST3_SDK" submodule update --init --depth 1 pluginterfaces base public.sdk cmake vstgui4
}

fetch_clap() {
  rm -rf "$DEPS/CLAP_SDK" "$DEPS/CLAP_HELPERS"
  git clone --depth 1 --branch "$CLAP_TAG" https://github.com/free-audio/clap.git "$DEPS/CLAP_SDK"
  git clone https://github.com/free-audio/clap-helpers.git "$DEPS/CLAP_HELPERS"
  git -C "$DEPS/CLAP_HELPERS" fetch --depth 1 origin "$CLAP_HELPERS_SHA"
  git -C "$DEPS/CLAP_HELPERS" checkout --detach "$CLAP_HELPERS_SHA"
}

restore_placeholders() {
  git -C "$IPLUG" checkout -- \
    Dependencies/IPlug/CLAP_SDK/readme.txt \
    Dependencies/IPlug/CLAP_HELPERS/readme.txt \
    Dependencies/IPlug/VST3_SDK/README.md 2>/dev/null || true
}

echo "fetching VST3 SDK $VST3_TAG"
fetch_vst3
echo "fetching CLAP $CLAP_TAG"
fetch_clap
restore_placeholders

echo "dependencies ready"
