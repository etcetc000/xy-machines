# Omniharp

Select a polyphonic instrument and choose Omniharp under Players. The
instrument sets the sound. Omniharp chooses notes. For a project made with
the experimental split-only version, reselect the player on a fresh track.
The eight saved control slots have changed.

## Play a song

Choose Song and try C, A, F, G on the lower keyboard. In C major this
gives C, Am, F, G. Change Key to transpose without changing fingering.
The header pairs each major key with its relative minor. Set your song key
manually. This player has no direct access to Brain.

Repeat on the upper octave to move from Plain to Rich, Rich to Air or Air
back to Plain. Black keys add colour. All 24 keys work independently.

## Knobs

| Knob | Page 1 | Page 2 |
| --- | --- | --- |
| 1 | Key sets the song key | Genre selects Beats, Soul, Core or Film |
| 2 | Mood gives simple triads, richer sevenths or airy added tones | Progression selects Song, Harp or one of 16 banks in that genre |
| 3 | Shape selects Flow, root position or a manual inversion | Brush plays together, up, down or alternating |
| 4 | Space opens up the chord | Strum sets the gap between notes to 4, 12, 25 or 42 ms |

Click an encoder to change pages. Flow keeps the chord voices near the last
chord. Slash notes show the bottom voice. The separate bass follows the
mapped root. Third inversion on a triad raises it an octave. Close, Open
and Wide on C major in root position give C4 E4 G4, C4 G4 E5 and C4 E5 G5.
Re-strike to hear edits. Hold through a brush. Very high and low notes can
fall outside MIDI range. Use a middle octave and release before shifting.

## Shift

On page 1, hold Shift and turn 1 for Body (Soft, Soft+B, Chord or Full),
2 for octave, 3 for touch and 4 for a quiet high octave double of the
lowest chord voice. B adds bass. Shift settings reset on player selection
and project load. The eight main controls save. If a project used the previous Map and Book controls,
reselect the genre and progression and save again. Their stored positions
have swapped. Song and Harp work the same across all genres.

Strum is a time target. Each gap is rounded to the closest player tick
(minimum one tick). At 120 BPM a tick takes about 2.08 ms. If tempo is
unavailable the player assumes 120 BPM. Pick plays simultaneously.

In Harp, lower keys select chords and upper keys pluck or brush strings.
Shift on page 1 gives backing (Mute, Bass, Chord or Full), string octave,
touch and Hold. Hold remembers the last chord. Releasing a newer key
restores the older held root. On page 2, Shift + 1 in Harp overrides Auto
with a fixed chord shape on literal chromatic roots outside the scale lock.

## Find a progression

Page 2, choose Core with knob 1, then Lift with knob 2. Play the first
four adjacent keys F, F#, G, G# to get C, G, Am, F. Switch Genre to Beats
for BoomBap, Soul for Neo or Film for Score. The next four keys give B,
and the last four C. The upper octave offers a different colour on the
same progression. Control the timing, repeat or skip steps freely.

Each digit is a scale degree in the chosen major key. 1 to 6 in C map
to C, Dm, Em, F, G and Am before colouring. The genre names describe
harmonic starting points. You supply the groove, patch and rhythm.

### Core

| Progression | A | B | C |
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

### Beats

| Progression | A | B | C |
| --- | --- | --- | --- |
| BoomBap | 6262 | 6463 | 3626 |
| LoFi | 4262 | 3624 | 2425 |
| Dilla | 2636 | 4643 | 3632 |
| Dust | 6326 | 4642 | 2362 |
| Chop | 1464 | 6134 | 1435 |
| Trap | 6363 | 6465 | 6163 |
| Drill | 6636 | 6364 | 6336 |
| Grime | 2462 | 2432 | 6232 |
| Dub | 1515 | 4545 | 5154 |
| Roots | 1414 | 4145 | 1545 |
| Afro | 4165 | 4651 | 1456 |
| Amapno | 1642 | 4162 | 6142 |
| Garage | 2654 | 4316 | 6235 |
| House | 4645 | 1465 | 4565 |
| Disco | 2514 | 4512 | 1452 |
| Techno | 6161 | 4141 | 6464 |

### Soul

| Progression | A | B | C |
| --- | --- | --- | --- |
| Neo | 4362 | 3621 | 2513 |
| Slow | 1362 | 4321 | 6215 |
| RNB | 4615 | 3216 | 2356 |
| Gospel | 1415 | 3614 | 4564 |
| Church | 1462 | 2151 | 4151 |
| Motown | 1624 | 5415 | 2145 |
| Funk | 2525 | 2424 | 5451 |
| Pocket | 2625 | 5262 | 2142 |
| Piano | 1356 | 2465 | 1434 |
| Jazz | 3652 | 2511 | 6252 |
| Waltz | 1215 | 1541 | 2415 |
| Bossa | 1426 | 2515 | 3615 |
| Samba | 1615 | 2521 | 1461 |
| Quiet | 4326 | 3262 | 6143 |
| Velvet | 6132 | 4625 | 2453 |
| Late | 3265 | 2461 | 3536 |

### Film

| Progression | A | B | C |
| --- | --- | --- | --- |
| Score | 1643 | 6413 | 4351 |
| Pines | 1463 | 4136 | 6314 |
| Dawn | 1514 | 1561 | 4146 |
| Dunes | 6564 | 3436 | 6563 |
| Noir | 6324 | 2365 | 6432 |
| Ghost | 6264 | 3634 | 4364 |
| Stars | 1546 | 3146 | 5164 |
| Glass | 1214 | 2421 | 4121 |
| Drift | 1412 | 2124 | 6164 |
| Cloud | 4142 | 2146 | 4312 |
| Shore | 1516 | 5141 | 4161 |
| Folk | 1542 | 4154 | 1512 |
| Indie | 4153 | 1641 | 5134 |
| Dream | 4315 | 4163 | 3612 |
| City | 1562 | 4324 | 4531 |
| End | 1654 | 4215 | 4511 |

## Display builds

The collection pin uses the two-octave marker page. Favs runs
`python stage/export.py <fresh-folder>/omniharp` to export the same player
with its animated zither page for SDK 1.26 and later. This page shows the
last pluck order and a brief visual decay. It does not measure audio.
The SDK browser preview of this page is silent.

## References

[HiChord](https://manual.hichord.shop/) inspired the in-key button layout.
[Suzuki OM-108](https://suzukimusic-global.com/products_single.php?products_cd=321)
and [dxsloop](https://github.com/zvenson/dxsloop/blob/main/SLOOP.md) inspired
the split harp. Run `./xy test omniharp --native` from the collection.
