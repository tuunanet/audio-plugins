// SPDX-License-Identifier: MIT
#include "UI/EditorLayout.h"

#include "config.h"
#include "IGraphics.h"
#include "IControls.h"
#include "Parameters/ParameterIDs.h"

using namespace iplug::igraphics;

namespace {

const IColor kBackground(255, 14, 16, 20);
const IColor kAccent(255, 96, 220, 186);
const IColor kText(255, 214, 220, 226);

const IText kLabelText = DEFAULT_LABEL_TEXT.WithFGColor(kText);
const IText kValueText = DEFAULT_VALUE_TEXT.WithFGColor(kAccent);

const IVStyle kKnobStyle = DEFAULT_STYLE.WithLabelText(kLabelText).WithValueText(kValueText);

} // namespace

namespace robotvoice {

void BuildEditor(iplug::igraphics::IGraphics* pGraphics)
{
  pGraphics->AttachPanelBackground(kBackground);
  pGraphics->LoadFont("Roboto-Regular", ROBOTO_FN);
  pGraphics->AttachCornerResizer(EUIResizerMode::Scale, false);

  const IRECT bounds = pGraphics->GetBounds();
  const IRECT titleArea(bounds.L + 24.f, bounds.T + 16.f, bounds.R - 24.f, bounds.T + 44.f);
  pGraphics->AttachControl(new ITextControl(titleArea, "ROBOT VOICE", IText(20.f, kAccent, "Roboto-Regular", EAlign::Near)));

  const int params[] = {kCarrierHz, kDepth, kMix, kOutputGain};
  const char* labels[] = {"Carrier", "Depth", "Mix", "Output"};

  const float left = bounds.L + 24.f;
  const float top = bounds.T + 64.f;
  const float height = bounds.B - top - 20.f;
  const float width = (bounds.W() - 48.f) / 4.f;

  for (int i = 0; i < 4; ++i)
  {
    const float x = left + width * static_cast<float>(i);
    const IRECT knobArea(x, top, x + width, top + height);
    pGraphics->AttachControl(new IVKnobControl(knobArea, params[i], labels[i], kKnobStyle));
  }

  const IRECT footer(bounds.L + 24.f, bounds.B - 18.f, bounds.R - 24.f, bounds.B - 4.f);
  pGraphics->AttachControl(new ITextControl(footer, "Tuunanet", IText(10.f, kText, "Roboto-Regular", EAlign::Far)));
}

} // namespace robotvoice
