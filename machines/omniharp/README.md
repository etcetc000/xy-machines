# Omniharp

Select a polyphonic instrument and choose Omniharp under Players. The
instrument sets the sound. Omniharp chooses notes. For a project made with
the experimental split-only version, reselect the player on a fresh track.
The eight saved control slots have changed.

## Play a song

1. Start with **Song**, **Pop**, **Flow** and **Close**. Try C, A, F, G on
   the lower keyboard. In C major you get C, Am, F, G. Change Key to
   transpose without changing fingering. The header pairs each major key
   with its relative minor. Choose the key by ear or match Brain manually.
2. Repeat those keys one octave up for the next style. Pop goes to Soul,
   Soul to Air and Air back to Pop. The upper half plays variations in the
   same register. The black keys add colour. All 24 keys work on their own.
3. Click any encoder. Turn Map to **Lift** and play F, F#, G, G# from left
   to right. In C those give C, G, Am, F. Try the next four keys for a
   response and the last four for a turnaround. A, B and C above the key
   markers refer to these three phrase groups. Brackets mark your step.
4. Switch to **Dusk** for a minor start. You control the timing and order.
   Skip, repeat or sequence steps freely. Each group uses four adjacent
   keys, counting both black and white. Both octaves share that map.

## Knobs

| Knob | Page 1 | Page 2 |
| --- | --- | --- |
| 1 | Key transposes all chords | Map selects Song, Harp or one of 16 banks |
| 2 | Style selects Pop triads, Soul sevenths and sixths, or Air suspensions and added notes | Bed selects Soft, Soft+B (bass), Chord or Full (chord and bass) |
| 3 | Inv selects Flow, Root, 1st, 2nd or 3rd inversion | Brush selects simultaneous Pick, Up, Down or alternating strokes |
| 4 | Spread selects Close, Open or Wide | Pace selects Snap, Swift, Lazy or Slow |

Flow chooses a nearby voicing based on the last chord, with a penalty for
tight low semitones. Slash notes show the bottom chord voice. An optional
separate bass follows the mapped root. Third inversion on a triad raises
the whole chord an octave. Close, Open and Wide on C major in root position
give C4 E4 G4, C4 G4 E5 and C4 E5 G5. Changes take effect on the next press.
Brush delays are 2, 6, 12 or 20 player steps at 240 per quarter note.
Hold through a stroke. Release keys before changing track octave. The SDK
supports eight simultaneous input plans. Instrument polyphony can be lower.
Use middle octaves to avoid clipping pitches outside MIDI range.

## Harp

In Harp, lower keys select chords, upper keys pluck or brush strings.
Bed offers Mute, Bass, Chord or Full. Hold remembers the last chord after
release. The newest held root wins. Releasing it restores the prior held
root. Held strings keep their pitch. Use instrument release to set the tail.

Optional Harp settings on page 1 with Shift are fixed quality override,
string octave, touch and hold. Auto uses the selected style. A fixed
quality uses literal chromatic roots outside the scale lock. These four
settings reset on player selection and project load. The main eight save.

## Banks

Each digit is a scale degree in the selected major key. In C, 1 to 6
mean C, Dm, Em, F, G and Am in Pop.

| Map | A | B | C |
| --- | --- | --- | --- |
| Lift | 1564 | 6415 | 4251 |
| Dusk | 6451 | 6345 | 2456 |
| Soul | 2516 | 3625 | 4516 |
| Home | 1451 | 1645 | 2451 |
| Rain | 6435 | 4265 | 3256 |
| Glow | 4365 | 1436 | 2351 |
| Orbit | 1625 | 1364 | 3251 |
| Deep | 6256 | 4635 | 2436 |
| Bloom | 4156 | 5146 | 4325 |
| Night | 6543 | 6423 | 4536 |
| Float | 1345 | 3241 | 6251 |
| Drive | 5145 | 6154 | 2565 |
| Ease | 1425 | 1432 | 6254 |
| Amber | 3641 | 4263 | 2536 |
| Wave | 4561 | 5416 | 3254 |
| Haze | 2463 | 4152 | 5362 |

## References

[HiChord](https://manual.hichord.shop/) inspired the in-key button layout.
[Suzuki OM-108](https://suzukimusic-global.com/products_single.php?products_cd=321)
and [dxsloop](https://github.com/zvenson/dxsloop/blob/main/SLOOP.md) inspired
the split harp. Run `./xy test omniharp --native` from the collection.
