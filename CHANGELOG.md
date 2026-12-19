# Changelog

All notable changes to FxmeFX. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
[Semantic Versioning](https://semver.org/). The version is one for the whole
series.

To release: rename `[Unreleased]` to `[X.Y.Z] - YYYY-MM-DD`, start a new empty
`[Unreleased]` above it, update the links at the bottom, commit, then tag
`vX.Y.Z`. The version comes from the tag alone (`cmake/FxmeVersion.cmake`).
The release workflow publishes that section as the release notes, and stops
before building if the tag has no section here (`.github/changelog-notes.sh`).

## [Unreleased]

## [0.6.2] - 2026-12-19

### Added

- **GUI size.** A gear in the top bar opens the settings: the size of the
  window and everything in it, 50 to 200 % in steps of 10. Saved per plugin,
  for every instance; open windows follow at once.

### Changed

- The Makefile installs in `~/.vst3` (was `~/.vst3/Fx-Mechanics`) and the
  CLAP plugins in `~/.clap`, builds with two jobs (was four), configures again
  a build folder set up for another build type (`make CONFIG=Debug`; was
  `CMAKE_BUILD_TYPE=`), and has a `make uninstall`.
- The version comes from the git tag only (`cmake/FxmeVersion.cmake`):
  `Source/Common/Version.h` holds no number any more, and the top bars show
  the exact build: `0.6.1` on a release, `0.6.1-3-gabc1234` three commits
  after it. The release workflow checks that what it built matches the tag.
- The release notes are this file (they were `release-notes/v<x.y.z>.md`).

## [0.6.1] - 2026-11-17

### Added

- FxmeCab: an IR of your own on each side. A Load... button beside each IR
chooser takes a WAV, AIFF or FLAC file, which then plays in that slot (the
chooser's last entry, "External file", shows its name; picking the entry with
nothing loaded opens the file chooser). The file's audio is stored in the
session and in presets, so no file is needed afterwards, and it is normalised
to the same loudness as the built-in cabinets. The left and right sides each
have their own. Sessions and presets made before are unchanged.

- FxmeStereoDelay: a Ping-pong switch. The repeats cross from one side to the
other (the left delay feeds the right, the right feeds the left), so the
echoes bounce. Each side's Fdbk sets what it sends across; Cross is then what
stays on the same side. Moving the switch crossfades in 30 ms, with no click.
Off by default, so existing sessions and presets sound as before.
`fxmestereodelay~` gains an inlet (14), after the existing ones.

### Changed

- FxmeTube: the window opens a little larger (500 x 350 instead of 400 x 300),
more in width than in height, so the knobs have a size closer to the other
effects' without a tall tube picture and Output fader. Resizing is unchanged.

- FxmeLimiter and FxmeTransient: a lower window (220 pixels under the top
bar instead of 300), with a shorter gain-reduction meter; the window can
also be made lower than before.

- README: the Mid / Side mode of FxmeEqualizer's bands is described (what St,
M and S do, how the button and the graph show them), and FxmeCab's own IRs.

### For developers

- `todo.md` moved to `doc/todo.md` and shortened to what is still open; what
was done is in these release notes.

## [0.6.0] - 2026-11-12

### Added

- FxmeGate: a noise gate and downward expander. Threshold with hysteresis, Range, Attack, Hold and Release, Gate or Expander mode (with a ratio), a high-pass and a low-pass on the detector with a Listen switch, optional look-ahead (0 to 5 ms, reported to the host as latency) and stereo-linked detection. The meter shows the detector's level against the threshold, which can be dragged, and the gain; a LED shows the state (open, hold, closed). Also as a Pd external, `fxmegate~`.

- FxmeDeEsser: a de-esser. A band-pass (frequency and Q) or high-pass
detector, Threshold, Range and a single Speed knob; Wideband mode turns the
whole signal down, Split band only the band (a dynamic bell or high shelf).
Relative detection compares the band with the whole signal, so the
threshold holds at any input level; Mid mode de-esses only the centre of a
stereo mix; Listen plays the band alone, to find the sibilance. A spectrum
shows the band (drag its handle to move it) and a meter the band's level
against the threshold, which can be dragged, and the reduction. Three
factory presets and a Pd external, `fxmedeesser~`.

- FxmeCrusher: a bit and sample-rate crusher, after an old sampler's signal
path. Drive into a converter that clips at full scale, Bits (1 to 24,
fractional) with a mid-tread, mid-rise or mu-law quantizer, Rate down to
200 Hz, Jitter on the length of each held sample to blur the aliasing
pattern, dither Noise that turns low bit depths into hiss, a Clean
anti-alias filter and a Smooth reconstruction filter, Mix and Output. A
waveform view shows the steps, input against output. Four factory presets
and a Pd external, `fxmecrusher~`.

- FxmeTape: tape saturation and colour. The magnetic hysteresis of tape (a
Jiles-Atherton model, oversampled 2x or 4x) sits between the record
pre-emphasis and the playback de-emphasis of the chosen speed (7.5, 15 or
30 ips) and EQ standard (NAB or IEC), so the highs saturate first as they do
on a machine; then the playback head's high-frequency loss and its bump.
Drive, Saturation, Bias (from under-biased grit to over-biased darkness),
three tape types (Modern, Vintage, High output), Hiss, Auto gain, Mix and
Output. The hysteresis loop is drawn live, next to input and output VU
meters. Four factory presets and a Pd external, `fxmetape~`.

- FxmeNeuralAmp: plays neural amp and pedal models, the `.nam` files of
Steven Atkinson's Neural Amp Modeler (WaveNet A1 and A2, LSTM) and Keras
models, on Mike Oliphant's NeuralAudio engine. Input, a noise Gate before
the model, Bass, Mid and Treble after it, Mix and Output; Mono (one model on
the sum of the two sides) or Dual mono; input calibration in dBu and loudness
normalisation. Load a model by dropping a file, with Load..., or from a
browser of the `FX-Mechanics/Models/NAM` folder; it is then kept in the
session and in the effect's presets, so no file is needed afterwards. The
model always runs at 48 kHz, resampled when the session is not (latency
reported); model changes crossfade. No cabinet: chain FxmeCab after it. Four
factory presets (settings only: no model ships with the plugin). VST3, CLAP
and AU; no Pd external. Needs AVX2 on Intel and AMD (2013 and later), and
macOS 10.15.

- FxmeLimiter: a True Peak mode. It also limits the peaks between samples
(those a DAC rebuilds), read on a 4x oversampled copy of the signal as
ITU-R BS.1770 measures them, so the ceiling holds in dBTP. It adds 6
samples of delay. The test method and results are in doc/Limiter/.

- FxmeEqualizer: each band has a mode, Stereo (as before), Mid or Side, so
a band can filter only the mid or only the side of a stereo signal.

- FxmeTube: oversampling (Off, 2x, 4x). The whole stage runs at the higher
rate, so a hard drive no longer folds inharmonic aliases back into the
audio band. Off by default; when on, the small delay it adds is reported to
the host.

- FxmeConvolReverb: Low Cut and High Cut on the reverb (gentle 12 dB/octave
filters, off at their defaults), applied to the impulse response at no
running cost, or live on the reverb's output while tuning. The IR plot
shows the filtered response.

- FxmeCompressor and FxmeGate: a side-chain input. With the new Ext SC switch
on, the dynamics react to the signal routed to the plugin's side-chain input
instead of the one they process: ducking a bass under a kick, opening a noise
with a snare. The switch is off by default and is left alone by presets, so
an idle side-chain input changes nothing, and without one the effect keeps
listening to its input. Not in the Pure Data externals.

- FxmeCompressor: a high-pass and a low-pass on the detector (SC HP, SC LP),
as in FxmeGate, to shape what triggers the compression, from the input or
from the side-chain. Off by default. Existing sessions and presets sound as
before; `fxmecompressor~` gains two inlets, after the existing ones.

### Changed

- A new look across the collection: each effect has its own accent colour,
following its family (dynamics, modulation, tone, equalisation, delay,
reverb, spectral), console-style faders for the input, output and mix
levels, and reworked layouts (Compressor, Transient, Reverb, ConvolReverb
and others). Flanger and Phaser show their LFO's shape and phase, as the
Chorus already did.

- Frequency knobs (Equalizer, Phaser, StereoDelay, Oct, Reverb,
ConvolReverb) turn on a logarithmic scale, so the low and mid range is no
longer squeezed into the first tenth of the travel. Sessions and automation
are unchanged.

- Every effect is now protected against bad input: NaN or infinite samples
are removed on entry, and the effects with feedback (StereoDelay, Flanger,
Phaser, Chorus) keep oversized samples out of their loops, so one bad
sample from upstream can no longer silence an effect or make it output
NaN for good.

### For developers

- FxmeNet: every effect can be driven remotely through the FxmeTools
network bridge, with its meters and displays (gain reduction, LFO phase)
sent as telemetry.

- Accent colours are centralised in Source/Common/Theme.h, and shared
control set-ups (faders, gain faders) in Source/Common/Controls.h.

## [0.5.1] - 2026-10-30

### Added

- CLAP format support

- Juce 9 migration

## [0.5.0] - 2026-10-14

### Added

- FxmeReverb: an algorithmic stereo reverb built on WDL's Freeverb engine.
It has pre-delay, size, damping and width controls for the tail, low and
high cut on the reverb only, mix and output. Switching it off fades the
tail out and clears it. It comes with three factory presets (Small Room,
Wide Hall, Dark Space) and a Pure Data external (fxmereverb~).

- Built to survive bad input, contrary to the WDL's implementation.
NaN or infinite samples and signals louder
than +24 dB are kept out of the tail, and a tail that still goes bad is
cleared instead of ringing on.

### Changed

- Knob value read-outs no longer end in "…" when the value is long.

### For developers

- Every effect's GUI component now has a compact mode for embedding in a
wide, short slot of a host plugin: no title, flat knobs, and all switches and
menus on one line above a single row of knobs. In compact mode the Equalizer
shows its response graph next to one band's controls at a time. Camshaft
uses this mode.

- FxmeTools is no longer a git submodule. JUCE (8.0.12) and FxmeTools are
pinned in cmake/Dependencies.cmake. CMake uses sibling clones
(../JUCE, ../FxmeTools) when they are present, and otherwise downloads
the pinned commits. Release builds configure with -DFXME_USE_SIBLINGS=OFF.
See the README's Prerequisites section.

Earlier releases: <https://github.com/odoare/FxmeFX/releases>.

[Unreleased]: https://github.com/odoare/FxmeFX/compare/v0.6.2...HEAD
[0.6.2]: https://github.com/odoare/FxmeFX/compare/v0.6.1...v0.6.2
[0.6.1]: https://github.com/odoare/FxmeFX/compare/v0.6.0...v0.6.1
[0.6.0]: https://github.com/odoare/FxmeFX/compare/v0.5.1...v0.6.0
[0.5.1]: https://github.com/odoare/FxmeFX/compare/v0.5.0...v0.5.1
[0.5.0]: https://github.com/odoare/FxmeFX/releases/tag/v0.5.0
