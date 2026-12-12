// SPDX-License-Identifier: MIT
#pragma once

#include <cmath>

namespace robotvoice {

class SmoothedValue
{
public:
  void Prepare(double sampleRate, double milliseconds) noexcept
  {
    const double samples = sampleRate * milliseconds * 0.001;
    mRetention = samples > 0.0 ? std::exp(-1.0 / samples) : 0.0;
  }

  void Reset() noexcept
  {
    mCurrent = 0.0;
    mPrimed = false;
  }

  void SetTarget(double target) noexcept
  {
    mTarget = target;
    if (!mPrimed)
    {
      mCurrent = target;
      mPrimed = true;
    }
  }

  double Next() noexcept
  {
    mCurrent = mTarget + mRetention * (mCurrent - mTarget);
    return mCurrent;
  }

  double Current() const noexcept { return mCurrent; }

private:
  double mCurrent = 0.0;
  double mTarget = 0.0;
  double mRetention = 0.0;
  bool mPrimed = false;
};

} // namespace robotvoice
