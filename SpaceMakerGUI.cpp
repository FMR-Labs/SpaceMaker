
#include "SpaceMakerGUI.h"
#include "IControls.h"
#include "../FMR_Library/FMR_Pedal/PedalFactory.h"

#ifdef __APPLE__
  #include "mac_assets.h"
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, data, sizeof(data), n)
#else
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, n)
#endif

// Levier 2 positions sur bitmap à 3 frames : ne s'arrête jamais au milieu.
class IBSnapLeverControl : public iplug::igraphics::IBKnobControl
{
public:
  using IBKnobControl::IBKnobControl;

  void OnMouseDrag(float x, float y, float dX, float dY, const iplug::igraphics::IMouseMod& mod) override
  {
    IBKnobControl::OnMouseDrag(x, y, dX, dY, mod);
    SetValue(GetValue() < 0.5 ? 0.0 : 1.0);
    SetDirty(true);                      // renvoie la valeur snappée au paramètre
  }

  void OnMouseUp(float x, float y, const iplug::igraphics::IMouseMod& mod) override
  {
    SetValue(GetValue() < 0.5 ? 0.0 : 1.0);
    SetDirty(true);
	
	IBKnobControl::OnMouseUp(x, y, mod);
  }
};

void SpaceMakerGUI::Build(iplug::igraphics::IGraphics* pGraphics, float x, float y, int slot, bool displayLed)
{
	using namespace iplug::igraphics;

	const IBitmap knobBitmap = LOAD_BMP(KNOB_NUM_FN, kKnobNum, 101);
	const IBitmap rotaryBitmap = LOAD_BMP(ROTARY_8_FN, kRotary8, 8);
	const IBitmap switchBitmap = LOAD_BMP(SWITCH_H_FN, kSwitchH, 3);
	const IBitmap footswBitmap = LOAD_BMP(FOOTSW_FN, kFootSw, 2);
	const IBitmap boitierBitmap = LOAD_BMP(BOITIER_FN, kBoitier, 1);

	const IBitmap fondBitmap = LOAD_BMP(SPACEMAKER_FN, kSpaceMaker, 1);
	
	auto at = [&](const IRECT& r) { return r.GetTranslated(x, y); };

	const IRECT boitier = at(IRECT(0, 0, 266, 535));
	const IRECT Led = at(IRECT(93, 320, 173, 418));
	const IRECT faceAvant = at(IRECT(7, 48, 259, 528));

// 46 - 104 - 162 - 220
// 46 -    133    - 220
	const IRECT sizeKnob   = at(IRECT(6, 68, 86, 148));
	const IRECT FilterKnob = at(IRECT(93, 68, 173, 148));
	const IRECT mixKnob    = at(IRECT(180, 68, 260, 148));

	const IRECT gateKnob = at(IRECT(6, 190, 86, 270));
	const IRECT typeKnob = at(IRECT(93, 190, 173, 270));
	const IRECT compKnob = at(IRECT(180, 190, 260, 270));

	const IRECT gateSpSwitch = at(IRECT(6, 277, 86, 357));
	const IRECT gateClSwitch = at(IRECT(93, 277, 173, 357));

	const IRECT inputLed = at(IRECT(68, 394, 198, 532));
	const IRECT footSw = at(IRECT(88, 414, 178, 512));
  
	pGraphics->AttachControl(new IBitmapControl(boitier, boitierBitmap));
	pGraphics->AttachControl(new ILEDControl(Led, LedRouge),  slot + SeMr_kCtrlLED  + kNumStartLED);
	pGraphics->AttachControl(new IBitmapControl(faceAvant, fondBitmap));

	pGraphics->AttachControl(new IBKnobControl(sizeKnob, knobBitmap,   slot + SeMr_kSize));
	pGraphics->AttachControl(new IBKnobControl(FilterKnob, knobBitmap, slot + SeMr_kFilter));
	pGraphics->AttachControl(new IBKnobControl(mixKnob, knobBitmap,   slot + SeMr_kMix));

	pGraphics->AttachControl(new IBKnobControl(gateKnob, knobBitmap,   slot + SeMr_kGate));
	pGraphics->AttachControl(new IBKnobControl(typeKnob, rotaryBitmap, slot + SeMr_kType));
	pGraphics->AttachControl(new IBKnobControl(compKnob, knobBitmap,   slot + SeMr_kComp));

	pGraphics->AttachControl(new IBKnobControl(gateSpSwitch, switchBitmap, slot + SeMr_kGateSp, EDirection::Horizontal));
	pGraphics->AttachControl(new IBSnapLeverControl(gateClSwitch, switchBitmap, slot + SeMr_kGateCl, EDirection::Horizontal));

	pGraphics->AttachControl(new IBSwitchControl(footSw, footswBitmap, slot + SeMr_kFootSw));
}

PEDAL_FACTORY(SpaceMaker, SpaceMakerDSP, SpaceMakerGUI)