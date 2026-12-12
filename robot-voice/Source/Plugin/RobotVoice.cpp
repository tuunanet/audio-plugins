// SPDX-License-Identifier: MIT
#include "RobotVoice.h"

#include "IPlug_include_in_plug_src.h"
#include "UI/EditorLayout.h"
#include "IControls.h"
#include "Parameters/ParameterIDs.h"

#include <type_traits>

using namespace iplug;
using namespace igraphics;
using namespace robotvoice;

static_assert(std::is_same<sample, double>::value, "RobotVoiceProcessor requires iPlug2 to build with double samples");

RobotVoice::RobotVoice(const InstanceInfo& info)
: iplug::Plugin(info, MakeConfig(kNumParams, 1))
{
  GetParam(kCarrierHz)->InitDouble("Carrier", 220.0, 20.0, 2000.0, 0.1, "Hz", 0, "", IParam::ShapeExp(), IParam::kUnitFrequency);
  GetParam(kDepth)->InitDouble("Depth", 1.0, 0.0, 1.0, 0.001, "");
  GetParam(kMix)->InitDouble("Mix", 1.0, 0.0, 1.0, 0.001, "");
  GetParam(kOutputGain)->InitDouble("Output", 0.0, -24.0, 12.0, 0.1, "dB");

#if IPLUG_EDITOR
  mMakeGraphicsFunc = [this]() {
    return MakeGraphics(*this, PLUG_WIDTH, PLUG_HEIGHT, PLUG_FPS, GetScaleForScreen(PLUG_WIDTH, PLUG_HEIGHT));
  };

  mLayoutFunc = [](IGraphics* pGraphics) { BuildEditor(pGraphics); };
#endif
}

void RobotVoice::ApplyAllParams()
{
  mProcessor.SetCarrierHz(GetParam(kCarrierHz)->Value());
  mProcessor.SetDepth(GetParam(kDepth)->Value());
  mProcessor.SetMix(GetParam(kMix)->Value());
  mProcessor.SetOutputGainDb(GetParam(kOutputGain)->Value());
}

#if IPLUG_DSP
void RobotVoice::OnReset()
{
  mProcessor.Prepare(GetSampleRate());
  mProcessor.Reset();
  ApplyAllParams();
}

void RobotVoice::OnParamChange(int paramIdx, EParamSource, int)
{
  switch (paramIdx)
  {
    case kCarrierHz: mProcessor.SetCarrierHz(GetParam(kCarrierHz)->Value()); break;
    case kDepth: mProcessor.SetDepth(GetParam(kDepth)->Value()); break;
    case kMix: mProcessor.SetMix(GetParam(kMix)->Value()); break;
    case kOutputGain: mProcessor.SetOutputGainDb(GetParam(kOutputGain)->Value()); break;
    default: break;
  }
}

void RobotVoice::ProcessBlock(sample** inputs, sample** outputs, int nFrames)
{
  mProcessor.Process(inputs, outputs, NOutChansConnected(), nFrames);
}
#endif

bool RobotVoice::SerializeState(IByteChunk& chunk) const
{
  uint32_t magic = kStateMagic;
  uint32_t version = kStateVersion;
  chunk.Put(&magic);
  chunk.Put(&version);
  return SerializeParams(chunk);
}

int RobotVoice::UnserializeState(const IByteChunk& chunk, int startPos)
{
  uint32_t magic = 0;
  uint32_t version = 0;
  int pos = chunk.Get(&magic, startPos);
  pos = chunk.Get(&version, pos);

  if (magic != kStateMagic || version == 0 || version > kStateVersion)
    return -1;

  return UnserializeParams(chunk, pos);
}
