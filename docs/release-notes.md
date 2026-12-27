# openSausage 1.11.11

- Moved the version readout to a dedicated bottom-right footer strip clear of the preset bar and resize grip, hardened Windows CI VST3 validation and packaging checks, and refreshed editor screenshots.

# openSausage 1.11.10

- Added right-click parameter reset and formatted direct value entry (`0` on dB controls sets `0.0 dB`), guarded keyboard shortcuts while editing preset search/name text fields, and refreshed all 10 `docs/screenshots/*.png` captures.

# openSausage 1.11.9

- Soft Clip runs through a 4x linear-phase halfband FIR stage with a linear knee up to 70% of the ceiling and a stereo-linked peak guard, keeping highs flat within 0.05 dB at 16 kHz and holding peaks below 0 dBFS. It ran first-order ADAA at 1x without a knee, which rolled off 16 kHz by 6 dB at 48 kHz and added a half-sample comb against Rack Mix. Reported host latency moves from 87 to 174 samples.

# openSausage 1.11.8

- The Space modulation lengthens the reverb delays as well as shortening them (it only shortened them). Programs that use Space sound slightly different from 1.11.7: on the factory programs, the level moves by up to 1.2 dB and the tail 0.5 s after the input stops by up to 4.1 dB, up or down.
- The README and ALGORITHMS.md describe the v1.11 Space, Rise and saturation designs. They described the v1.2 designs.
- Switch parameters restore as fully on or off when a session loads.

# openSausage 1.11.7

- Gives the Standalone app its own icon on Windows and macOS.

# openSausage 1.11.6

- **Unified parameter locking:** Makes every parameter lockable via a single Right/Alt-click `Lock Param` menu item and removes separate lock badges.
- **Right-click Value menu:** Adds a Value submenu alongside MIDI CC in knob right-click menus.

# openSausage 1.11.5

- **MIDI CC mapping:** Adds right-click MIDI CC parameter assignments saved with the session.

# openSausage 1.11.4

- **Lifecycle safety:** Cancels pending `AsyncUpdater` notifications in `~SausageProcessor()`.

# openSausage 1.11.3

- **Editor polish:** Refines lock badges, focus rings, suite controls, and the preset browser, with refreshed screenshots.
- **Build and licensing:** Aligns JUCE 8 licensing and hardens the CI workflow.
