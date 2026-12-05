#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "../FMR_Library/FMR_Lib/FMR_DSP_float.h"

#include "../FMR_Library/FMR_Pedal/IPedal.h"
#include "../FMR_Library/FMR_Pedal/PedalConst.h"

#include "../FMR_Library/FMR_Reverb/FMR_Reverb8.h"

#include <memory>
#include <array>

#define SPACE_MAKER_NB_CHANNELS 2

enum SeMr_EParams
{
	SeMr_kSize=0,
	SeMr_kFilter,
	SeMr_kMix,
	SeMr_kGate,
	SeMr_kType,
	SeMr_kComp,
	SeMr_kGateSp,
	SeMr_kGateCl,
	SeMr_kFootSw,
	SeMr_kNumParams
};

enum SeMr_EControlTags
{
	SeMr_kCtrlLED = 0,
	SeMr_kNumLeds
};

template <typename T> class FMR_RateAdapter;

class SpaceMakerDSP : public IPedal
{
public:
  struct Parameters
  {
	float KrSize = 0.1f;
	float FreqRevFilter_LP = 5000.0f;
	float FreqRevFilter_HP = 100.0f;
	float MixReverb = 0.5f;
	float MixDry = 0.9f;
	float Threshold = 0.0f;
	unsigned char Type = 0;
	unsigned short int Compress = 2048;
	
	unsigned char Clear = 0;
	unsigned char GateSpeed = 0;
	
    unsigned short int footSw = 1;
  };

  SpaceMakerDSP();
  ~SpaceMakerDSP();

  SpaceMakerDSP(const SpaceMakerDSP&) = delete;
  SpaceMakerDSP& operator=(const SpaceMakerDSP&) = delete;

  void Reset(double sampleRate, int blockSize);

  void ProcessBlock(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans );

  int GetLatency() const;

  // IPedal (utilisé par le board : moteur seul, 48 kHz, en place)
  const char* Id() const override { return "SpaceMaker"; }
  
  int NumParams() const override { return SeMr_kNumParams; }
  int NumLeds() const override { return SeMr_kNumLeds; }

  const char* ParamName(int k) const override;
  float ParamDefault(int k) const override;
  void SetParam(int k, float norm) override;
  void ResetEngine() override;
  void Process(iplug::sample** io, int nFrames, int nChans) override
  {
    ProcessEngine(io, io, nFrames, nChans, mParams);
  }

  void SetLed(int led, float color, float value, int decay);
  float GetLedColor(int led);
  float GetLedValue(int led);
  int GetLedDecay(int led);
  
  void setDisplayedLed(bool value) {displayedLed = value;}

private:
  void ProcessEngine(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans, const Parameters& params);

  Parameters mParams;
  std::unique_ptr<FMR_RateAdapter<iplug::sample>> mRate;

  std::unique_ptr<Reverb8> mReverb;
  bool activateReverb = false;

  bool displayedLed = false;
  
  struct myLed
  {
      float color = 0.0f;
      float value = 0.0f;
      int decay = 1;
  };
  std::array<myLed, SeMr_kNumLeds> pedalLed;
};
