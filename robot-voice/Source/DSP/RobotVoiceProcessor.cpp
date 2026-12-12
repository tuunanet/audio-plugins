// SPDX-License-Identifier: MIT
#include "RobotVoiceProcessor.h"

#include <cmath>

namespace robotvoice {

namespace {

constexpr double kSmoothingMs = 10.0;
constexpr double kMinCarrierHz = 0.0;
constexpr double kMaxCarrierHz = 20000.0;

double Sanitise(double value) noexcept
{
  return std::isfinite(value) ? value : 0.0;
}

double Clamp(double value, double low, double high) noexcept
{
  if (!std::isfinite(value))
    return low;
  if (value < low)
    return low;
  if (value > high)
    return high;
  return value;
}

} // namespace

void RobotVoiceProcessor::Prepare(double sampleRate) noexcept
{
  mSampleRate = sampleRate > 0.0 ? sampleRate : 48000.0;
  mCarrier.Prepare(mSampleRate, kSmoothingMs);
  mDepth.Prepare(mSampleRate, kSmoothingMs);
  mMix.Prepare(mSampleRate, kSmoothingMs);
  mGain.Prepare(mSampleRate, kSmoothingMs);
}

void RobotVoiceProcessor::Reset() noexcept
{
  mOscillator.Reset();
  mCarrier.Reset();
  mDepth.Reset();
  mMix.Reset();
  mGain.Reset();
}

void RobotVoiceProcessor::SetCarrierHz(double hz) noexcept
{
  mCarrier.SetTarget(Clamp(hz, kMinCarrierHz, kMaxCarrierHz));
}

void RobotVoiceProcessor::SetDepth(double depth) noexcept
{
  mDepth.SetTarget(Clamp(depth, 0.0, 1.0));
}

void RobotVoiceProcessor::SetMix(double mix) noexcept
{
  mMix.SetTarget(Clamp(mix, 0.0, 1.0));
}

void RobotVoiceProcessor::SetOutputGainDb(double decibels) noexcept
{
  const double db = Clamp(decibels, -60.0, 24.0);
  mGain.SetTarget(std::pow(10.0, db / 20.0));
}

void RobotVoiceProcessor::Process(const double* const* inputs, double* const* outputs, int nChannels, int nFrames) noexcept
{
  if (nChannels <= 0 || nFrames <= 0)
    return;

  for (int frame = 0; frame < nFrames; ++frame)
  {
    const double depth = mDepth.Next();
    const double mix = mMix.Next();
    const double gain = mGain.Next();

    mOscillator.SetFrequency(mCarrier.Next(), mSampleRate);
    const double carrier = mOscillator.Next();

    for (int channel = 0; channel < nChannels; ++channel)
    {
      const double dry = Sanitise(inputs[channel][frame]);
      const double wet = dry * ((1.0 - depth) + depth * carrier);
      const double mixed = dry + (wet - dry) * mix;
      outputs[channel][frame] = Sanitise(mixed * gain);
    }
  }
}

} // namespace robotvoice
