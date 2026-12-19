# FxmeFX

A collection of 19 classical effect plugins by **FX-Mechanics**. Almost everything needed to get started with mixing is here.

This series of plugins is now compatible with the FxmeNet distributed network computing system. Visit [FxmeNet repo](https://github.com/odoare/FxmeNet) for more info.

Each effect is a self-contained DSP class plus a matching GUI component, wrapped
in a minimal `AudioProcessor` / `AudioProcessorEditor` so they can be used both
as standalone plugins (the targets built here) and as building blocks inside
larger projects (the same classes are reused, for example, in the FxmeSampler
drum kits).

## Plugins

| Name             | Plugin code | Description                                    |
| ---------------- | ----------- | ---------------------------------------------- |
| FxmeCompressor   | `COMP`      | Compressor with peak/RMS detector, three release modes (Linear / Opto / Vintage), soft-knee and gain-reduction meter. A high-pass and a low-pass on the detector, and a side-chain input (Ext SC). |
| FxmeEqualizer    | `EQUL`      | 5-band parametric EQ. Each band switches between Lowpass, Highpass, Peak, Low Shelf and High Shelf, with an interactive frequency-response graph. Each band works on both channels (Stereo), or only on the Mid or the Side of a stereo signal: see "FxmeEqualizer: Mid / Side" below. |
| FxmeTube         | `TUBE`      | Valve / tube saturation with four models (Standard, Dynamic, Triode, Class-AB), bias, tone and power-supply sag. |
| FxmeTransient    | `TRNS`      | SPL-style transient designer using the Differential Envelope Technique - independent attack and sustain shaping. |
| FxmeStereoDelay  | `SDEL`      | Stereo delay with cross-feedback and a lowpass in the feedback path. Each side's delay time reads three ways, chosen per side: seconds, a proportion of a whole note locked to the host tempo, or a multiple of the period of the last MIDI note (which tunes the line to it). A Ping-pong switch crosses the feedback, so the repeats bounce from one side to the other. |
| FxmeConvolReverb | `CREV`      | Convolution reverb (WDL engine) with six embedded impulse responses, length / shape / start-offset shaping, plus an "External…" slot for loading a user IR. Every IR, built-in or external, is normalised to the same energy on load, so a long hall is no louder than a small room. (Sessions saved with an earlier version keep the IRs' own level.) The Forest and Council Chamber IRs, stored as omni / side channels, are decoded to left / right on load. |
| FxmeCab          | `CABN`      | Stereo cabinet/IR loader. Two independent mono-IR slots (one per output channel), 19 embedded cabinet IRs, plus a Load... button on each side for an IR file of your own (WAV, AIFF or FLAC, kept in the session and in presets), output gain. Every IR is normalised to the same energy on load, so all cabinets play at the same level. (Sessions saved with an earlier version keep the IRs' own level.) |
| FxmeOct          | `OCTV`      | Boss OC-2-style monophonic octaver. Schmitt-trigger zero-crossing + ÷2 / ÷4 flip-flops, envelope-tracked square synthesis, dry / -1 oct / -2 oct mix, detection LPF and tone LPF. Zero latency, stable on bass. |
| FxmeLimiter      | `LIMT`      | Look-ahead brickwall limiter / maximizer. A short look-ahead lets the gain envelope duck before a peak arrives; Drive pushes the signal into the ceiling, and a final hard clamp guarantees the output never exceeds it. Drive / Ceiling / Release controls and a gain-reduction meter. |
| FxmeFreeze       | `FRZE`      | Spectral freeze (paulstretch-style FFT wash). Engaging it freezes the window of input *preceding* the switch, so the wash starts in the very next block. Mix and stereo Width. |
| FxmeChorus       | `CHOR`      | Stereo chorus. Two to four modulated delay taps per channel, spread evenly around one LFO cycle, no feedback. Rate / Depth / Delay / Voices / Width / Mix, free-running or tempo-synced. |
| FxmeFlanger      | `FLNG`      | Stereo flanger. One very short modulated delay per channel with bipolar feedback - positive sharpens the comb into the jet whoosh, negative inverts it for the hollow variant. Delay places the comb, Depth sets the sweep. Free-running or tempo-synced. |
| FxmeReverb       | `FVRB`      | Algorithmic stereo reverb (WDL's Freeverb-derived engine). Pre-delay, Size, Damping and Width of the tail, Low cut and High cut on the reverb only, Mix and Output; the On switch fades and clears the tail. |
| FxmePhaser       | `PHSR`      | Stereo phaser. 2 to 12 first-order allpass sections per channel swept by one LFO, with bipolar feedback. Freq is the sweep centre, Depth the excursion in octaves (up to 2.5 either way). Free-running or tempo-synced. |
| FxmeGate         | `GATE`      | Noise gate and downward expander. Threshold with hysteresis, Range, Attack / Hold / Release, a Gate or Expander (ratio) mode, a high-pass and a low-pass on the detector with a Listen switch to hear it, optional look-ahead (0 to 5 ms, reported as latency), stereo-linked detection, a side-chain input (Ext SC). A meter shows the detector's level against the threshold (which can be dragged) and the gain, and a LED the state (open, hold, closed). |
| FxmeCrusher      | `CRSH`      | Bit and sample-rate crusher, after an old sampler's signal path. Drive into a converter that clips at full scale, Bits (1 to 24, fractional) with a mid-tread, mid-rise or mu-law quantizer, Rate (200 Hz up to Off), Jitter on the hold length, dither Noise, a Clean anti-alias filter and a Smooth reconstruction filter, Mix and Output. A waveform view shows the steps, input against output. |
| FxmeDeEsser      | `DESS`      | De-esser. A band-pass (Frequency, Q) or high-pass detector on the sidechain, Threshold, Range and a single Speed knob; Wideband (the whole signal turned down) or Split band (only the band, through a dynamic bell or high shelf); Relative detection (the band against the whole signal, so the threshold holds at any level); Linked or Mid-only stereo; Listen to hear the band. A spectrum shows the detector's band, whose handle drags the frequency, and a meter the band's level against the threshold and the reduction. |
| FxmeTape         | `TAPE`      | Tape saturation and colour: the magnetic hysteresis of tape (a Jiles-Atherton model, 2x or 4x oversampled) between the record pre-emphasis and the playback de-emphasis of the chosen Speed (7.5, 15, 30 ips) and EQ (NAB, IEC), then the playback head's loss and bump. Drive, Saturation, Bias (under-biased grit to over-biased darkness), three tape types, Hiss, Auto gain, Mix and Output. A display of the hysteresis loop and input and output VU meters. No wow or flutter: a colouring tool, not a transport. Measurements in `doc/Tape/`. |
| FxmeNeuralAmp    | `NAMP`      | Plays neural amp and pedal models: [Neural Amp Modeler](https://github.com/sdatkinson/neural-amp-modeler) files (`.nam`: WaveNet A1 and A2, LSTM) and Keras models, through NeuralAudio. Input, a noise Gate before the model, Bass / Mid / Treble after it, Mix and Output; Mono (one model on the sum) or Dual mono; input calibration in dBu and loudness normalisation. The model is kept in the session and in presets. No cabinet: chain FxmeCab after it. VST3, CLAP and AU only (no Pd external). |

All plugins build as **VST3**, **CLAP**, **AU** (macOS) and a **Standalone** application,
and also as headless **Pure Data externals** — see the dedicated section below
(all but FxmeNeuralAmp, which loads model files).

## Screenshots

| | |
| :---: | :---: |
| **FxmeCompressor** | **FxmeEqualizer** |
| ![FxmeCompressor](doc/FxmeCompressor.png) | ![FxmeEqualizer](doc/FxmeEqualizer.png) |
| **FxmeTube** | **FxmeTransient** |
| ![FxmeTube](doc/FxmeTube.png) | ![FxmeTransient](doc/FxmeTransient.png) |
| **FxmeStereoDelay** | **FxmeConvolReverb** |
| ![FxmeStereoDelay](doc/FxmeStereoDelay.png) | ![FxmeConvolReverb](doc/FxmeConvolReverb.png) |
| **FxmeCab** | **FxmeOct** |
| ![FxmeCab](doc/FxmeCab.png) | ![FxmeOct](doc/FxmeOct.png) |
| **FxmeLimiter** | **FxmeFreeze** |
| ![FxmeLimiter](doc/FxmeLimiter.png) | ![FxmeFreeze](doc/FxmeFreeze.png) |
| **FxmeChorus** | **FxmeFlanger** |
| ![FxmeChorus](doc/FxmeChorus.png) | ![FxmeFlanger](doc/FxmeFlanger.png) |
| **FxmePhaser** | **FxmeGate** |
| ![FxmePhaser](doc/FxmePhaser.png) | ![FxmeGate](doc/FxmeGate.png) |
| **FxmeCrusher** | **FxmeDeEsser** |
| ![FxmeCrusher](doc/FxmeCrusher.png) | ![FxmeDeEsser](doc/FxmeDeEsser.png) |
| **FxmeTape** | **FxmeNeuralAmp** |
| ![FxmeTape](doc/FxmeTape.png) | ![FxmeNeuralAmp](doc/FxmeNeuralAmp.png) |

## Installing

Download the zip for your platform from the
[latest release](https://github.com/odoare/FxmeFX/releases) and copy the
bundles into the folder your host scans.

### Linux

```bash
unzip FxmeFX-VST3-Linux-x86_64.zip -d ~/.vst3
unzip FxmeFX-CLAP-Linux-x86_64.zip -d ~/.clap
```

### Windows

Copy the `.vst3` folders into `C:\Program Files\Common Files\VST3\` and the
`.clap` files into `C:\Program Files\Common Files\CLAP\`.

### macOS

Copy the `.vst3` bundles into `~/Library/Audio/Plug-Ins/VST3/`, the `.clap`
bundles into `~/Library/Audio/Plug-Ins/CLAP/` and the `.component` bundles
into `~/Library/Audio/Plug-Ins/Components/`.

These builds are **not notarised**, so macOS quarantines anything downloaded
from a browser and the DAW then skips the plugin without saying why. Clear the
quarantine flag after copying:

```bash
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Fxme*.vst3
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/CLAP/Fxme*.clap
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/Fxme*.component
```

Then rescan in the host (Logic revalidates AUs on launch; most other hosts have
a "rescan plugins" button). A host caches the module, so a reinstall over a
running DAW needs a restart to take effect.

## FxmeEqualizer: Mid / Side

Each of the five bands has a mode, so it can shape the centre of a stereo
mix apart from its sides:

- **St (Stereo)**: the band filters the left and the right channel, as an
  ordinary equalizer does.
- **M (Mid)**: the band filters only the mid signal, `M = (L + R) / 2`: what
  the two channels have in common (a lead vocal, the kick, the bass).
- **S (Side)**: the band filters only the side signal, `S = (L - R) / 2`: what
  differs between them (the width, the room, wide guitars and stereo effects).

A click on a band's button steps through **Off, St, M, S** and back to Off;
the button's text names the band and, once it is on, its mode. A double-click
on a band's handle in the graph switches the band off, or back on in the mode
it has. In the graph, the bands that work on the Mid or the Side are drawn
dashed. The solid curve is the response of the signal's mid (Stereo and Mid
bands); when a Side band is on, a second, dashed curve shows the response of
the side (Stereo and Side bands).

Typical uses: cut the low end of the side only (a high-pass in S mode, so the
bass stays centred and mono-compatible), brighten the mid for a vocal without
touching the width, or lift the highs of the side for more air. The bands run
in order, each in its own domain. When no band is in Mid or Side mode the
equalizer works as before, and sessions saved before the modes existed sound
the same.

With a mono or a multichannel track, a Mid band filters every channel and a
Side band does nothing (there is no side signal).

## Side-chain: FxmeCompressor and FxmeGate

Both have a side-chain input, so another track can drive their dynamics:
ducking a bass under a kick, opening a noise with a snare.

1. Route the track to the plugin's side-chain input. How depends on the host:
   a side-chain menu in the plugin's header or device (Logic, Ableton Live,
   Bitwig), activating the plugin's side-chain bus (Cubase), or sending to
   channels 3 and 4 of the track holding the plugin (Reaper).
2. Turn on **Ext SC** in the plugin.

The switch decides, not the routing: an active side-chain input changes
nothing until Ext SC is on, and with Ext SC on but no side-chain input the
effect keeps listening to its own input. Ext SC belongs to the routing, so
loading a preset leaves it as it is.

The detector's filters (**SC HP** and **SC LP**) shape the side-chain signal
too, and the gate's **Listen** plays it. The compressor's **Pre Gain** drives
its input, not the side-chain.

The Pure Data externals have no side-chain input and no Ext SC inlet.

## FxmeNeuralAmp: models

FxmeNeuralAmp plays [Neural Amp Modeler](https://github.com/sdatkinson/neural-amp-modeler)
captures of amps and pedals: the `.nam` files shared on TONE3000 (formerly
ToneHunt), or ones you train yourself. Keras models (`.json`, e.g. GuitarML's)
load too. No model comes with the plugin.

- **Loading.** Drop a `.nam` file on the plugin, use **Load...**, or pick one in
  the browser, which lists the files under `FX-Mechanics/Models/NAM` in your
  user data folder (`~/.config` on Linux, `~/Library/Application Support` on
  macOS, `%APPDATA%` on Windows; subfolders included; "Open the models folder"
  creates it). The model is then **stored in the session and in the effect's
  presets** (compressed, a few hundred kB): the file is not needed afterwards,
  and a session opens on another machine with its amp.
- **Presets.** A preset saved with a model brings it back. The factory presets
  have none: they set the gate and the tone stack and keep the model that is
  playing. Level and Calibrate describe your interface, so presets leave them
  alone.
- **Levels.** Many models say at what level they were captured. With
  **Calibrate** on, set **Level** to your interface's full scale in dBu (the
  level a 0 dBFS input stands for, in its manual; 12 dBu when unsure), and the
  model is driven as the real amp was. Models that do not give their capture
  level ("no capture level" in the panel; many older ones) ignore Level, which
  is then greyed out. **Normalize** brings every model to the
  same loudness (-18 dB), so switching models does not jump in level.
- **Sample rate.** Models are trained at 48 kHz and always run at that rate:
  at any other session rate the plugin resamples around the model, which adds
  a short latency it reports to the host (139 samples at 44.1 kHz, 275 at
  96 kHz; none at 48 kHz). A model change crossfades, without a click.
- **FxmeNet.** A model loaded in the DAW's editor travels to the server with
  the plugin's state and plays there; the DAW side never runs it. The panel
  shows the server's status (loading, playing, or failed).
- **CPU.** The heaviest effect of the collection: a standard WaveNet takes
  about 6 % of one core per model (a laptop i7), Mono runs one model, Dual mono
  two; Nano, Feather and LSTM models are 3 to 10 times lighter. The plugin
  shows the model's class (light, medium, heavy).
- **Processor.** On Intel and AMD the networks need AVX2 (any CPU from 2013 on,
  Haswell or Excavator and later). On an older one the plugin loads no model
  and says so. Apple silicon is not concerned. On macOS the plugin needs
  10.15 or later.

## Sending MIDI to FxmeStereoDelay

Only one plugin here reacts to MIDI: FxmeStereoDelay's "MIDI note" delay mode
tunes each delay line to the last note received, so the line becomes a
resonator. Every other plugin ignores MIDI entirely and needs none of this.

Hosts do not route MIDI to an audio effect by default:

- **Reaper**: the track's MIDI already reaches the FX chain, so nothing to do.
- **Ableton Live**: Live will not send MIDI to an audio effect on an audio
  track. Put the plugin on a MIDI track after an instrument, or use a second
  track routed into the first.
- **Bitwig**: add a Note Receiver, or drop the plugin on an instrument track.
- **Logic**: the AU build is `kAudioUnitType_Effect`, which by the AU spec has
  no MIDI input at all, so the MIDI-note mode is unavailable there. The
  seconds and DAW-sync modes work normally. Use the VST3 if you need it.

## Presets

Each effect has its own presets, in the bar at the right of its title bar:
`<` and `>` step through them, `...` opens the browser (save, rename,
delete). They are the effect's presets rather than the plugin's: the same
files serve the effect wherever it runs, in its own plugin here and inside
FX-Mechanics plugins that embed it (FxmeSampler, MechanOdd). User presets
are stored in

| OS | Folder |
|---|---|
| Linux | `~/.config/FX-Mechanics/Modules/<Effect>/Presets/` |
| macOS | `~/Library/Application Support/FX-Mechanics/Modules/<Effect>/Presets/` |
| Windows | `%APPDATA%\FX-Mechanics\Modules\<Effect>\Presets\` |

where `<Effect>` is the effect's name without the `Fxme` prefix
(`Compressor`, `StereoDelay`, ...). A preset holds every parameter of the
effect; ConvolReverb's also remembers an external IR by its file path (the
IR itself is embedded in the session, not in the preset).

For developers embedding an effect: every effect component takes, after the
effect, the APVTS and the parameter prefix, `showTitle` (the plugins pass
false, their title bar shows the name) and `compact` (Tube: after
`knobsInSingleRow`). Compact is for a wide, short slot in a host: no title,
flat knobs (`FxmeLookAndFeel::KnobStyle::flat`), the switches and menus on one
line over one row of knobs (the Equalizer: its response graph beside one
band's controls at a time). Camshaft uses it.

For developers: factory presets go in `Source/<Effect>/Presets/`, one
`FxmeModulePreset` XML file each, named `<Effect>_<Preset_Name>.xml` (the
file name becomes a binary-data symbol, so it must be unique across
effects). A parameter a file leaves out loads its default. They are
embedded by `fxmefx_add_module_presets()` (`cmake/FxmeModulePresets.cmake`),
which a host embedding several effects calls once with all of them. The
runtime side is `Source/Common/EffectPresets.h` (FxmeTools module presets;
see FxmeTools' `doc/local-presets-plan.md`). The Pure Data externals have no
presets.

## Pure Data externals

Each plugin also ships as a Pd signal external that reuses the exact same DSP
path as the VST/AU build — only the GUI is stripped and parameters are exposed
as Pd float inlets instead of host-automation parameters. The Pd build excludes
any "load IR from file" feature; both `fxmecab~` and `fxmeconvolreverb~` use
only their embedded built-in impulse responses.

Binaries are named `fxme<plugin>~.pd_linux` / `.pd_darwin` / `.dll`.

### Common conventions

- **Inlets 0 and 1** are always **audio L** and **audio R** (signal inlets).
- **Inlets 2..N+1** are **float** inlets, one per parameter, in the order
  listed below. Send a float, the value is forwarded to the underlying
  JUCE parameter on the next audio block.
- **Outlets 0 and 1** are **audio L** and **audio R**.
- Boolean parameters use **0 = off, 1 = on**. Choice parameters use the
  **zero-based index** of the option name.
- Each plugin has a top-level `On` switch that bypasses processing when 0;
  most default to off so you have to enable them explicitly.

### `fxmecompressor~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On                | 0 / 1                                     | 0    |
| 3 | Pre Gain (dB)     | -24 … 24                                  | 0    |
| 4 | Attack (ms)       | 0.1 … 100                                 | 10   |
| 5 | Release (ms)      | 10 … 1000                                 | 100  |
| 6 | Threshold (dB)    | -60 … 0                                   | 0    |
| 7 | Ratio             | 1 … 20                                    | 1    |
| 8 | Knee (dB)         | 0 … 24                                    | 0    |
| 9 | Release Mode      | 0 = Linear, 1 = Opto, 2 = Vintage         | 0    |
| 10 | Peak / RMS mix   | 0 (pure peak) … 1 (pure RMS)              | 0    |
| 11 | Make-up Gain (dB)| -24 … 24                                  | 0    |
| 12 | SC high-pass (Hz)| 20 (off) … 2000  (skewed)                 | 20   |
| 13 | SC low-pass (Hz) | 500 … 20000 (off)  (skewed)               | 20000 |

### `fxmeequalizer~`

Two global parameters, then five bands. Each band has Type / Freq / Q / Gain
in that order. Band 1 defaults to Low Shelf, bands 2–4 to Peak, band 5 to
High Shelf, but every band can be reassigned to any of the five filter types.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On                  | 0 / 1                                            | 0    |
| 3  | Post Gain (dB)      | -24 … 24                                         | 0    |
| 4  | Band 1 (LS) Type    | 0 = LP, 1 = HP, 2 = Peak, 3 = LowShelf, 4 = HighShelf | 3 |
| 5  | Band 1 (LS) Freq    | 20 … 20000                                       | 100  |
| 6  | Band 1 (LS) Q       | 0.1 … 10                                         | 1    |
| 7  | Band 1 (LS) Gain    | -24 … 24                                         | 0    |
| 8  | Band 2 (B1) Type    | 0 … 4                                            | 2    |
| 9  | Band 2 (B1) Freq    | 20 … 20000                                       | 500  |
| 10 | Band 2 (B1) Q       | 0.1 … 10                                         | 1    |
| 11 | Band 2 (B1) Gain    | -24 … 24                                         | 0    |
| 12 | Band 3 (B2) Type    | 0 … 4                                            | 2    |
| 13 | Band 3 (B2) Freq    | 20 … 20000                                       | 2000 |
| 14 | Band 3 (B2) Q       | 0.1 … 10                                         | 1    |
| 15 | Band 3 (B2) Gain    | -24 … 24                                         | 0    |
| 16 | Band 4 (B3) Type    | 0 … 4                                            | 2    |
| 17 | Band 4 (B3) Freq    | 20 … 20000                                       | 3500 |
| 18 | Band 4 (B3) Q       | 0.1 … 10                                         | 1    |
| 19 | Band 4 (B3) Gain    | -24 … 24                                         | 0    |
| 20 | Band 5 (HS) Type    | 0 … 4                                            | 4    |
| 21 | Band 5 (HS) Freq    | 20 … 20000                                       | 5000 |
| 22 | Band 5 (HS) Q       | 0.1 … 10                                         | 1    |
| 23 | Band 5 (HS) Gain    | -24 … 24                                         | 0    |

### `fxmetube~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On         | 0 / 1                                                       | 0   |
| 3 | Drive (dB) | 0 … 40                                                      | 0   |
| 4 | Bias       | 0 … 0.5                                                     | 0   |
| 5 | Tone       | -1 … 1                                                      | 0   |
| 6 | Sag        | 0 … 1                                                       | 0.5 |
| 7 | Output (dB)| -20 … 20                                                    | 0   |
| 8 | Model      | 0 = Standard, 1 = Dynamic, 2 = Triode, 3 = Class AB         | 0   |

### `fxmetransient~`

Attack/Sustain are signed amounts in percent (negative = attenuate, positive
= boost).

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On             | 0 / 1                                       | 0   |
| 3 | Pre Gain (dB)  | -24 … 24                                    | 0   |
| 4 | Attack (%)     | -100 … 100                                  | 0   |
| 5 | Sustain (%)    | -100 … 100                                  | 0   |
| 6 | Output Gain (dB)| -24 … 24                                   | 0   |
| 7 | Character      | 0 = Soft, 1 = Standard, 2 = Hard            | 1   |

### `fxmestereodelay~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On                 | 0 / 1                              | 1      |
| 3  | Delay L            | 0 … 2                              | 0.5    |
| 4  | Delay R            | 0 … 2                              | 0.75   |
| 5  | Feedback L (dB)    | -60 … 6                            | -6     |
| 6  | Feedback R (dB)    | -60 … 6                            | -6     |
| 7  | Cross Feedback (dB)| -60 … 6                            | -60    |
| 8  | Filter Cutoff (Hz) | 20 … 20000                         | 20000  |
| 9  | Filter Q           | 0.1 … 10                           | 0.707  |
| 10 | Dry Gain (dB)      | -60 … 6                            | 0      |
| 11 | Wet Gain (dB)      | -60 … 6                            | -6     |
| 12 | Mode L             | 0 = seconds, 1 = sync, 2 = note    | 0      |
| 13 | Mode R             | 0 = seconds, 1 = sync, 2 = note    | 0      |
| 14 | Ping-pong          | 0 / 1                              | 0      |

The two Delay inlets carry no unit of their own — the matching Mode inlet says
how the number is read: seconds, a proportion of a whole note (0.25 being a
quarter note), or a multiple of the period of the last MIDI note. The external
receives no MIDI and no transport, so mode 1 assumes 120 BPM and mode 2 falls
back to reading the value as seconds.

### `fxmeconvolreverb~`

Six built-in impulse responses: 1 = Council Chamber, 2 = Forest short,
3 = Forest long, 4 = Rectangular room small, 5 = Rectangular room medium,
6 = Rectangular room large. The "External IR file" slot present in the VST
is **not** exposed in the Pd build.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On                   | 0 / 1                                       | 1    |
| 3 | IR (built-in index)  | 1 … 6                                       | 1    |
| 4 | Length               | 0 … 1                                       | 1    |
| 5 | Shape                | 0 = Fast Exp, 1 = Linear, 2 = Slow Log      | 0    |
| 6 | Start Offset (ms)    | -100 … 100                                  | 0    |
| 7 | Dry Gain (dB)        | -60 … 6                                     | -60  |
| 8 | Wet Gain (dB)        | -60 … 6                                     | 0    |

### `fxmecab~`

Each output channel is convolved with an independently selectable mono
impulse response. The 19 built-in cabinet IRs are indexed 1 … 19 in the
order they appear in `Source/Cab/CMakeLists.txt`.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On             | 0 / 1                                          | 1   |
| 3 | IR L (index)   | 1 … 19                                         | 1   |
| 4 | IR R (index)   | 1 … 19                                         | 2   |
| 5 | Output Gain (dB)| -24 … 24                                      | 0   |

### `fxmeoct~`

Bass-friendly OC-2-style octaver. Tune **Detect** just above the lowest
fundamental you expect to track (≈80–120 Hz on a 5-string low B,
≈200–300 Hz on guitar low E).

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On                  | 0 / 1                              | 1     |
| 3 | Dry (dB)            | -60 … 12                           | 0     |
| 4 | -1 Octave (dB)      | -60 … 12                           | -6    |
| 5 | -2 Octaves (dB)     | -60 … 12                           | -60   |
| 6 | Detect cutoff (Hz)  | 60 … 1500   (skewed, ~log scale)   | 400   |
| 7 | Tone cutoff (Hz)    | 300 … 10000 (skewed, ~log scale)   | 2000  |

### `fxmelimiter~`

Look-ahead brickwall limiter / maximizer. **Drive** pushes the signal into the
ceiling (the maximizer behaviour); **Ceiling** is the absolute output limit; a
fixed ~2 ms look-ahead anticipates peaks and a final hard clamp guarantees the
ceiling is never exceeded.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On            | 0 / 1                       | 0    |
| 3 | Drive (dB)    | 0 … 24                      | 0    |
| 4 | Ceiling (dB)  | -24 … 0                     | -0.3 |
| 5 | Release (ms)  | 1 … 500   (skewed)          | 50   |

### `fxmegate~`

Noise gate / downward expander. The detector is the input through the
sidechain high-pass and low-pass, linked across the channels. Listen outputs
that detector signal instead of the gated one. In Gate mode Ratio is ignored.
Look-ahead delays the output by up to 5 ms (in Pd there is no host to report
it to, so compensate yourself if needed).

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On                  | 0 / 1                       | 1     |
| 3  | Mode                | 0 = Gate, 1 = Expander      | 0     |
| 4  | Threshold (dB)      | -80 … 0                     | -40   |
| 5  | Hysteresis (dB)     | 0 … 20                      | 4     |
| 6  | Range (dB)          | -80 … 0                     | -80   |
| 7  | Ratio               | 1.1 … 10  (skewed)          | 2     |
| 8  | Attack (ms)         | 0.01 … 50  (skewed)         | 0.5   |
| 9  | Hold (ms)           | 0 … 500  (skewed)           | 20    |
| 10 | Release (ms)        | 5 … 2000  (skewed)          | 150   |
| 11 | SC high-pass (Hz)   | 20 … 2000  (skewed)         | 20    |
| 12 | SC low-pass (Hz)    | 500 … 20000  (skewed)       | 20000 |
| 13 | Listen              | 0 / 1                       | 0     |
| 14 | Look-ahead (ms)     | 0 … 5                       | 0     |
| 15 | Output (dB)         | -24 … 24                    | 0     |

### `fxmecrusher~`

Bit and sample-rate crusher. Rate at its maximum (48000) means no
sample-rate reduction. Jitter and the dither Noise use fixed seeds, so a
patch renders the same every time.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                                  | 1     |
| 3  | Drive (dB)      | 0 … 24                                 | 0     |
| 4  | Bits            | 1 … 24  (skewed)                       | 8     |
| 5  | Rate (Hz)       | 200 … 48000  (skewed, 48000 = off)     | 11025 |
| 6  | Mode            | 0 = Mid-tread, 1 = Mid-rise, 2 = Mu-law | 0    |
| 7  | Jitter (%)      | 0 … 100                                | 0     |
| 8  | Noise (%)       | 0 … 100                                | 0     |
| 9  | Clean           | 0 / 1                                  | 0     |
| 10 | Smooth          | 0 / 1                                  | 0     |
| 11 | Mix (%)         | 0 … 100                                | 100   |
| 12 | Output (dB)     | -24 … 24                               | 0     |

### `fxmedeesser~`

De-esser. Threshold is against full scale, or against the whole signal's
level when Relative is 1. Q only matters with the band-pass detector.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                              | 1    |
| 3  | Mode            | 0 = Wideband, 1 = Split band       | 0    |
| 4  | Filter          | 0 = Band-pass, 1 = High-pass       | 0    |
| 5  | Frequency (Hz)  | 2000 … 12000  (skewed)             | 6000 |
| 6  | Q               | 0.5 … 8  (skewed)                  | 1.5  |
| 7  | Threshold (dB)  | -60 … 0                            | -30  |
| 8  | Range (dB)      | -24 … 0                            | -12  |
| 9  | Speed (%)       | 0 … 100                            | 50   |
| 10 | Relative        | 0 / 1                              | 0    |
| 11 | Stereo          | 0 = Linked, 1 = Mid                | 0    |
| 12 | Listen          | 0 / 1                              | 0    |

### `fxmetape~`

Tape saturation. The oversampling delays the output by a few samples (in
Pd there is no host to report it to). Hiss at its minimum (-90) is off.

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                                    | 1   |
| 3  | Drive (dB)      | -12 … 24                                 | 0   |
| 4  | Saturation (%)  | 0 … 100                                  | 50  |
| 5  | Bias (%)        | 0 … 100  (50 = calibrated)               | 50  |
| 6  | Type            | 0 = Modern, 1 = Vintage, 2 = High output | 0   |
| 7  | Speed           | 0 = 7.5 ips, 1 = 15 ips, 2 = 30 ips      | 1   |
| 8  | EQ              | 0 = NAB, 1 = IEC                         | 0   |
| 9  | Hiss (dB)       | -90 (off) … -40                          | -90 |
| 10 | Oversampling    | 0 = 2x, 1 = 4x                           | 0   |
| 11 | Auto gain       | 0 / 1                                    | 1   |
| 12 | Mix (%)         | 0 … 100                                  | 100 |
| 13 | Output (dB)     | -24 … 24                                 | 0   |

### `fxmefreeze~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2 | On        | 0 / 1     | 0   |
| 3 | Mix (%)   | 0 … 100   | 50  |
| 4 | Width (%) | 0 … 100   | 100 |

### The modulation trio: `fxmechorus~`, `fxmeflanger~`, `fxmephaser~`

All three share the same LFO controls. **Shape** is
`0 = Sine, 1 = Tri, 2 = Square, 3 = Saw Up, 4 = Saw Dn`, and **Div** is the
zero-based index into

```
0..8   8/1  4/1  2/1  1/1  1/2  1/4  1/8  1/16  1/32
9..12  1/2T 1/4T 1/8T 1/16T
13..16 1/2. 1/4. 1/8. 1/16.
```

**Width** is the phase offset between the two channels' modulation (0 % =
both sides sweep together, i.e. mono). Feedback is signed: negative values
invert the comb.

Note that a Pd external has no host transport, so **Sync resolves against a
fixed 120 BPM** — in Pd, drive the rate in Hz and leave Sync at 0.

#### `fxmechorus~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                    | 1    |
| 3  | Rate (Hz)       | 0.01 … 10  (skewed)      | 0.6  |
| 4  | Sync            | 0 / 1                    | 0    |
| 5  | Div             | 0 … 16 (see above)       | 3    |
| 6  | Shape           | 0 … 4  (see above)       | 0    |
| 7  | Depth (%)       | 0 … 100                  | 40   |
| 8  | Delay (ms)      | 1 … 40     (skewed)      | 12   |
| 9  | Voices          | 2 … 4                    | 2    |
| 10 | Width (%)       | 0 … 100                  | 100  |
| 11 | Mix (%)         | 0 … 100                  | 50   |
| 12 | Output (dB)     | -24 … 24                 | 0    |

#### `fxmeflanger~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                    | 1    |
| 3  | Rate (Hz)       | 0.01 … 10  (skewed)      | 0.25 |
| 4  | Sync            | 0 / 1                    | 0    |
| 5  | Div             | 0 … 16 (see above)       | 3    |
| 6  | Shape           | 0 … 4  (see above)       | 0    |
| 7  | Depth (%)       | 0 … 100                  | 70   |
| 8  | Delay (ms)      | 0.1 … 10   (skewed)      | 1    |
| 9  | Feedback (%)    | -95 … 95                 | 50   |
| 10 | Width (%)       | 0 … 100                  | 100  |
| 11 | Mix (%)         | 0 … 100                  | 50   |
| 12 | Output (dB)     | -24 … 24                 | 0    |

#### `fxmephaser~`

| Inlet | Parameter | Range | Default |
|------:|-----------|-------|--------:|
| 2  | On              | 0 / 1                              | 1    |
| 3  | Rate (Hz)       | 0.01 … 10  (skewed)                | 0.3  |
| 4  | Sync            | 0 / 1                              | 0    |
| 5  | Div             | 0 … 16 (see above)                 | 3    |
| 6  | Shape           | 0 … 4  (see above)                 | 0    |
| 7  | Stages          | 0 = 2, 1 = 4, 2 = 6, … 5 = 12      | 1    |
| 8  | Depth (%)       | 0 … 100  (100 % = ±2.5 octaves)    | 70   |
| 9  | Freq (Hz)       | 60 … 4000  (skewed)                | 500  |
| 10 | Feedback (%)    | -95 … 95                           | 50   |
| 11 | Width (%)       | 0 … 100                            | 100  |
| 12 | Mix (%)         | 0 … 100                            | 50   |
| 13 | Output (dB)     | -24 … 24                           | 0    |

## Repository layout

```
FxmeFX/
├── CMakeLists.txt              # root: builds every plugin
├── cmake/
│   ├── FxmeModulePresets.cmake # fxmefx_add_module_presets(): embeds Source/<Effect>/Presets
│   └── FxmeNeural.cmake        # fxmefx_attach_neural(): the neural engine, for NeuralAmp
├── Source/
│   ├── Common/                 # TopBar (title + preset bar), EffectPresets.h, shared assets
│   ├── Compressor/             # Compressor.{h,cpp} + CompressorComponent.{h,cpp}
│   │                           # + PluginProcessor / PluginEditor / CMakeLists.txt
│   │   └── Presets/            # factory presets (FxmeModulePreset XML), embedded
│   ├── Equalizer/
│   ├── Tube/
│   │   └── img/                # tube.png / tube_bw.png (embedded as binary data)
│   ├── Transient/
│   ├── StereoDelay/
│   ├── ConvolReverb/
│   │   └── ir/                 # built-in impulse responses (embedded as binary data)
│   ├── Cab/
│   │   └── IR/                 # built-in cabinet impulse responses (embedded as binary data)
│   ├── Oct/                    # Boss-style frequency-division octaver
│   ├── Limiter/                # look-ahead brickwall limiter / maximizer
│   ├── Freeze/                 # spectral freeze
│   ├── NeuralAmp/              # neural amp models (NAM), on FxmeTools' FxmeNeural
│   ├── Chorus/                 # stereo chorus (tempo-syncable LFO)
│   ├── Flanger/                # stereo flanger (tempo-syncable LFO)
│   ├── Phaser/                 # stereo phaser  (tempo-syncable LFO)
│   ├── Reverb/                 # algorithmic reverb (WDL Freeverb engine)
│   ├── Gate/                   # noise gate / expander (hysteresis, hold, look-ahead)
│   ├── Crusher/                # bit and sample-rate crusher
│   ├── DeEsser/                # de-esser (wideband or split band)
│   ├── Tape/                   # tape saturation (Jiles-Atherton hysteresis)
│   └── VuMeter/                # re-export shims for fxme::VuMeter / fxme::VuMeterComponent
├── cmake/                      # version from the git tag (FxmeVersion.cmake), dependency pins (Dependencies.cmake), helpers
├── CHANGELOG.md                # what changed; the tag's section is the text of its GitHub release
└── .github/workflows/          # CI: per-OS builds + tag-driven release
```

## Prerequisites

FxmeFX depends on [JUCE](https://github.com/juce-framework/JUCE) 9, on
[FxmeTools](https://github.com/odoare/FxmeTools) (shared GUI controls,
look-and-feel, DSP, and the WDL convolution engine) and, for the CLAP format,
on [clap-juce-extensions](https://github.com/free-audio/clap-juce-extensions).
Each is pinned to a commit in [cmake/Dependencies.cmake](cmake/Dependencies.cmake), and CMake
resolves each one in this order:

1. a **sibling clone** next to this repository, when it exists — the usual
   setup when working on FxmeTools and the plugins together:

   ```
   <workspace>/
   ├── FxmeFX/        # this repo
   ├── FxmeTools/     # git clone --recursive https://github.com/odoare/FxmeTools
   └── JUCE/          # git clone https://github.com/juce-framework/JUCE
   ```

2. otherwise the **pinned commit**, downloaded by CMake's FetchContent into
   `build/_deps/` (FxmeTools comes with its WDL submodule).

The configure output says which one was used, and for a sibling clone its
commit, whether it is dirty and whether it matches the pin:

```
-- JUCE: local clone /home/me/src/JUCE (3fb5cbc03, = pin)
-- FxmeTools: pinned 0b46947472d10bb044c058d9ddb8b6d38f66050a
```

Release builds ignore sibling clones: configure them with
`-DFXME_USE_SIBLINGS=OFF` (CI always does). A single dependency can also be
pointed anywhere with `-DFETCHCONTENT_SOURCE_DIR_FXMETOOLS=<path>` (or
`_JUCE`).

To move FxmeFX to a newer FxmeTools, push the FxmeTools commit and update its
SHA in `cmake/Dependencies.cmake`.

## Versions and releases

The version is the latest `vX.Y.Z` git tag, nowhere else
(`cmake/FxmeVersion.cmake`). The hosts see `X.Y.Z`; the top bars show the exact
build, `0.6.1` on a release and `0.6.1-3-gabc1234` three commits after it
(`0.0.0-dev` without git or tags; `-DFXMEFX_VERSION=X.Y.Z` forces one).

To release: in `CHANGELOG.md`, rename `[Unreleased]` to `[X.Y.Z] - YYYY-MM-DD`,
open a new empty `[Unreleased]` above it, update the links at the bottom and
commit; then tag that commit `vX.Y.Z` and push the tag. The release workflow
stops at once if the tag has no section in `CHANGELOG.md`, checks that each
build's version is the tag's, and publishes the section as the release text.

### Linux system dependencies

```bash
sudo apt install -y \
    libasound2-dev libx11-dev libxrandr-dev libxinerama-dev \
    libxcursor-dev libfreetype-dev libfontconfig1-dev libgl1-mesa-dev \
    libxi-dev libegl-dev
```

## Building

On Linux, `make` builds every plugin (Release, in `build/`) and `make install`
copies them in: VST3 to `~/.vst3`, CLAP to `~/.clap`. `make uninstall`
removes them. The rest of this section is the plain CMake build that the
Makefile wraps.

### All plugins from the repository root

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Built artefacts land in `build/Source/<Plugin>/Fxme<Plugin>_artefacts/Release/`.

### A single plugin from the root

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DPLUGIN=Compressor
cmake --build build --parallel
```

`PLUGIN` accepts: `Compressor`, `Equalizer`, `Tube`, `Transient`,
`StereoDelay`, `ConvolReverb`, `Cab`, `Oct`, `Limiter`, `Freeze`, `Chorus`,
`Flanger`, `Phaser`, `Reverb`, `Gate`, `Crusher`, `DeEsser`, `Tape`, `NeuralAmp`.

### A single plugin standalone

Each plugin's `CMakeLists.txt` also works on its own — useful when iterating
on one effect:

```bash
cmake -S Source/Compressor -B Source/Compressor/build -DCMAKE_BUILD_TYPE=Release
cmake --build Source/Compressor/build --parallel
```

### Plugins only, without the Pure Data externals

The externals are built alongside the plugins by default. To build only the
plugins (VST3 / CLAP / AU), switch them off at configure time; this works with
`PLUGIN` and with a single plugin's own `CMakeLists.txt` too:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DFXMEFX_BUILD_PD=OFF
cmake --build build --parallel
```

On Windows this also removes the need for `FXME_PD_LIB` (below). The option
is cached: pass `-DFXMEFX_BUILD_PD=ON` to bring the externals back.

### Pure Data externals on Windows

On Linux and macOS the Pd externals link with undefined symbols and Pd
resolves the `m_pd.h` ABI at load time. MSVC won't do that — its linker
needs an import library. Point CMake at `bin/pd.lib` from a Pd-vanilla
Windows install:

```pwsh
cmake -B build -S . -G "Visual Studio 17 2022" `
    "-DFXME_PD_LIB=C:/Program Files/Pd/bin/pd.lib"
cmake --build build --config Release --target FxmeCompressor_pd
```

CI fetches Pd-vanilla automatically; only local Windows builds need this.

## License

FxmeFX is dual-licensed, like the JUCE framework and the FxmeTools module it is
built on: under the **GNU Affero General Public License, version 3 or later**
(AGPL-3.0-or-later, see [LICENSE](LICENSE)), or under commercial terms
available from the author for anyone holding a commercial JUCE licence.
[LICENSE.md](LICENSE.md) explains what applies where and why, including the
Pure Data externals and the third-party material.

Releases up to and including 0.3.0 were published under the GNU LGPL 3.0 and
keep those terms; the terms above apply from 0.4.0 on.

Vendored / external code keeps its own terms:

- [FxmeTools](https://github.com/odoare/FxmeTools): its framework-free `core/`
  is LGPL-3.0-or-later, its JUCE module AGPL-3.0-or-later or commercial; it
  bundles [WDL](https://github.com/odoare/WDL) (zlib licence) as a submodule.
- [JUCE](https://juce.com/): AGPLv3 or a commercial JUCE licence; the AGPLv3
  option is the one these builds use.
- [clap-juce-extensions](https://github.com/free-audio/clap-juce-extensions)
  with [clap](https://github.com/free-audio/clap) and
  [clap-helpers](https://github.com/free-audio/clap-helpers), linked into the
  CLAP builds: MIT licence.
- FxmeNeuralAmp's engine: [NeuralAudio](https://github.com/mikeoliphant/NeuralAudio)
  (MIT, through FX-Mechanics' [fork](https://github.com/odoare/NeuralAudio) for now),
  [NeuralAmpModelerCore](https://github.com/sdatkinson/NeuralAmpModelerCore) (MIT),
  RTNeural and math_approx (BSD 3-Clause), Eigen (MPL 2.0), JSON for Modern C++ (MIT).
- The built-in impulse responses and Pure Data's `m_pd.h`: their authors'
  terms (see [LICENSE.md](LICENSE.md)).
