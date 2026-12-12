// SPDX-License-Identifier: MIT
#pragma once

#include "IPlug_include_in_plug_hdr.h"

#include "DSP/RobotVoiceProcessor.h"

class RobotVoice final : public iplug::Plugin
{
public:
  explicit RobotVoice(const iplug::InstanceInfo& info);

#if IPLUG_DSP
  void ProcessBlock(iplug::sample** inputs, iplug::sample** outputs, int nFrames) override;
  void OnParamChange(int paramIdx, iplug::EParamSource source, int sampleOffset) override;
  void OnReset() override;
#endif

  bool SerializeState(iplug::IByteChunk& chunk) const override;
  int UnserializeState(const iplug::IByteChunk& chunk, int startPos) override;

private:
  void ApplyAllParams();

  robotvoice::RobotVoiceProcessor mProcessor;
};
