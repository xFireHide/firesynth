# FireSynth

**A synthesizer app built for the AMW Mini 32p MIDI keyboard** — JUCE 8 / C++20,
running as **Standalone**, **VST3** and **AU**. Oscillators + filter + ADSR, master
effects (Drive, Reverb), **16 sample pads**, and full mapping of the AMW Mini 32p
controls including the 4 knobs.

![FireSynth](docs/screenshot.png)

## Features

- **Synth engine:** 16 voices, 4 waveforms (Sine/Saw/Square/Triangle, PolyBLEP
  anti-aliasing), 2 oscillators per voice with detune + mix, resonant low-pass
  filter, ADSR. Pitch bend and mod-wheel vibrato.
- **Master effects:** Drive (saturation) and Reverb, applied to synth and pads.
- **16 sample pads:** two banks of 8 (A/B). Drag an audio file (WAV/AIFF/FLAC/OGG)
  onto a pad and play it; thread-safe loading, lock-free playback.
- **Built-in library:** 74 meme/FX sounds embedded in the binary — drag from the
  LIBRARY panel onto a pad, or right-click a pad to pick from a menu.
- **Presets:** Organ, Synth Bass, Lead, Pad, Pluck. On-screen pitch/mod wheels.

## AMW Mini 32p mapping

| Control | MIDI | Function |
|---|---|---|
| Keys (32) | Note On/Off + Velocity | Play the synth |
| Pitch wheel | Pitch Bend | Bend (±2 semitones), also bends pads |
| Mod wheel | CC 1 | Vibrato |
| Volume | CC 7 | Master gain |
| 8 pads × A/B | Note On (ch10, notes 30–45) | Trigger the 16 pad samples |
| 4 knobs | CC 20–23 | Assignable (default: Cutoff, Resonance, Drive, Reverb) |

**Making the 4 knobs work:** out of the box the knobs all send the same Pitch Bend.
Reconfigure them once with the **MIDIPLUS Mini32P MIDI Editor** to send distinct CCs
(Knob 1→CC 20 … Knob 4→CC 23) and write to the device; then assign each knob's target
from the **KNOBS** selectors in the UI.

## Build & Run

Requires CMake ≥ 3.22 and a C++20 compiler. First build downloads JUCE 8 (needs network).

```bash
./run.sh                 # Release build + open the app
./run.sh --debug         # Debug build
./run.sh --build-only    # compile only
```

Audio and GUI threads are strictly separated: the GUI writes parameters via
`AudioProcessorValueTreeState` (atomic, lock-free); the audio thread only reads.
