# openSausage

A four-stage audio effect plugin that chains saturation, stereo reverb, rising pitch shift, and stereo width behind four coordinated global algorithms.

[Download latest release](https://github.com/alanmarcero/openSausage/releases/latest) | [Install with OpenVST Manager](https://github.com/alanmarcero/alan-m-OpenVSTManager-releases/releases/latest) | [All plugins](https://alanmarcero.com/plugins)

![openSausage](docs/screenshots/preview.png)

## Features

openSausage processes audio through four series modules (`Sausage` -> `Space` -> `Rise` -> `Width`), each with an independent bypass switch, followed by `Wet Trim` (-24.0 to +12.0 dB), optional ADAA `Soft Clip`, `Rack Mix` (0 to 100%), and `Master Bypass`.

`Sausage` combines saturation (`Fatness`, `Color`), parallel `Saturation Mix`, stereo-linked `Dynamics` compression (with a live dB reduction readout), DC blocking, and `Saturation Focus` (`Neutral` full-band, `Keep Low` protecting bass, `Keep High` keeping treble cleaner).

`Space` adds stereo reverb with `Mix`, `Size`, and `Pre-Delay` (0.0 to 100 ms). `Rise` shifts pitch upward by up to +12.0 semitones with `Mix` and a tempo-synced `Rise Length` (`Free` holds the knob pitch; `1`, `2`, `4`, `8`, or `16 Bars` sweeps from unison to the knob value locked to host tempo, or 120 BPM in standalone). `Width` adjusts stereo `Width` and `Spread`.

The plugin ships with 48 factory recipes across 7 genres (12 Uplifting, plus 6 each in Rolling, Progressive, Psy, Tech, Bass & Breaks, and Classic), also exposed as the DAW program list. Workflow tools include input/output dBFS peak meters, Undo/Redo (`Cmd/Ctrl+Z`, `Shift+Cmd/Ctrl+Z`), A/B slots (`Copy A to B`, `Copy B to A`), searchable user presets with favorites under `Documents/Alan Marcero/openSausage/Presets`, right-click `Lock Param`, right-click MIDI CC (0-127) mapping saved per session, and a resizable window.

## Signal path

The plugin supports mono-in/mono-out and stereo-in/stereo-out bus layouts (`Width` requires stereo output and preserves the mid signal so added width cancels when summed to mono). Reported latency is fixed at 174 samples due to the 4x linear-phase halfband FIR oversampling in the `Sausage` stage (87 samples) and the post-rack `Soft Clip` stage (87 samples).

The `Algorithm` selector switches DSP across all four stages simultaneously while preserving knob positions, using a 20 ms dual-engine crossfade on mode changes.

| Algorithm | Sausage (4x oversampled) | Space | Rise | Width |
| --- | --- | --- | --- | --- |
| `Classic` | `tanh` saturation + stereo compressor | 8-line Hadamard FDN + 4 Schroeder allpasses per channel | WSOLA splice with up to 6 ms crossfades | Paired stereo delays |
| `Velvet` | First-order ADAA `atan` soft saturation | Same FDN with stronger HF damping | WSOLA splice with up to 12 ms crossfades | Dual 4-stage allpass decorrelators |
| `Punch` | Second-order ADAA hard clipping | Same FDN at 40% delay length with lower feedback | WSOLA splice with up to 3 ms crossfades | 250 Hz high-passed side widener |
| `Prism` | Second-order ADAA sine wavefolder | Same FDN with bright HF retention | WSOLA splice with up to 8 ms crossfades + filtered cross-channel feedback | 0.23 Hz LFO-modulated stereo delays |

## Screenshots

Classic algorithm with active saturation, space, rise, and width settings:

![openSausage Classic algorithm](docs/screenshots/openSausage-classic.png)

Velvet algorithm (Soft Saturation, Dark Hall, Smooth Rise, Diffuse Width):

![openSausage Velvet algorithm](docs/screenshots/openSausage-velvet.png)

Punch algorithm (Hard-Clip Saturation, Tight Room, Clean Rise, Bass-Safe Width):

![openSausage Punch algorithm](docs/screenshots/openSausage-punch.png)

Prism algorithm (Wavefold Saturation, Bright Hall, Feedback Rise, Moving Width):

![openSausage Prism algorithm](docs/screenshots/openSausage-prism.png)

Uplifting / Lift Off recipe in Prism mode with active metering and +10.2 st rise:

![openSausage Lift Off preset](docs/screenshots/openSausage-lift-off.png)

Bypassed section state showing per-module bypass indicators:

![openSausage bypassed modules](docs/screenshots/openSausage-bypassed.png)

## Installation

Install with [OpenVST Manager](https://github.com/alanmarcero/alan-m-OpenVSTManager-releases/releases/latest) (recommended) to download and place plugin binaries automatically.

For manual installation on Windows x64, download `openSausage-Windows-x64.zip` from the [latest GitHub Release](https://github.com/alanmarcero/openSausage/releases/latest), extract it, and copy the files you need:

- VST3 (`package/VST3/openSausage.vst3`): `C:\Program Files\Common Files\VST3`
- Standalone (`package/Standalone/openSausage.exe`): run from any folder

If macOS release archives are published later, standard plugin folders are `/Library/Audio/Plug-Ins/VST3` and `/Library/Audio/Plug-Ins/Components` (AU). Rescan plugins in your DAW after copying files.

## Formats and platforms

`CMakeLists.txt` builds `VST3` and `Standalone` on Windows, macOS, and Linux, plus `AU` on macOS (`OS_FORMATS`).

All plugins in this collection are in beta. Prebuilt GitHub releases currently ship Windows x64 binaries (`openSausage-Windows-x64.zip`), while macOS and Linux release builds are not yet kept up to date.

## Build from source

Requires CMake 3.22 or newer and a C++20 compiler. CMake fetches JUCE 8.0.9 and Catch2 v3.9.1 via `FetchContent`.

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build --output-on-failure
```

On multi-config generators such as Visual Studio or Xcode, pass `-C Release` to `ctest`.

## License

GNU Affero General Public License v3.0 (AGPL-3.0). See [LICENSE](LICENSE) and [THIRD_PARTY.md](THIRD_PARTY.md). JUCE remains under its own license.
