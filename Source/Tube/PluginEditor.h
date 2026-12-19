/*
  ==============================================================================

    Tube plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "TubeComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeTubeAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 500;
    static constexpr int kPreferredHeight = 350 + fxmefx::kTopBarHeight;

    FxmeTubeAudioProcessorEditor (FxmeTubeAudioProcessor&);
    ~FxmeTubeAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeTubeAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    TubeComponent tubeComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeTubeAudioProcessorEditor)
};
