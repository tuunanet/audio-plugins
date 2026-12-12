// SPDX-License-Identifier: MIT
#pragma once

namespace robotvoice {

enum EParams : int
{
  kCarrierHz = 0,
  kDepth,
  kMix,
  kOutputGain,
  kNumParams
};

enum EState : unsigned
{
  kStateMagic = 0x52563121u,
  kStateVersion = 1u
};

} // namespace robotvoice
