/*
  ==============================================================================

    Reverb plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ReverbComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeReverbAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 560;
    static constexpr int kPreferredHeight = 340 + fxmefx::kTopBarHeight;

    FxmeReverbAudioProcessorEditor (FxmeReverbAudioProcessor&);
    ~FxmeReverbAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeReverbAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    ReverbComponent reverbComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeReverbAudioProcessorEditor)
};
