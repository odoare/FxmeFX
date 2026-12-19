/*
  ==============================================================================

    Equalizer plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "EqualizerComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeEqualizerAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 600;
    static constexpr int kPreferredHeight = 700 + fxmefx::kTopBarHeight;

    FxmeEqualizerAudioProcessorEditor (FxmeEqualizerAudioProcessor&);
    ~FxmeEqualizerAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeEqualizerAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    EqualizerComponent equalizerComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeEqualizerAudioProcessorEditor)
};
