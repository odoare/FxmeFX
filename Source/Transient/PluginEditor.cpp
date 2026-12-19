/*
  ==============================================================================

    Transient plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "../Common/Theme.h"
#include "PluginEditor.h"

FxmeTransientAudioProcessorEditor::FxmeTransientAudioProcessorEditor (FxmeTransientAudioProcessor& p)
    : fxme::ScalableEditor (p, fxmefx::appProperties()),
      audioProcessor (p),
      topBar (JucePlugin_Name, fxmefx::theme::transient),
      transientComponent (p.getTransient(), p.getApvts(), FxmeTransientAudioProcessor::parameterPrefix, false)
{
    topBar.setPresetBank (p.getPresets());
    topBar.setSettings (fxmefx::appProperties());
    addAndMakeVisible (topBar);
    addAndMakeVisible (transientComponent);
    setResizable (true, true);
    setResizeLimits (400, 160 + fxmefx::kTopBarHeight, 1600, 1200);
    setSize (kPreferredWidth, kPreferredHeight);
}

FxmeTransientAudioProcessorEditor::~FxmeTransientAudioProcessorEditor() = default;

void FxmeTransientAudioProcessorEditor::paint (juce::Graphics& g)
{
    fxme::paintTintedBackground (g, getLocalBounds().toFloat(), fxmefx::theme::transient);
}

void FxmeTransientAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (fxmefx::kTopBarHeight));
    transientComponent.setBounds (area);
}
