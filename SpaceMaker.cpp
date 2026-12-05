
#include "SpaceMaker.h"

#include "IPlug_include_in_plug_src.h"
#include "IControls.h"

#include "SpaceMakerGUI.h"
#include "../FMR_Library/FMR_Lib/FMR_ConvPot.h"

#include <algorithm>

// utiliser struct Parameters et SpaceMakerDSP::SetParam pour ne pas dupliquer les infos ?
SpaceMaker::SpaceMaker(const InstanceInfo& info) : iplug::Plugin(info, MakeConfig(SeMr_kNumParams, kNumPresets))
{
  GetParam(SeMr_kSize)->InitInt("Size", 2048, 0, 4095);
  GetParam(SeMr_kFilter)->InitInt("Filter", 2048, 0, 4095);
  GetParam(SeMr_kMix)->InitInt("Mix", 2048, 0, 4095);
  
  GetParam(SeMr_kGate)->InitInt("Noise Gate", 0, 0, 4095);
  GetParam(SeMr_kType)->InitInt("Type", 0, 0, 7);
  GetParam(SeMr_kComp)->InitInt("Compress", 0, 0, 4095);

  GetParam(SeMr_kGateSp)->InitInt("Speed", 1, 0, 2);
  GetParam(SeMr_kGateCl)->InitInt("Clear", 0, 0, 1);

  GetParam(SeMr_kFootSw)->InitInt("Foot Switch", 1, 0, 1);
  
#if IPLUG_EDITOR
  mMakeGraphicsFunc = [&]()
  {
    return MakeGraphics(*this, PLUG_WIDTH, PLUG_HEIGHT, PLUG_FPS, GetScaleForScreen(PLUG_WIDTH, PLUG_HEIGHT));
  };

  mLayoutFunc = [&](IGraphics* pGraphics)
  {
    pGraphics->AttachCornerResizer(EUIResizerMode::Scale, false);
    pGraphics->AttachPanelBackground(COLOR_GRAY);
    SpaceMakerGUI::Build(pGraphics, 0.f, 0.f, 0, true);
	mDSP.setDisplayedLed(true);
  };
#endif
}

void SpaceMaker::OnIdle()
{
#if IPLUG_EDITOR
  if (!GetUI()) return;
  
  for(int l = 0; l < SeMr_kNumLeds ; l++ )
  {
    if ( auto* led = dynamic_cast<ILEDControl*>( GetUI()->GetControlWithTag( kNumStartLED + l) ) )
	{
      float value = GetBypassed() ? 0.0f : mDSP.GetLedValue(l);
      led->SetValue(value);
      if (value != 0.0f)
      {
          led->TriggerWithDecay(mDSP.GetLedDecay(l));
      }
      led->SetHue(mDSP.GetLedColor(l));
      led->SetDirty(true);
    }
  }

#endif
}

#if IPLUG_DSP

void SpaceMaker::OnReset()
{
  mDSP.Reset(GetSampleRate(), std::max(GetBlockSize(), 64));
  SetLatency(mDSP.GetLatency());
}

void SpaceMaker::ProcessBlock(sample** inputs, sample** outputs, int nFrames)
{
  const int nChans = std::min(NOutChansConnected(),SPACE_MAKER_NB_CHANNELS);

  // Conversion unique : SpaceMakerDSP::SetParam (partagée avec le board).
  // lecture de tous les knobs et conversion (mise à l'échelle)
  for (int k = 0; k < mDSP.NumParams(); k++)
    mDSP.SetParam(k, static_cast<float>(GetParam(k)->GetNormalized()));
  
  mDSP.ProcessBlock(inputs, outputs, nFrames, nChans);  
}

#endif
