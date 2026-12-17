# Omniharp

An Omnichord-inspired note player for a melodic OP-XY track. Choose a polyphonic
instrument with a soft attack and long release for a ringing harp, or a short
pluck for clean rhythmic sweeps. The instrument supplies the sound.

## Play your first progression

1. Select Omniharp as the track player. Leave **Chord** on Auto and **Key** on C.
2. Hold C on the lower half of the keyboard. Starting at the upper F, slide
   across adjacent keys, black keys included. The first three play C, E, G.
3. Try lower C, A, F, G in sequence. Auto gives C major, A minor, F major,
   G major. Hold a high note across a change and pluck the next string.
4. Set **Bed** to Mute and **Brush** to Alt. Tap a lower key once and
   alternate taps near the middle of the upper octave for solo harp sweeps.

The newest held root wins. Releasing it returns to an older held root.
Hold remembers the last chord for future plucks after releasing all roots.
The backing itself stops on release. The instrument's release controls the tail.
If no chord is selected, the strings stay silent.

## Controls

Click an encoder to switch between the two pages. The dots show the selected
root and pressed strings. The chord name describes the next pluck.

| Page | Encoder | Action |
| --- | --- | --- |
| 1 | Chord | Auto follows the selected major key. Chromatic passing roots use major. Fixed choices are major, minor, 7, major 7, minor 7, augmented, diminished, sus4 and add9. |
| 1 | Bed | Mute, root bass an octave below, chord, or both. Backing uses 75% of input velocity. |
| 1 | Brush | Pick plays one string. Up, Down and Alt play from the touched string towards the edge for up to one chord, softening each successive note. |
| 1 | Pace | Snap, Swift, Lazy and Slow space brush notes by 2, 6, 12 and 20 player steps at 240 per quarter. Hold the key through the sweep. |
| 2 | Key | Major tonic for Auto. Choose the relative major for natural minor, e.g. C for A minor. |
| 2 | Oct | Shift the strings ±2 octaves independently of the backing. |
| 2 | Touch | Soft reduces string velocity, Even preserves it, Hard brings quiet hits forward. |
| 2 | Hold | On remembers a chord. Off requires a held root. |

### Voicing on page 1

Hold Shift to see the inversion and spread. Turn **Shift + 1** through Root,
1st, 2nd and 3rd. Each step moves the lowest note up one octave. On a
triad, the last position is the whole chord up one octave (Oct).
Turn **Shift + 2** for Close, Open or Wide. With C major in root position,
the chord and the first three strings follow these shapes.

| Spread | Notes in the backing chord |
| --- | --- |
| Close | C4 E4 G4 |
| Open | C4 G4 E5 |
| Wide | C4 E5 G5 |

The remaining strings continue in chord order above the highest voice.
The bass always stays on the root. Re-strike the lower key to hear the new
backing. Already held strings keep ringing at their previous pitches.
Shift settings return to Root and Close on player selection or project load.

In root position, strings start one octave above the root at Oct 0. With Close spacing, twelve keys give four
repetitions of a triad or three of a four-note chord. Add9 folds the ninth
into the first octave. Out-of-range notes are skipped. The split follows the
track octave for live, sequenced and MIDI input. Notes outside it pass through.
Release keys before shifting the keyboard. The SDK supports eight simultaneous
input plans and the instrument may have fewer voices. Use Mute or Bass on
lower-polyphony patches. Changes affect future attacks.

## Design references

[Suzuki OM-108](https://suzukimusic-global.com/products_single.php?products_cd=321)
inspired the chord vocabulary and multi-octave strumming.
[dxsloop's OMNI mode](https://github.com/zvenson/dxsloop/blob/main/SLOOP.md)
inspired splitting chord selection and strumming across physical keys.
This implementation uses the XY keyboard for the strumplate. It has no
dedicated audio engine, drum patterns or continuous touch sensor.

Run `./xy test omniharp --native` from the collection. See [QA](QA.md) before release.
