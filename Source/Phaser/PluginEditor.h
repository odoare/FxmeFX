/*
  ==============================================================================

    Phaser plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "PhaserComponent.h"
#include "../Common/TopBar.h"
#include "../Common/AppSettings.h"

class FxmePhaserAudioProcessorEditor  : public fxme::ScalableEditor   // the GUI size, behind the top bar's gear
{
public:
    static constexpr int kPreferredWidth  = 620;   // three combos in the row
    static constexpr int kPreferredHeight = 420 + fxmefx::kTopBarHeight;   // room for the LFO display

    FxmePhaserAudioProcessorEditor (FxmePhaserAudioProcessor&);
    ~FxmePhaserAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FxmePhaserAudioProcessor& audioProcessor;
    fxmefx::TopBar topBar;
    PhaserComponent phaserComponent;

    // FxmeSlider's right-click value entry puts a TextEditor on screen, so the
    // editor owns one focus fixer (see FxmeTools/components/TextEntryFocusFixer.h).
    fxme::TextEntryFocusFixer textEntryFixer { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxmePhaserAudioProcessorEditor)
};
