
#include "SpaceMakerDSP.h"

#include "../FMR_Library/FMR_Lib/FMR_Resampler.h"
#include "../FMR_Library/FMR_Lib/FMR_ConvPot.h"


using iplug::sample;

namespace
{
  // Ordre = EParams du VST3 autonome. Noms stables : ne jamais les renommer.
  constexpr const char* kParamNames[] = { "Size", "Filter", "Mix", "Gate", "Type", "Compress", "Speed", "Clear", "footSw"};
  // Valeurs initiales de SpaceMaker.cpp, normalisées 0..1.
  // valeurs redondantes avec Parameters dans SpaceMakerDPS.h ! Est-ce que l'on peut se passer de l'un ou de l'autres ?
  constexpr float kParamDefaults[] = { 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 1.0f };

  inline float Clamp01(float val) { return std::clamp(val, 0.0f, 1.0f); }
  inline int Steps(float val, int n) { return static_cast<int>(std::lround(Clamp01(val) * n)); }
}

SpaceMakerDSP::SpaceMakerDSP()
{
  mReverb = std::make_unique<Reverb8>();

  mRate = std::make_unique<FMR_RateAdapter<sample>>();
}

SpaceMakerDSP::~SpaceMakerDSP() = default;

void SpaceMakerDSP::Reset(double sampleRate, int blockSize)
{
  // Le moteur tourne à 48 kHz ; le resampler adapte la fréquence du host.
  mRate->Init(sampleRate, std::max(blockSize, 64));
  ResetEngine();
}

void SpaceMakerDSP::ResetEngine()
{
}

int SpaceMakerDSP::GetLatency() const
{
  return mRate->Latency();
}

void SpaceMakerDSP::SetLed(int led, float color, float value, int decay)
{
    pedalLed[led].color = color;
    pedalLed[led].value = value;
    pedalLed[led].decay = decay;
}

float SpaceMakerDSP::GetLedColor(int led)
{
    return pedalLed[led].color;
}

float SpaceMakerDSP::GetLedValue(int led)
{
    return pedalLed[led].value;
}

int SpaceMakerDSP::GetLedDecay(int led)
{
    return pedalLed[led].decay;
}

const char* SpaceMakerDSP::ParamName(int k) const
{
  return (k >= 0 && k < SeMr_kNumParams) ? kParamNames[k] : "";
}

float SpaceMakerDSP::ParamDefault(int k) const
{
  return (k >= 0 && k < SeMr_kNumParams) ? kParamDefaults[k] : 0.5f;
}

void SpaceMakerDSP::SetParam(int k, float val)
{
  switch (k)
  {
    case SeMr_kSize:	// Reverb size
						mParams.KrSize = PotCurve_0_23[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SeMr_kFilter:	// LP = de 500 à 5KHz  avec courbe 0-10%-100%
						// HP = de  50 à 500Hz avec courbe 100-10%-0
						mParams.FreqRevFilter_LP = 500.0f + 4500.0f * ( 1.0f - PotCurve_0_10[ 4095 - static_cast<unsigned short int>(Steps(val, 4095)) ] );
						mParams.FreqRevFilter_HP = 50.0f + 450.0f * PotCurve_0_10[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SeMr_kMix:		// Mix
						mParams.MixReverb = 1.0f - PotCurve_0_40[ 4095 - static_cast<unsigned short int>(Steps(val, 4095)) ];
						//mParams.MixReverb = 1.0f - PotCurve_0_30[ 4095 - static_cast<unsigned short int>(Steps(val, 4095)) ];
						mParams.MixDry    = 1.0f - PotCurve_0_10[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;

	case SeMr_kGate :	mParams.Threshold = 0.100f * PotCurve_0_10[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SeMr_kType:	// reverb type
						mParams.Type = Steps(val, 7);
						break;
    case SeMr_kComp:	// reverb Compress
						mParams.Compress = Steps(val, 4095);
						break;
						
    case SeMr_kGateSp:	// gate speed
						mParams.GateSpeed = Steps(val, 2);
						break;
    case SeMr_kGateCl:	// clear enable
						mParams.Clear = Steps(val, 1);
						break;

    case SeMr_kFootSw:	mParams.footSw = Steps(val, 1); break;
    default: break;
  }
}
	
void SpaceMakerDSP::ProcessBlock( sample** inputs, sample** outputs, int nFrames, int nChans )
{
  
  if (mRate->Active())
  {
    // Host -> 48 kHz -> moteur -> host, par tranches <= MaxBlock().
    for (int done = 0; done < nFrames; )
    {
      const int n = std::min(nFrames - done, mRate->MaxBlock());

      sample* in[SPACE_MAKER_NB_CHANNELS];
      sample* out[SPACE_MAKER_NB_CHANNELS];

      for (int c = 0; c < nChans; c++)
      {
        in[c] = inputs[c] + done;
        out[c] = outputs[c] + done;
      }

      const int n48 = mRate->ToEngine(in, n, nChans);
      ProcessEngine(mRate->Planar(), mRate->Planar(), n48, nChans, mParams);
      mRate->FromEngine(n48, out, n, nChans);

      done += n;
    }
  }
  else
  {
    ProcessEngine(inputs, outputs, nFrames, nChans, mParams);
  }
}

void SpaceMakerDSP::ProcessEngine(sample** inputs, sample** outputs, int nFrames, int nChans, const Parameters& params)
{
  float inputL, inputR;
  float VoutReverbL, VoutReverbR;
  
  // send filter and type to reverb
  mReverb->SetEq(mParams.FreqRevFilter_HP, mParams.FreqRevFilter_LP);
  mReverb->Request(mParams.Type);
  mReverb->SetCompressor(mParams.Compress);
  mReverb->SetNoiseGate(mParams.Threshold, mParams.GateSpeed, mParams.Clear);
  
  for (int s = 0; s < nFrames; s++)
  {
    if( params.footSw == 1 )
	{
		activateReverb = true;
		SetLed(SeMr_kCtrlLED, LedBleue, 1.0f, 0);
	}
	else
	{
		activateReverb = false;
		SetLed(SeMr_kCtrlLED, LedBleue, 0.0f, 0);
	}
	
	inputL = inputs[0][s];
	if( nChans > 1 )	inputR = inputs[1][s];
	else				inputR = inputL;

	mReverb->Process( inputL, inputR, &VoutReverbL, &VoutReverbR, mParams.KrSize, mParams.MixReverb, mParams.MixDry, activateReverb );

	// send to output
	outputs[0][s] = VoutReverbL;
	outputs[1][s] = VoutReverbR;

  }
}
