/*
  ==============================================================================

    Flanger plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "../Common/Theme.h"
#include "PluginEditor.h"

namespace
{
    const auto flangerTint = fxmefx::theme::flanger;
}

FxmeFlangerAudioProcessorEditor::FxmeFlangerAudioProcessorEditor (FxmeFlangerAudioProcessor& p)
    : fxme::ScalableEditor (p, fxmefx::appProperties()),
      audioProcessor (p),
      topBar (JucePlugin_Name, flangerTint),
      flangerComponent (p.getFlanger(), p.getApvts(), FxmeFlangerAudioProcessor::parameterPrefix, false)
{
    topBar.setPresetBank (p.getPresets());
    topBar.setSettings (fxmefx::appProperties());
    addAndMakeVisible (topBar);
    addAndMakeVisible (flangerComponent);
    setResizable (true, true);
    setResizeLimits (460, 300 + fxmefx::kTopBarHeight, 1600, 1200);
    setSize (kPreferredWidth, kPreferredHeight);
}

FxmeFlangerAudioProcessorEditor::~FxmeFlangerAudioProcessorEditor() = default;

void FxmeFlangerAudioProcessorEditor::paint (juce::Graphics& g)
{
    fxme::paintTintedBackground (g, getLocalBounds().toFloat(), flangerTint);
}

void FxmeFlangerAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (fxmefx::kTopBarHeight));
    flangerComponent.setBounds (area);
}
