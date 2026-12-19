/*
  ------------------------------------------------------------------------------
    AppSettings.h

    Each FxmeFX plugin's machine-wide settings (one file on disk per plugin,
    named after it, shared by every instance and every session; see FxmeTools
    presets/PluginSettings.h for where it lives). Holds the GUI size
    (fxme::ScalableEditor), behind the top bar's gear.

    For the plugin editors only: it names the file after JucePlugin_Name, so
    it must not be included by the effect components that Camshaft,
    MechanOdd and the others compile into their own targets.

    Author: Olivier Doaré, github.com/odoare
  ------------------------------------------------------------------------------
*/

#pragma once

#include <JuceHeader.h>

namespace fxmefx
{

inline juce::ApplicationProperties& appProperties()
{
    return fxme::pluginSettings (JucePlugin_Name);
}

} // namespace fxmefx
