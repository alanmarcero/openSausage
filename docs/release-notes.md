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
