/*
  ==============================================================================

    Chorus plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "../Common/Theme.h"
#include "PluginEditor.h"

namespace
{
    const auto chorusTint = fxmefx::theme::chorus;
}

FxmeChorusAudioProcessorEditor::FxmeChorusAudioProcessorEditor (FxmeChorusAudioProcessor& p)
    : fxme::ScalableEditor (p, fxmefx::appProperties()),
      audioProcessor (p),
      topBar (JucePlugin_Name, chorusTint),
      chorusComponent (p.getChorus(), p.getApvts(), FxmeChorusAudioProcessor::parameterPrefix, false)
{
    topBar.setPresetBank (p.getPresets());
    topBar.setSettings (fxmefx::appProperties());
    addAndMakeVisible (topBar);
    addAndMakeVisible (chorusComponent);
    setResizable (true, true);
    setResizeLimits (460, 300 + fxmefx::kTopBarHeight, 1600, 1200);
    setSize (kPreferredWidth, kPreferredHeight);
}

FxmeChorusAudioProcessorEditor::~FxmeChorusAudioProcessorEditor() = default;

void FxmeChorusAudioProcessorEditor::paint (juce::Graphics& g)
{
    fxme::paintTintedBackground (g, getLocalBounds().toFloat(), chorusTint);
}

void FxmeChorusAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (fxmefx::kTopBarHeight));
    chorusComponent.setBounds (area);
}
