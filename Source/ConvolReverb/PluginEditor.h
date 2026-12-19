/*
  ==============================================================================

    ConvolReverb plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ConvolReverbComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmeConvolReverbAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 530;   // the menus' column at a fixed 150 px
    static constexpr int kPreferredHeight = 460 + fxmefx::kTopBarHeight;   // the colour knobs and taller faders

    FxmeConvolReverbAudioProcessorEditor (FxmeConvolReverbAudioProcessor&);
    ~FxmeConvolReverbAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmeConvolReverbAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    ConvolReverbComponent reverbComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmeConvolReverbAudioProcessorEditor)
};
