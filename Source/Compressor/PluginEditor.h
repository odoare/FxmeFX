/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "CompressorComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeCompressorAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 600;
    static constexpr int kPreferredHeight = 300 + fxmefx::kTopBarHeight;

    FxmeCompressorAudioProcessorEditor (FxmeCompressorAudioProcessor&);
    ~FxmeCompressorAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeCompressorAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    CompressorComponent compressorComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeCompressorAudioProcessorEditor)
};
