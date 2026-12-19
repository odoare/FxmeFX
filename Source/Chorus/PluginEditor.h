/*
  ==============================================================================

    Chorus plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ChorusComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeChorusAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 560;
    static constexpr int kPreferredHeight = 420 + fxmefx::kTopBarHeight;   // room for the LFO display

    FxmeChorusAudioProcessorEditor (FxmeChorusAudioProcessor&);
    ~FxmeChorusAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeChorusAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    ChorusComponent chorusComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeChorusAudioProcessorEditor)
};
