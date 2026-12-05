#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "SpaceMakerDSP.h"

using namespace iplug;
using namespace igraphics;

const int kNumPresets = 1;

class SpaceMaker final : public Plugin
{
public:
  SpaceMaker(const InstanceInfo& info);
  ~SpaceMaker() override = default;

  void OnIdle() override;

#if IPLUG_DSP
  void ProcessBlock(sample** inputs, sample** outputs, int nFrames) override;
  void OnReset() override;

private:
  SpaceMakerDSP mDSP;
#endif
};
