/*
  ==============================================================================

    Tube plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "../Common/Theme.h"
#include "PluginEditor.h"

FxmeTubeAudioProcessorEditor::FxmeTubeAudioProcessorEditor (FxmeTubeAudioProcessor& p)
    : fxme::ScalableEditor (p, fxmefx::appProperties()),
      audioProcessor (p),
      topBar (JucePlugin_Name, fxmefx::theme::tube),
      tubeComponent (p.getTube(), p.getApvts(), FxmeTubeAudioProcessor::parameterPrefix, false)
{
    topBar.setPresetBank (p.getPresets());
    topBar.setSettings (fxmefx::appProperties());
    addAndMakeVisible (topBar);
    addAndMakeVisible (tubeComponent);
    setResizable (true, true);
    setResizeLimits (400, 300 + fxmefx::kTopBarHeight, 1600, 1200);
    setSize (kPreferredWidth, kPreferredHeight);
}

FxmeTubeAudioProcessorEditor::~FxmeTubeAudioProcessorEditor() = default;

void FxmeTubeAudioProcessorEditor::paint (juce::Graphics& g)
{
    fxme::paintTintedBackground (g, getLocalBounds().toFloat(), fxmefx::theme::tube);
}

void FxmeTubeAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (fxmefx::kTopBarHeight));
    tubeComponent.setBounds (area);
}
