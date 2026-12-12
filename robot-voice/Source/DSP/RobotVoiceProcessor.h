// SPDX-License-Identifier: MIT
#pragma once

#include "Oscillator.h"
#include "SmoothedValue.h"

namespace robotvoice {

class RobotVoiceProcessor
{
public:
  void Prepare(double sampleRate) noexcept;
  void Reset() noexcept;

  void SetCarrierHz(double hz) noexcept;
  void SetDepth(double depth) noexcept;
  void SetMix(double mix) noexcept;
  void SetOutputGainDb(double decibels) noexcept;

  void Process(const double* const* inputs, double* const* outputs, int nChannels, int nFrames) noexcept;

private:
  Oscillator mOscillator;
  SmoothedValue mCarrier;
  SmoothedValue mDepth;
  SmoothedValue mMix;
  SmoothedValue mGain;
  double mSampleRate = 48000.0;
};

} // namespace robotvoice
