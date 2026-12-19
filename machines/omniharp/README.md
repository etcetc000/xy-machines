# Omniharp

Choose a polyphonic patch, select Omniharp under Players and start in Song.
The track supplies the sound. Set Key manually to match your song. Brain
does not send its current key directly to this player.

## Play by feel

Start at the leftmost F. Try F, D, G, B on the white keys for C, Am, F, G
in C major. Land on the white C for a softer resolution. Transposing Key
keeps all the fingerings. In Song the white keys always have the same roles.

| Key | F | G | A | B | C | D | E |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Role | Home | Lift | Mediant | Tension | Resolve | Relative minor | Turnaround |
| C, Plain | C | F | Em | G | C6 | Am | Dm |

The lower black keys give Cmaj7, Fmaj7, Dm7, Am7 and G7 in order.
The second octave repeats the same roots with a different colour.
Root is the new default. If an existing track still shows Flow, turn
knob 3 to Root for repeatable pitches. Saved knob positions are preserved,
but Song and named progressions have new mappings, including recorded keys.

## Controls

| Knob | Page 1 | Page 2 |
| --- | --- | --- |
| 1 | Key transposes the whole layout | Genre selects Beats, Soul, Core or Film |
| 2 | Colour cycles Plain, Rich and Air | Prog selects Song, Harp or one of 16 tunes per genre |
| 3 | Invert selects Flow, Root or a fixed inversion | Strum chooses Pick, Up, Down or Alt |
| 4 | Spread selects Close, Open or Wide | Gap sets 0 to 100 ms in 2 ms steps |

Click an encoder to change pages. Re-strike after edits. Flow chooses
inversions near the previous chord. Slash notes show the bottom voice
of the chord. An optional bass follows its root. Third inversion of a
triad raises it an octave. Hold through a strum. Extreme octaves can
move pitches outside MIDI range. Release before shifting octaves.

## Shift

On page 1, hold Shift and turn 1 for Body (Soft, Soft+B, Chord or Full),
2 for octave, 3 for touch and 4 for a quiet high octave double of the
lowest chord voice. B adds bass. The drawn Favs build (SDK 1.41+) saves all six Shift selectors per instrument
track with the project. Patterns on a track share them. Top and Hold use
the same selector. Projects without saved settings start at the defaults.
The older collection build keeps Shift settings only for the session.
The eight main controls save per pattern. If a project used the previous Map and Book controls,
reselect the genre and progression and save again. Their stored positions
have swapped. Song and Harp work the same across all genres.

Gap defaults to 12 ms. Zero strikes all notes together. Each onset is
rounded from the start of the chord to the nearest player tick, with a
minimum of one tick between notes for positive settings. At 120 BPM a tick takes about 2.08 ms. If tempo is
unavailable the player assumes 120 BPM. Pick plays simultaneously.

On page 2 hold Shift and turn encoder 4 for Humanize (0–100% in 5% steps,
default 35%). Each brush varies its speed and emphasis across the strings.
The first string stays on time and the bass stays steady. Try Up with a
30 ms gap and repeat one chord. Zero Humanize restores even timing.
Pick and zero Gap bypass Humanize.

In Harp, lower keys select chords and upper keys pluck or brush strings.
Shift on page 1 gives backing (Mute, Bass, Chord or Full), string octave,
touch and Hold. Hold remembers the last chord. Releasing a newer key
restores the older held root. On page 2, Shift + 1 in Harp overrides Auto
with a fixed chord shape on literal chromatic roots outside the scale lock.

## Play a progression

Choose Core and Lift on page 2. Play adjacent keys including the black
keys, left to right. The first eight keys (F through C) give the opening
phrase A. The next eight (C# through G#) answer it with B. Play both
for a 16-step arc, or loop either half. The final eight (A through E)
revisit A with a different colour. Each key always addresses one step.
Jump anywhere, skip, hold or repeat. There is no advancing clock.

The zither page shows the current chord, phrase and step, with two rows
of four chord roots. The three bright blocks on the bottom strip mark
the starts of A (first F), B (first C#) and + (second A). The next
starting key is printed at bottom left. A small m identifies minor roots. The dot marks
your step and the strip under the instrument shows the physical key.
Try Rich with Soul for ninths, Air for suspended and added notes, or
open the spread and change the strum direction to bring out a new top line.
All named progressions stay in the selected major scale or its relative minor.

Digits give scale degrees. In C major, 1 through 6 are C, Dm, Em, F, G and Am
before colouring. The final eight keys share the first column's roots.

### Core

| Tune | A | B |
| --- | --- | --- |
| Lift | 15641255 | 64154251 |
| Dusk | 64516345 | 64154236 |
| Soul | 25163625 | 14564251 |
| Home | 14511645 | 34162451 |
| Rain | 64354265 | 63414236 |
| Glow | 43651436 | 42153645 |
| Orbit | 16251364 | 32564251 |
| Deep | 62564635 | 64152436 |
| Bloom | 41565146 | 43251641 |
| Night | 65436423 | 45365423 |
| Float | 13453245 | 62514251 |
| Drive | 51456154 | 25651434 |
| Ease | 14251432 | 62543251 |
| Amber | 36414263 | 25365425 |
| Wave | 45615416 | 32541251 |
| Haze | 24634152 | 53624515 |

### Beats

| Tune | A | B |
| --- | --- | --- |
| BoomBap | 62626463 | 36262463 |
| LoFi | 42623624 | 24251365 |
| Dilla | 26364643 | 36326145 |
| Dust | 63264642 | 23625436 |
| Chop | 14646134 | 14356251 |
| Trap | 63636465 | 61634243 |
| Drill | 66366364 | 63365643 |
| Grime | 24622432 | 62324156 |
| Dub | 15154545 | 51541451 |
| Roots | 14144145 | 15451645 |
| Afro | 41654651 | 14562515 |
| Amapno | 16424162 | 61423451 |
| Garage | 26544316 | 62351465 |
| House | 46451465 | 45651365 |
| Disco | 25144512 | 14523625 |
| Techno | 61614141 | 64645153 |

### Soul

| Tune | A | B |
| --- | --- | --- |
| Neo | 13624325 | 16436251 |
| Slow | 13624321 | 62153645 |
| RNB | 46153216 | 23561425 |
| Gospel | 14153614 | 45642511 |
| Church | 14622151 | 41514625 |
| Motown | 16245415 | 21456251 |
| Funk | 25252424 | 54516255 |
| Pocket | 26255262 | 21423651 |
| Piano | 13562465 | 14346251 |
| Jazz | 36522511 | 62525145 |
| Waltz | 12151541 | 24153625 |
| Bossa | 14262515 | 36154251 |
| Samba | 16152521 | 14613251 |
| Quiet | 43263262 | 61432515 |
| Velvet | 61324625 | 24536236 |
| Late | 32652461 | 35364251 |

### Film

| Tune | A | B |
| --- | --- | --- |
| Score | 16436413 | 43516245 |
| Pines | 14634136 | 63142651 |
| Dawn | 15141561 | 41462541 |
| Dunes | 65643436 | 65634263 |
| Noir | 63242365 | 64325436 |
| Ghost | 62643634 | 43642513 |
| Stars | 15463146 | 51642351 |
| Glass | 12142421 | 41214525 |
| Drift | 14122124 | 61643215 |
| Cloud | 41422146 | 43125641 |
| Shore | 15165141 | 41615245 |
| Folk | 15424154 | 15124561 |
| Indie | 41531641 | 51342651 |
| Dream | 43154163 | 36125141 |
| City | 15624324 | 45316245 |
| End | 16544215 | 45114251 |

## Display builds

The collection pin uses the two-octave marker page. Favs runs
`python stage/export.py <fresh-folder>/omniharp` to export the same player
with its animated zither page for SDK 1.41 and later. This page shows the
last pluck order and a brief visual decay. It does not measure audio.
The SDK browser preview of this page is silent.

## References

[HiChord](https://manual.hichord.shop/) inspired the in-key button layout.
[Suzuki OM-108](https://suzukimusic-global.com/products_single.php?products_cd=321)
and [dxsloop](https://github.com/zvenson/dxsloop/blob/main/SLOOP.md) inspired
the split harp. Run `./xy test omniharp --native` from the collection.
