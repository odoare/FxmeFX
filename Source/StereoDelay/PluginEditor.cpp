/*
  ==============================================================================

    StereoDelay plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "../Common/Theme.h"
#include "PluginEditor.h"

FxmeStereoDelayAudioProcessorEditor::FxmeStereoDelayAudioProcessorEditor (FxmeStereoDelayAudioProcessor& p)
    : fxme::ScalableEditor (p, fxmefx::appProperties()),
      audioProcessor (p),
      topBar (JucePlugin_Name, fxmefx::theme::stereoDelay),
      stereoDelayComponent (p.getStereoDelay(), p.getApvts(), FxmeStereoDelayAudioProcessor::parameterPrefix, false)
{
    topBar.setPresetBank (p.getPresets());
    topBar.setSettings (fxmefx::appProperties());
    addAndMakeVisible (topBar);
    addAndMakeVisible (stereoDelayComponent);
    setResizable (true, true);
    setResizeLimits (500, 350 + fxmefx::kTopBarHeight, 1800, 1300);
    setSize (kPreferredWidth, kPreferredHeight);
}

FxmeStereoDelayAudioProcessorEditor::~FxmeStereoDelayAudioProcessorEditor() = default;

void FxmeStereoDelayAudioProcessorEditor::paint (juce::Graphics& g)
{
    fxme::paintTintedBackground (g, getLocalBounds().toFloat(), fxmefx::theme::stereoDelay);
}

void FxmeStereoDelayAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (fxmefx::kTopBarHeight));
    stereoDelayComponent.setBounds (area);
}
