// SPDX-License-Identifier: MIT
#pragma once

#include <cmath>

namespace robotvoice {

class Oscillator
{
public:
  void Reset() noexcept { mPhase = 0.0; }

  void SetFrequency(double hz, double sampleRate) noexcept
  {
    if (!(sampleRate > 0.0) || !std::isfinite(hz))
    {
      mIncrement = 0.0;
      return;
    }

    const double increment = hz / sampleRate;
    mIncrement = increment > 0.0 ? (increment < 0.5 ? increment : 0.5) : 0.0;
  }

  double Next() noexcept
  {
    const double value = std::sin(mPhase * kTwoPi);
    mPhase += mIncrement;
    if (mPhase >= 1.0)
      mPhase -= 1.0;
    return value;
  }

private:
  static constexpr double kTwoPi = 6.283185307179586476925286766559;
  double mPhase = 0.0;
  double mIncrement = 0.0;
};

} // namespace robotvoice
