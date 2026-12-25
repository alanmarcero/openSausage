# Global algorithms

Reviewed 2026-10-27. Classic is the existing openSausage chain. Velvet, Punch, and Prism are coordinated alternatives selected by one host parameter, `algorithm`. They change the processing in all four sections at the same knob settings. They are not knob presets or emulations of named hardware.

## Saturation

All modes retain the stereo-linked compressor, Color emphasis, DC blocker, and 4× FIR oversampling. Classic and Velvet use the first-order antiderivative quotient `y = (F(u) - F(previous)) / (u - previous)` inside the oversampled section. Their input `u` adds a slow asymmetric bias and a small output-lag hysteresis term, which give dynamic even harmonics. Punch and Prism use the second-order (triangular-kernel) form around the previous input `c`: `y` is the sum, over the endpoints `e = x[n]` and `e = x[n-2]`, of `(F2(e) - F2(c) - (e - c) * F1(c)) / (e - c)^2`.

| Mode | ADAA order | Curve f(x) | Antiderivatives |
| --- | --- | --- | --- |
| Classic | 1 | `tanh(x)` | `F(x) = log(cosh(x))` |
| Velvet | 1 | `2/pi * atan(x)` | `F(x) = 2/pi * (x*atan(x) - log(1+x*x)/2)` |
| Punch | 2 | `clamp(x, -1, 1)` | `F1(x) = x*x/2` inside ±1, otherwise `abs(x)-1/2`; `F2(x) = x*x*x/6` inside ±1, otherwise `sign(x) * (x*x/2 - abs(x)/2 + 1/6)` |
| Prism | 2 | `sin(x)` | `F1(x) = -cos(x)`, `F2(x) = -sin(x)` |

Double-precision antiderivatives and a direct-evaluation fallback for nearly equal inputs avoid division instability. Prism folds the signal as drive increases; its loudness is deliberately non-monotonic. Antialiasing reduces artifacts rather than guaranteeing an alias-free result. At low levels, first-order ADAA averages two oversampled samples and adds about 0.125 base-rate samples of wet-path group delay. Second-order ADAA weights three samples 1:4:1 and adds about 0.25. Both add a small high-frequency rolloff. The `Sausage` stage delay is 87 samples, and the post-rack 4x linear-knee `Soft Clip` stage adds another 87 samples for a total rack and host delay of 174 samples.

Source: Parker, Zavalishin, and Le Bivic, [Reducing the aliasing of nonlinear waveshaping using continuous-time convolution](https://www.dafx.de/paper-archive/2016/dafxpapers/20-DAFx-16_paper_41-PN.pdf), DAFx 2016, especially the rectangular-kernel method and hard-clipper example. Atan and sine antiderivatives are derived here; no source code was copied.

## Reverb

Every mode runs one true-stereo network of eight delay lines (29.7 to 45.1 ms). The left input feeds lines 1 to 4 and the right input feeds lines 5 to 8. Lines 1 to 4 sum to the left output and lines 5 to 8 to the right. An eight-point Hadamard butterfly normalized by `1/sqrt(8)` mixes the lines on every sample, so the feedback matrix is orthogonal. Slow sine LFOs (0.4 to 1.17 Hz) move each read by up to 1.2 ms. Each loop has a one-pole lowpass and a 220 Hz low-shelf cut.

Loop gain remains below one: 0.45 to 0.94 with Size, or 0.25 to 0.75 in Punch, which also reads each line at 40% of its length. Velvet damps both ends of the spectrum most and Prism least, with Classic and Punch in between. Four series Schroeder allpasses per channel then diffuse the output. These are compact original FDN designs, not full implementations of a commercial hall or a published perceptual optimization.

Sources: Julius O. Smith, [FDN Reverberation](https://ccrma.stanford.edu/~jos/pasp/FDN_Reverberation.html), and Sebastian J. Schlecht, [FDNTB: The Feedback Delay Network Toolbox](https://www.dafx.de/paper-archive/2020/proceedings/papers/DAFx2020_paper_53.pdf), DAFx 2020, for feedback matrices and stability considerations.

## Pitch

Every mode uses one WSOLA-style read head per channel. The head reads the delay line at the requested pitch ratio, up to an octave. When it comes within 16 ms of the write position, it jumps back by one period of the input. Normalized cross-correlation over 48 samples finds that period, between about 0.8 and 25 ms. A raised-cosine crossfade covers each jump. The fade lasts half the period, capped at 6 ms in Classic, 12 ms in Velvet, 3 ms in Punch, and 8 ms in Prism.

The shifted signal feeds back into the delay line, scaled by the rise amount: 0.25 in Classic, 0.16 in Velvet, and 0.1 in Punch. Prism feeds each channel from the other channel at 0.25, through a 150 Hz high-pass, a 9 kHz low-pass, and a `tanh` clamp.

This is a time-domain shift. Splices can color sustained and polyphonic tones; these modes are intended for creative effects and buildups, not transparent polyphonic correction.

Source: Verhelst and Roelands, "An overlap-add technique based on waveform similarity (WSOLA) for high quality time-scale modification of speech", ICASSP 1993, for the waveform-similarity splice. The search range, fade lengths, and feedback routing are openSausage choices.

## Width

Every mode preserves the input mid signal and adds width only to the side signal, so the added width cancels on mono summing. A 180 Hz second-order high-pass on the decorrelated signal keeps the added width out of the sub-bass. Classic keeps the original paired delays. Velvet subtracts the outputs of two distinct four-stage Schroeder allpass cascades. Punch also highpasses the added side signal at 250 Hz, leaving low-frequency width closer to the input. Prism modulates the paired delays in opposite directions at 0.23 Hz with a 2 ms excursion. Spread sets the paired-delay lengths, or the allpass delay lengths in Velvet.

Source: [Decorrelation for Immersive Audio Applications and Sound Effects](https://www.dafx.de/paper-archive/2023/DAFx23_paper_3.pdf), DAFx 2023, for the allpass decorrelation principle. Velvet is a full-band cascade, not that paper's DFT-domain decorrelator or its transient reconstruction system.

## Switching and compatibility

The `algorithm` choice is appended to the existing host parameters with version hint 2; earlier parameter IDs and choice index 0 (Classic) remain stable. State without the choice restores Classic even when loaded into an instance previously using another mode. Recipes leave the global choice alone.

Two engines are allocated during preparation. Normally only one runs; a mode change resets the spare, runs it for 50 ms to fill its delays, and then crossfades for 20 ms. No allocations occur in the audio callback. Changes arriving during a fade are coalesced into the latest requested mode. Mode changes discard the old tail through the fade. CPU temporarily increases during switching; reverb and pitch effects still have their inherent wet delays.

## Verification

The DSP suite checks distinct processing in every section, independent and master bypass, mono-sum preservation, pitch shift, reverb density/tails, reset, finite output at 8–384 kHz, and block-independent switching. The native editor harness checks all four menu choices, automation, recipe behavior, state recall including old sessions, and resized layouts. See [verification notes](VERIFICATION.md) for executed build and host checks.
