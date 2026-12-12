// SPDX-License-Identifier: MIT
#include "RobotVoiceProcessor.h"

#include <cmath>
#include <cstdio>
#include <vector>

namespace {

int gFailures = 0;

void Check(bool condition, const char* message)
{
  if (!condition)
  {
    std::fprintf(stderr, "FAIL %s\n", message);
    ++gFailures;
  }
}

bool NearlyEqual(double a, double b, double tolerance = 1e-12)
{
  return std::fabs(a - b) <= tolerance;
}

bool IsFinite(double value)
{
  return std::isfinite(value);
}

class Block
{
public:
  Block(int channels, int frames)
  : mData(static_cast<size_t>(channels), std::vector<double>(static_cast<size_t>(frames)))
  , mPointers(static_cast<size_t>(channels))
  {
    for (int channel = 0; channel < channels; ++channel)
      mPointers[static_cast<size_t>(channel)] = mData[static_cast<size_t>(channel)].data();
  }

  double* channel(int index) { return mPointers[static_cast<size_t>(index)]; }
  double** pointers() { return mPointers.data(); }

private:
  std::vector<std::vector<double>> mData;
  std::vector<double*> mPointers;
};

robotvoice::RobotVoiceProcessor MakeProcessor(double sampleRate, double carrier, double depth, double mix, double gainDb)
{
  robotvoice::RobotVoiceProcessor processor;
  processor.Prepare(sampleRate);
  processor.Reset();
  processor.SetCarrierHz(carrier);
  processor.SetDepth(depth);
  processor.SetMix(mix);
  processor.SetOutputGainDb(gainDb);
  return processor;
}

void TestBypass()
{
  constexpr int kFrames = 64;
  Block block(1, kFrames);
  for (int i = 0; i < kFrames; ++i)
    block.channel(0)[i] = std::sin(0.01 * i);

  double expected[kFrames];
  for (int i = 0; i < kFrames; ++i)
    expected[i] = block.channel(0)[i];

  auto processor = MakeProcessor(48000.0, 220.0, 0.0, 0.0, 0.0);
  processor.Process(block.pointers(), block.pointers(), 1, kFrames);

  for (int i = 0; i < kFrames; ++i)
    Check(NearlyEqual(block.channel(0)[i], expected[i]), "bypass must be exact");
}

void TestFullRingModulation()
{
  constexpr int kFrames = 256;
  constexpr double kSampleRate = 48000.0;
  constexpr double kCarrierHz = 100.0;
  Block block(1, kFrames);
  for (int i = 0; i < kFrames; ++i)
    block.channel(0)[i] = 1.0;

  auto processor = MakeProcessor(kSampleRate, kCarrierHz, 1.0, 1.0, 0.0);
  processor.Process(block.pointers(), block.pointers(), 1, kFrames);

  for (int i = 0; i < kFrames; ++i)
  {
    const double phase = kCarrierHz * static_cast<double>(i) / kSampleRate;
    Check(NearlyEqual(block.channel(0)[i], std::sin(6.283185307179586 * phase), 1e-9),
          "full depth must multiply by the carrier");
  }
}

void TestBlockInvariance()
{
  constexpr int kBlockSize = 64;
  constexpr int kBlocks = 4;
  Block split(1, kBlockSize);
  Block whole(1, kBlockSize * kBlocks);
  std::vector<double> source(static_cast<size_t>(kBlockSize * kBlocks));
  for (int i = 0; i < kBlockSize * kBlocks; ++i)
  {
    source[static_cast<size_t>(i)] = std::sin(0.05 * i);
    whole.channel(0)[i] = source[static_cast<size_t>(i)];
  }

  auto splitProcessor = MakeProcessor(44100.0, 333.0, 1.0, 0.7, -3.0);
  auto wholeProcessor = MakeProcessor(44100.0, 333.0, 1.0, 0.7, -3.0);
  wholeProcessor.Process(whole.pointers(), whole.pointers(), 1, kBlockSize * kBlocks);

  for (int block = 0; block < kBlocks; ++block)
  {
    for (int i = 0; i < kBlockSize; ++i)
      split.channel(0)[i] = source[static_cast<size_t>(block * kBlockSize + i)];

    splitProcessor.Process(split.pointers(), split.pointers(), 1, kBlockSize);
    for (int i = 0; i < kBlockSize; ++i)
      Check(NearlyEqual(split.channel(0)[i], whole.channel(0)[block * kBlockSize + i], 1e-12),
            "output must not depend on block size");
  }
}

void TestChannelCoherence()
{
  constexpr int kFrames = 512;
  Block block(2, kFrames);
  for (int i = 0; i < kFrames; ++i)
  {
    const double value = std::sin(0.02 * i);
    block.channel(0)[i] = value;
    block.channel(1)[i] = value;
  }

  auto processor = MakeProcessor(48000.0, 177.0, 1.0, 1.0, 0.0);
  processor.Process(block.pointers(), block.pointers(), 2, kFrames);

  for (int i = 0; i < kFrames; ++i)
    Check(NearlyEqual(block.channel(0)[i], block.channel(1)[i]), "stereo channels must share the carrier");
}

void TestInvalidInput()
{
  constexpr int kFrames = 32;
  Block block(1, kFrames);
  block.channel(0)[0] = std::nan("");
  block.channel(0)[1] = INFINITY;

  auto processor = MakeProcessor(48000.0, 220.0, 1.0, 1.0, 0.0);
  processor.Process(block.pointers(), block.pointers(), 1, kFrames);

  for (int i = 0; i < kFrames; ++i)
    Check(IsFinite(block.channel(0)[i]), "non-finite input must not propagate");
}

void TestSampleRates()
{
  const double rates[] = {44100.0, 48000.0, 88200.0, 96000.0, 192000.0};
  for (double rate : rates)
  {
    constexpr int kFrames = 1024;
    Block block(2, kFrames);
    for (int i = 0; i < kFrames; ++i)
    {
      block.channel(0)[i] = std::sin(0.03 * i);
      block.channel(1)[i] = std::sin(0.031 * i);
    }

    auto processor = MakeProcessor(rate, 2000.0, 1.0, 1.0, 12.0);
    processor.Process(block.pointers(), block.pointers(), 2, kFrames);

    for (int channel = 0; channel < 2; ++channel)
      for (int i = 0; i < kFrames; ++i)
        Check(IsFinite(block.channel(channel)[i]) && std::fabs(block.channel(channel)[i]) < 100.0,
              "output must stay finite and bounded");
  }
}

void TestGain()
{
  constexpr int kFrames = 32;
  Block block(1, kFrames);
  for (int i = 0; i < kFrames; ++i)
    block.channel(0)[i] = 0.1;

  auto processor = MakeProcessor(48000.0, 220.0, 0.0, 0.0, 6.020599913279624);
  processor.Process(block.pointers(), block.pointers(), 1, kFrames);

  for (int i = 0; i < kFrames; ++i)
    Check(NearlyEqual(block.channel(0)[i], 0.2, 1e-9), "+6 dB must double the signal");
}

void TestZeroFrames()
{
  Block block(1, 8);
  auto processor = MakeProcessor(48000.0, 220.0, 1.0, 1.0, 0.0);
  processor.Process(block.pointers(), block.pointers(), 1, 0);
  Check(true, "zero frames must not crash");
}

void TestLongRun()
{
  constexpr int kFrames = 256;
  constexpr int kBlocks = 2000;
  Block block(2, kFrames);
  auto processor = MakeProcessor(48000.0, 1234.0, 1.0, 1.0, 0.0);

  for (int blockIndex = 0; blockIndex < kBlocks; ++blockIndex)
  {
    for (int i = 0; i < kFrames; ++i)
    {
      block.channel(0)[i] = std::sin(0.01 * static_cast<double>(blockIndex * kFrames + i));
      block.channel(1)[i] = block.channel(0)[i];
    }

    processor.Process(block.pointers(), block.pointers(), 2, kFrames);

    for (int i = 0; i < kFrames; ++i)
      Check(IsFinite(block.channel(0)[i]), "long run must stay finite");
  }
}

} // namespace

int main()
{
  TestBypass();
  TestFullRingModulation();
  TestBlockInvariance();
  TestChannelCoherence();
  TestInvalidInput();
  TestSampleRates();
  TestGain();
  TestZeroFrames();
  TestLongRun();

  if (gFailures != 0)
  {
    std::fprintf(stderr, "%d check(s) failed\n", gFailures);
    return 1;
  }

  std::printf("all DSP checks passed\n");
  return 0;
}
