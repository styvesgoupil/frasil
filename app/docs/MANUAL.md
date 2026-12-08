# FRASIL

FRASIL turns the M-VAVE FM-1 into an instrument for ambient drones and textures. The drones are the notes
you light, and they never change. A tap latches a drone, and pressing makes it swell. The timbre drifts and ebbs
slowly on its own. Everything flows into a large reverb with shimmer and freeze. Above the drones, GLINT plays small
icy FM bells, by hand, through an arpeggiator or a 32-step sequencer. Under them, BASS holds one deep note, or plays
its own arpeggio or a line of up to 32 steps. The drone has a sequence of its own too: its chords, a step at a time.
Over them all, the LEAD plays your melodies: a warm voice, its keys sounding only while you hold them. One step past
it, MIDI sends the keys to your computer, an instrument there playing over the drones.
Chance comes in only where you let it (CHANCE skips steps, RANDOM and DRIFT pick an arpeggio's order, SPARKLE lets
glints fall on the notes your drones hold).

![The play page: the white header with the scene, NEW SHARD, a dot by its name (the sound changed), the track at its right; the key, A PHRYGIAN, at the river's top left; three voices as currents of ice in the river; the drone's mix and WARMTH as four strata under the waterline; TRACK, PRESET and TIMBRE at the bottom](img/screen-play.png "The play page, three voices sounding")

---

## Contents

1. Install
2. How FRASIL works
3. The screen
4. Playing
5. Harmony and the keys
6. GLINT
7. BASS
8. LEAD
9. DRONE SEQ
10. The pages
11. Scenes and presets
12. MIDI
13. PERFORM
14. The lights
15. Troubleshooting

---

## 1. Install

**Try it first:** the emulator runs the same code in the browser, with sound. No FM-1 needed.

**Install from the browser:** in Chrome or Edge, connect the FM-1 by USB, open the installer and press Install.
The browser asks once to allow MIDI: allow it. Don't unplug the cable while it writes.

**Install from a terminal:** `python3 base/tools/fm1_install.py frasil-VERSION.fwsc`, from a checkout of FRASIL's
repository.

**Back to the official firmware:** install M-VAVE's V15 from the installer or from The FM-1 Firmware Hub. If the
FM-1 no longer starts, hold OCT− while you switch it on: it waits for an update over USB.

**FM-1s sold since autumn 2026** have a newer flash chip. FRASIL 3.2 and later support it; on those, 3.1 and earlier
can't keep saves or take an update. If the update to 3.2 stops on one, hold OCT− and OCT+ for 10 seconds (UPDATE
MODE) and install from there.

FRASIL keeps its scenes, your presets and its settings in the FM-1's flash, in its own format. Another firmware may
not read them, and may overwrite them: back them up first (section 11, Backing up).

---

## 2. How FRASIL works

FRASIL plays four tracks, each an instrument of its own: the **DRONE**, **GLINT**, **BASS** and the **LEAD**. Turn
**SELECT** (the screen calls it TRACK) to choose one. The keys play it, the header at the top of the screen takes its
colour (DRONE white, GLINT ice blue, BASS orange, LEAD rose, MIDI violet), and **EDIT**, **ENV**, **ARP**, **SEQ** and **REC** act
on it: its sound, its envelope, its arpeggio, its sequence, its recording. PRESETS (B) and ALGORITHM (C) turn its
preset and its brightness. What the others play goes on.

**The drone.** Every note you light is a **voice** (up to 8), and every voice sounds three layers of the drone:

- **CHOIR:** three detuned saws (or pulses) through a low-pass filter that follows the note. Warm, wide, vocal.
- **PARTIALS:** 8 additive harmonics, each drifting on its own in level and tuning. Bright or dark, odd, stretched
  into bells, with a formant.
- **BREATH:** noise (a hiss or sparse grains) through three resonators tuned to the note, from air to glass.

With the DRONE selected, EDIT opens **DRONE TONE**, then **DRONE MOTION**, then two pages for each of the drone's
layers: the first its level and main character, the second (CHOIR II, PARTIALS II, BREATH II) its source and what
shapes it after; CHOIR has a third, CHOIR III (SOFT). DRONE TONE shapes the whole drone: its PRESET, TIMBRE (all three layers brighter or
darker), SPACE (how much of it goes to the reverb) and BODY. At 100 % BODY leaves the drone as its settings make it.
Turned down, it thins it out without changing them: the choir closer and quieter, fewer partials, little breath,
narrower, less warmth, its low body taken off. The presets leave it where it is. An LFO can move it. **ALGORITHM**
(C) turns TIMBRE, on any page, while the DRONE is selected. How far the drone drifts is on EDIT's second page, DRONE
MOTION: MOTION, its RATE, TIDE and its PERIOD.

**The presets.** Turn **PRESETS** (B), on any page: the selected track's preset. The names fill the screen while you
turn (the name grid, section 3). For the DRONE, 36 drones, each setting the three layers (their levels, all their pages)
and the drone's own (DRONE TONE but BODY, DRONE SHAPE's ATTACK and RELEASE, DRONE MOTION). The cloud, PRESSURE and
VELOCITY stay as they are. MIST, CATHEDRAL, GLACIER, ABYSS, AURORA, EMBER, TIDE, DUST, WIND, ORGAN, HOLLOW, VOWEL,
SHIMMER, CHANTER, ENSEMBLE, BELLS, NOCTURNE, HAZE, PULSE, RIME, DEEP, SPECTRAL, RUST, STILL, VELVET, CHROME, SWARM,
FOGHORN, SOLAR, CAVE, GLASS HARP, MONK, STATIC, LULLABY, STORM, PRISM. Before them, **CUSTOM**: your own. Turn any of
those settings and the drone becomes CUSTOM, from where it was. Another preset doesn't lose it: turn back to CUSTOM and
it is there. A scene keeps its CUSTOM, and the preset chosen over it. GLINT's 23 presets are in section 6, the bass's
eight MODELs in section 7, the LEAD's presets in section 8. The presets you store yourself come after the factory ones
(section 11).

You don't choose a drone layer per note: all three play every note, and you mix and shape them. Then WARMTH (a soft
saturation) feeds **CLOUD**, the reverb: an 8-line modulated network with diffusion in its loop, a pre-delay, a
pitch-shifted **shimmer** inside the loop, and **FREEZE**. Its tail runs from 0.4 to 60 seconds.

Your drones' notes never change. What moves on its own is the sound: **MOTION** is a slow random drift of each
partial, detune and resonance; **TIDE** is a slow swell of the timbre over minutes. Chance comes into the notes only
where you let it: **CHANCE** skips steps, RANDOM and DRIFT pick an arpeggio's order, **SPARKLE** plays glints of its
own on the notes the drones hold.

**GLINT** is a track above: 4 voices of clean FM. Each note rings and fades like a bell, or sings on as a lead. The
drones keep sounding while you play GLINT.

**BASS** is a track under everything: one deep note at a time, held like a drone. It stays out of the reverb, but for
its SPACE.

**LEAD** is a track over everything: a warm voice for melodies. Its keys sound only while you hold them: one note at a
time, gliding (MONO), or chords (POLY, with KEYS' NOTES on CHORD). It has no arpeggio and no sequence (section 8).

**MIDI**, one step past the LEAD, plays nothing here: its keys go out over USB to an instrument on your computer, while
the four tracks play on (MIDI OUT, section 12).

**Arpeggios and sequences.** GLINT and BASS each play their keys as they come, through an arpeggiator (**ARP**), or from
a sequence (**SEQ**): one at a time, turned ON on its button's first page. The DRONE, GLINT and BASS each have their own
sequence (the LEAD has none): up to 32 steps, each track on its own RATE, all three on one beat, started and stopped
together by **PLAY**. **REC** records what you play into the selected track's sequence.

**GENERATIVE FX** (FX's first page) acts on everything at once: SWELL swells every voice, SPARKLE scatters glints over
the drones' notes, BLUR dissolves the drone into the cloud, SINK takes the whole mix under a low-pass (section 10).

---

## 3. The screen

FRASIL's screen is a river at night. Pitch is height above the waterline. Each voice is a current carrying ice.

- **The current** is CHOIR: its line grows brighter as CHOIR gets louder.
- **The crystals** are PARTIALS: more of them as PARTIALS gets louder.
- **The mist** around the current is BREATH.
- **Pressure** warms a voice's crystals to lamp light. **GLINT** notes shine in the sky above. **FREEZE** sets the
  crystals into a lattice and stills the water.
- **The bass** is a slow swell in lamp light, the bass's colour, across the whole river at its note's height, the
  water darker under it; pressing into it brightens it. Its note is written on the right.
- **The LEAD** is a light in its rose at its note's height, as bright as it sounds, gliding with GLIDE. What it sang
  drifts downstream and fades: the melody stays a moment. In POLY each voice is a light of its own. While the keys play
  the LEAD, its newest note is written beside it.
- **SINK** darkens the river from the top as it is turned, deep water closing over it. **BLUR** thickens the haze
  off the water, the reverb's, as SPACE toward 90 % would.

![A held key pressed in: its voice glows amber](img/screen-pressure.png "Pressure warms a voice")

Under the waterline, four strata show the drone's mix: CHOIR, PARTIALS and BREATH, each drawn as its own thing in
the river, and WARMTH, as embers in lamp light. K1–K4 set them. The one you turn lights up.

At the top left of the river, on the play page, the key: its root and scale (A PHRYGIAN), once you set a scale or a
chord. It shortens when the tags at its right crowd it, and gives way when they take the whole row.

At the top right of the river, only what is on, out of sight elsewhere: **SEQ** (ice while GLINT's sequence runs,
slate while it is stopped) or **REC** (lamp, while it records); **ARP**, or **ARP LATCH**, while GLINT's arpeggio has
notes (slate while it waits); **BASS SEQ** (lamp while the bass's sequence runs, slate while it is stopped) or
**BASS REC** while it records; **BASS ARP** while the bass's arpeggio plays; **DRONE SEQ** (white while the drone's
sequence runs, slate while it is stopped) or **DRONE REC** while it records; **LFO** and three dots, one for each, ice
while it runs; **SWELL** (lamp) while it swells.

**The header** is the selected track's. The whole band at the top of the screen is filled with its colour, DRONE white,
GLINT ice blue, BASS orange, LEAD rose, MIDI violet, and the page's name and the track's name are written dark on it: wherever you
are, you see which track the buttons act on (GLO > SCREEN's HEADER on DARK turns it round: the band dark, its words in
the track's colour, section 10). On the play page the title is the scene's name, as large as it fits (a long one
smaller; one that still does not fit rolls slowly along and back), with a dot while the sound differs from the scene's.
Elsewhere, the page's name; SCENES adds CHANGED while the sound differs. FRASIL's name stays on the logo screen. Under
the title, a dot for each page of its button, the one on screen larger and darkest; a button with one page has none, an
ARP or a SEQ that is OFF among them. At the right: the track's name, CHORD before it a little paler while its keys play
chords (CHORD · GLINT: KEYS' NOTES on CHORD, and heard; not on GLOBAL); LIVE or STEP in its place while that track
records. On the track's SEQ pages the title already says the track, so the corner says how to clear its sequence, CLEAR
[OCT−] + [REC], and during a take the title says the take: GLINT LIVE, DRONE STEP. The octave isn't in the header: OCT+
or OCT− shows it large over the strip for a moment, the page staying. Beside them: FREEZE while the cloud is held (on
the play page a flake, when the name leaves it no room); a small dot for 3 seconds after the engine lightened the sound
(section 15, Crackles); on GLOBAL, the processor's load. When it is full, the least important items step aside. A long
title is drawn smaller beside CHORD · DRONE. At the far right, in the margin, the battery: it fills with green, turns
yellow at 30 % and under, red at 10 % and under. It moves slowly, so a loud chord or plugging in USB doesn't make it
jump; plugged in, it fills up again.

![GLINT I, CHORD · GLINT at the right of the header: GLINT's keys play chords](img/screen-head-chord-glint.png "KEYS' NOTES on CHORD")

For a moment the header gives way to a message (STORED 09 ABYSS, FILTER > LFO 2, ARP ON · SEQ OFF); to PLAY held
(RELEASE ALL or RESTORE, a line of progress under it); on the play page and SCENES, to a scene's MORPH (an arrow, the
scene's name, a line for how far it has come; elsewhere, only the line, under the page's name); while OCT− and EDIT
are held, to COMPARE · AS SAVED; and while a recording counts in, to COUNT-IN and its beat (COUNT-IN · 2).

**The CPU line.** On the bottom row of every page but the logo screen and the visualizer, a thin line with a tiny CPU
label at its left shows how busy the FM-1's processor is. It fills from the label as the load grows; the whole row is
100 %. It is grey, yellow from 85 %, red from 92 % (each colour goes back only 2 % under its line, so a load sitting on
it doesn't flicker). A peak stays a moment. On GLOBAL, the header says the load too.

At the bottom of the play page, the three left encoders: **TRACK** (SELECT: DRONE, GLINT, BASS, LEAD), the track's
**PRESET** (PRESETS: its name under PRESET; the bass's MODEL under MODEL) and what ALGORITHM turns for it: the drone's
TIMBRE, GLINT's BRIGHT, the bass's FILTER, the LEAD's FILTER.

**The badges.** Every setting on screen wears the badge of the control that turns it. A blue disc numbered 1–4 is
K1–K4, the four encoders at the top right. An orange disc A, B or C is SELECT, PRESETS or ALGORITHM, the three
encoders on the left. Turning ALGORITHM shows its value large for a moment, on any page; SELECT shows the track large
over the river on the play page alone. Elsewhere the page stays, a track's own pages following the new track at once,
and the header's colour says it.

**The name grid.** A setting with a long list of names (the drone's PRESET, GLINT's PRESET, the bass's MODEL, an
LFO's TARGET, SCALE, CHORD and the like: eight choices or more) shows them all while you turn it. The page gives way
to a grid of the names, down the left column, then down the right, ten rows to a screen, more screens if they need
them (dashes at the foot); the choice framed in ice, your presets a little brighter; the header says the setting's
name. **OCT+** and **OCT−**, while the grid is open, move the choice a screen on or back (with OCT− held to pick
unheard, only OCT+ does); the octave doesn't move. The sound follows a moment after you stop turning (about a quarter
of a second), so a quick turn through the drones doesn't play each of them.

- **A track's preset, an LFO's TARGET:** the header says [SEL] SELECT. **SEL** keeps what you hear; **FX** brings back
  the sound as it was before the grid opened. Only those two are lit; the grid stays until you press one, the other
  buttons and the knobs waiting.
- **SCALE, CHORD, MASTER EQ's PRESET and the like:** the header says where you are (5 / 12). The grid closes 1.2
  seconds after the last turn, or at once on any button, which then does its own job.

An LFO's TARGET opens on six screens, two sections a screen, each in a box: DRONE and CHOIR; PARTIALS and BREATH;
GLINT and GLINT II; BASS and GLOBAL; LOFI TAPE and LEAD; LEAD ENV and LEAD DELAY (LOFI TAPE's section named after its
MEDIA: LOFI VINYL, LOFI AM, LOFI PHONE). The names are in their track's colour, GLOBAL's and LOFI's in green, the
LEAD's in rose. OCT+ and OCT− turn the screens.

![The name grid: PRESET, the drones down two columns, EMBER framed in ice; SEL SELECT in the header; dashes at the foot for its two screens](img/screen-grid.png "PRESETS turned")

![An LFO's TARGET: its first screen, OFF, then DRONE and CHOIR in their boxes, CH SOFT framed; four dashes at the foot](img/screen-grid-lfo.png "LFO, twice, then K1")

![ALGORITHM turned: TIMBRE 55 large over the river, the strata dimmed](img/screen-overlay.png "ALGORITHM turned")

**Pop-ups and questions.** A warning takes the whole screen until you press **SEL**: something did not happen, or
wants your hand (STOP FIRST, NOT RESTORED, NOT STORED, MIDI LEARN: TURN ONE FIRST), or what a restore from USB did
(RESTORED). Its one button, OK, is SEL, the only light left on. SEL only closes it: you are back where you were, the
lights too. Meanwhile the keys and MIDI play; the other buttons and the encoders wait. Everywhere a question is
asked, **SEL** is yes (OK, restore) and **FX** is no (cancel), and only the buttons that answer are lit. Saving too:
SEL goes on, FX goes back (section 11).

**FRASIL Learn.** Open https://learn.frasilsynth.com/ in Chrome or Edge and connect the FM-1 by USB: a lesson starts.
WELCOME TO LEARN MODE stays on the screen until you press a button or a key, or turn a knob. That first touch does
nothing else.

**HOME's pages.** Tap HOME for the play page, then again: KEYS (how the keys play the selected track, section 5),
MIXER, CLOUD SEND, TRACKS LINK (tracks that follow the drone or the bass, section 5), PERFORM (the keys play the
light on Perform, section 13), the visualizer, the logo screen, and back to the play page.

**The visualizer.** HOME's seventh page: the whole screen is a picture of what plays, with no header and no words. Each
drone voice is a ring of ice, wider for a lower note; pressure opens it, a new chord sends a wave out from the middle.
GLINT's notes are sparks joined like stars, the bass a fire from below, the LEAD rose lights, the cloud rising specks;
FREEZE frosts it all. K1–K4 turn CHOIR, PARTIALS, BREATH and WARMTH as on the play page, and the picture shows them.
While something sounds there, the screensaver waits. Turn to another track and the header shows its name a moment.

![The visualizer: four drones as rings of ice, a bass note's fire from below, GLINT's sparks](img/screen-visualizer.png "HOME, seven times")

**The mixer.** A fader for each track, DRONE, BASS, GLINT and LEAD, each in its colour, with the track's meter beside
it, live. K1–K4 move them. 100 is the level as it is (a mark on the fader), up to 127. The faders are the tracks'
levels in the mix, after their own sound: DRONE and GLINT take what they send into the cloud down with them. Hold
**OCT−** and turn K1–K3: the PAN of DRONE, BASS and GLINT, L50 to C to R50 (a balance), kept in each scene; a small
scale above each fader shows it (a dot, lit while turned), the footer shows the pans instead of the levels while OCT−
is held, and the octave does not change. The LEAD has no pan: with OCT− held, K4 still turns its level. The page's
foot says it: PAN: HOLD OCT− AND K, OCT− drawn as a key. An LFO can move each pan (TARGET's DRONE PAN, BASS PAN, GLINT
PAN, on the LFO's page: LFO held and a knob turned on MIXER routes the level under it). The cloud's own level and pan
are on CLOUD III (FX, K4: LEVEL; section 10). While your computer's audio comes back over USB (RETURN, section 12), a
fifth fader joins them, violet: RETURN, 0 to 100 %, on ALGORITHM (C), each knob's badge at its fader's foot. It shows
from the computer's first sound and goes two seconds after its audio stops.

**CLOUD SEND** gathers what each track sends into the cloud: DRONE (DRONE TONE's SPACE), GLINT (GLINT DELAY's SPACE),
BASS (BASS II's SPACE) and LEAD (LEAD DELAY's SPACE), on K1–K4. The same settings as on their own pages.

**The logo screen.** HOME's last screen: the logo, alive, the version at the top right, the sky over two thirds of
the screen, FRASIL's site up in it (frasilsynth.com: its River backs up and edits your scenes). Over the waterline,
granules of frasil drift like stars: they follow what plays (faster with MOTION), pressure warms them, GLINT notes
sparkle among them. Under it, the water: night blue, slow swells of light passing through it, the sky's light on it in
short strokes that come and go, and the letters in it, deep blue, swaying. FREEZE stills it all. PLAY and the octave
buttons leave it open, so you can play from it. HOME again goes back to the play page.

![MIXER: the four faders and their meters](img/screen-mixer.png "HOME, three times")

![MIXER while the computer's audio comes back: a fifth fader, RETURN, violet; each knob's badge at its fader's foot](img/screen-mixer-return.png "HOME, three times, the computer playing through")

![The logo screen](img/screen-logo.png "HOME, eight times")

**Help.** Hold HOME: the help screen opens and stays, on the page with the button of the page you were on. Turn
SELECT for its five pages: the buttons in the panel's order (three pages), the encoders, the keys. Each line gives a
control's job, then the control, and under it, in amber, what it does again, held, or with something else. Tap HOME
to close it and go back where you were.

![Help, its first page: GENERATIVE FX on FX (again: CLOUD, PUMP; hold: FREEZE), HARMONY on SEL (hold: NOTES; hold and a K: LFO amount), ENVELOPE on ENV (hold: SWELL), LFO 1, 2, 3 on LFO (again: next page; hold and a K: route)](img/screen-help-1.png "Hold HOME")

**Screen reader.** FRASIL tells a screen reader on the computer what its screen shows. Plug the FM-1 in over USB,
open [fm1-reader](https://charlesvestal.github.io/fm1-reader/) (Charles Vestal's, for the FM-1's firmwares) in Chrome
or Edge, and connect. It speaks with its own voice, or hands the words to the computer's screen reader (VoiceOver,
NVDA). You hear each page as you reach it, with its four settings; a knob's name and value as you turn it; a list's
choice and its place (DORIAN, 4 OF 12); the name you write, a character at a time; every message and warning. Its
*Read the whole screen* button (W) says it all.

**Screen mirror.** The screen, large, on a computer. Plug the FM-1 in over USB and open
https://viewer.frasilsynth.com/ in Chrome or Edge, on a computer or an Android phone. Safari has no Web MIDI, so
there is no mirror on an iPad or an iPhone. It shows every page, value and message as the FM-1 does; its buttons and
knobs work the FM-1's (its keys don't play). Nothing is sent until the page asks; the sound is the same with it on. On a slow link
the moving river can lag behind. It works alongside PERFORM and the screen reader. On the SMK-37 too.

---

## 4. Playing

The DRONE selected (SELECT all the way left):

| Gesture | What happens |
| --- | --- |
| **Tap a key** | lights the note, or a chord (see Harmony). It rises over ATTACK and stays |
| **Tap a lit key** | it fades over RELEASE |
| **Tap another key** | it takes the place of what is lit, which fades over RELEASE; keys pressed together stay together. With KEYS' STACK ON, it joins them (section 5) |
| **Hold a key and press** | the voice swells and opens (PRESSURE sets how much). Let go: it stays lit |
| **Hold ENV** | SWELL: after 0.4 s, every drone voice swells together (1.5 s up, 1.5 s down once let go); ENV is lit while it lasts. Whatever track is selected |
| **SWELL** (FX, GENERATIVE FX's K1) | held where you leave it: every voice swells as far as it is turned (with ENV's and CC 11's, the most of them). A scene keeps it |
| **Hold SEL, tap a key** | a single note over what is lit, even when CHORD makes chords, whatever KEYS' STACK says (on the bass it takes the note's place: it has one voice) |
| **Hold SEL alone, let go** | flips NOTES, SINGLE NOTE or CHORD (section 5). FM-1 only |

With KEYS' LATCH OFF (HOME, KEYS, K3), notes sound only while their key is held (section 5).

On any track:

| Gesture | What happens |
| --- | --- |
| **Turn SELECT** | the track: DRONE, GLINT, BASS, LEAD, MIDI (it stops at each end; MIDI: the keys to your computer, section 12). The keys play it, the header takes its colour, and on EDIT, ENV, ARP and SEQ the page follows it (below). On SCENES it picks the slot, as K1 does, and leaves the track as it is |
| **Hold OCT−, turn SELECT** | the track changes and the page stays: play the drones while the bass's page is on screen. The header follows the track, the page doesn't. The octave doesn't move |
| **Hold a page button, turn SELECT** | that button's pages, one a detent, both ways, round (FX, SEL, ENV, LFO, EDIT, GLO, HOME, ARP, SEQ; not SAVE) |
| **Turn PRESETS** | the track's preset, in the name grid: the drone's (CUSTOM, then the 36, then yours), GLINT's, the bass's MODEL, the LEAD's. You hear each as you stop on it; SEL keeps it, FX goes back to the sound before |
| **Hold OCT−, turn PRESETS** | picked unheard: the grid's choice framed in amber, the sound going on as it is; let OCT− go and it is taken (the octave unchanged) |
| **Turn ALGORITHM** | the track's brightness: the drone's TIMBRE, GLINT's BRIGHT, the bass's FILTER, the LEAD's FILTER |
| **Hold GLO, turn ALGORITHM** | MASTER FILTER's CUTOFF (FX), whatever the track; with the filter OFF, it turns on, LOW PASS |
| **OCT− / OCT+** | octave −3 to +2, shown large over the strip a moment; at power-on −1, where the keys run F2 to G4. While the name grid is open, its screens instead |
| **Hold OCT−, turn K1–K4** | MACRO 1 to MACRO 4, from any page: the page stays, the header says where the macro is (MACRO 2 +40%); the octave doesn't move. On MIXER, CLOUD III's K4, an ENV page's ATTACK and a preset picked unheard, OCT− keeps its own gesture there (section 10) |
| **Hold OCT+, turn K1–K4** | MACRO 5 to MACRO 8, from any page, the same way |
| **OCT− + OCT+** | ANCHOR: the scene as it sounds now kept, the octave with it (ANCHOR SET), a violet frame round the screen, breathing, while it is. Change anything. Press them again: MORPH (MORPH TO ANCHOR), the sound gliding back over 8 s, SWELL with it, the values on the screen gliding with it, its choices (a preset, ROOT, a TYPE, PLAYS, the steps) switching halfway, the frame erasing counter-clockwise from the top as it goes. Hold them a moment: BACK (BACK TO ANCHOR), every setting as it was, at once; pressed again during the MORPH, there at once too. What plays plays on. Loading a scene lets the anchor go. Nothing is stored: it is gone at power-off. (Held past 7 s, the two count down to UPDATE MODE, entered at 10 s: let go.) |
| **Hold EDIT** | the key map: three black keys light (below) |
| **Hold PLAY** | after 0.6 s, RELEASE ALL: the drones, the bass, the glints, the arpeggios and the sequences; the beat begins there (below). From 0.2 s the header says RELEASE ALL, a line counting down under it: let go then, before 0.6 s, and nothing happens |
| **Hold PLAY again** | with nothing playing: RESTORE, the scene again (RESTORED): what the last RELEASE ALL let go, else the scene's own notes as saved (at power-on, say): its latched drones, the arpeggios' notes, the bass; and every sequence that is on, from its first step; the beat begins there |
| **Tap PLAY** | with nothing playing at all: the scene, its DRONE, GLINT and BASS, as held (RESTORE). Else the transport: every sequence that is on stops, or they all start together from their first steps, at once, the beat beginning there; an arpeggio waits, or goes on from the top. A stop leaves the beat going. With no sequence or arpeggio on, it only says HOLD PLAY · RELEASE ALL |
| **Tap PLAY twice** | quick, while anything plays: RELEASE ALL, as held (the first tap stops the sequences, the second lets everything else go); hold PLAY then for RESTORE. On SCENES each tap loads |
| **Hold OCT−, press PLAY** | CUT: every sound gone at once, the cloud's tail, GLINT's echoes and the tape's loop too (RELEASE ALL lets them ring out): a 6 ms fade, then silence (CUT · ALL SOUND). The sequences stop, as RELEASE ALL stops them, and the beat begins there; the octave doesn't move. On VINYL, the turntable stops instead: the record slows to a stop in three quarters of a second, then silence (section 10). PLAY then, tapped or held: RESTORE |
| **Hold GLO, tap PLAY in time** | TAP: TEMPO from your taps, the header saying it (TAP · 120 BPM). From the second tap, the average of the last three beats, in whole BPM, 30 to 240; pause 2.5 s and the next tap starts again. Only the tempo changes: the beat goes on where it is, and PLAY starts or stops nothing. While a MIDI clock leads, nothing (TAP · TEMPO (EXT)) |
| **REC** | records into the selected track's sequence, from any page: its SEQ II opens, LIVE; again STEP, again OFF (section 6, Recording) |
| **Hold SEQ** | the selected track's STACK on or off (KEYS, section 5), from any page |
| **Hold OCT−, press REC** | on the track's SEQ pages: CLEAR, its sequence emptied (UNDO TAKE brings it back) |
| **Hold SAVE, press REC** | STORE: the current scene into its slot, in one gesture (section 11) |
| **Hold FX** (or CLOUD's K4) | FREEZE: the cloud holds what is in it, without end and without darkening. Nothing more goes in: what you play next sounds dry over it. Off: it thaws, and fades over DECAY. The page stays; FX stays bright while it is on |

**The buttons.** A press shows, a hold acts. Every button does its job when you let it go, but OCT− and OCT+, which
act at once. Held 0.4 s (PLAY 0.6 s, REC 0.8 s), it does its other thing instead. A button used with something else
(SEL with a key or an encoder, SAVE with a key or REC, LFO with an encoder, GLO with a CC or ALGORITHM, EDIT with a
key, a page button with SELECT) does nothing more when you let it go.

**The track and the pages.** EDIT, ENV, ARP, SEQ and REC act on the selected track; FX, SEL, LFO, GLO, HOME and SAVE are
the same whatever it is. Turn SELECT on one of the track's pages and the page follows: ENV, ARP and SEQ go to the same
page of the new track (GLINT ADSR to BASS ADSR, GLINT SEQ II to DRONE SEQ II; to the first page if that one is not
there; on the LEAD, ARP and SEQ go to their NOT AVAILABLE FOR LEAD page), EDIT to its first page, at once. The track
shows large over the river on the play page only. On the other pages only the track changes. Hold OCT− as you turn
SELECT and the page stays where it is, whatever it is; the header goes with the track, so a white band can say BASS
ADSR: the knobs are that page's, the buttons and the keys the new track's. What plays goes on: a latched drone or bass
stays latched, and a key held down while the track changes ends as it began. While a recording runs, SELECT waits: the
header says RECORDING, and REC: OFF smaller beside it.

**EDIT held: the key map.** Hold EDIT: the three leftmost black keys (F♯, G♯ and A♯ of the lowest octave) light,
every other key goes dark. Press one, EDIT still held, to jump to a group of the track's pages; its key lights. On the
DRONE: F♯ CHOIR, G♯ PARTIALS, A♯ BREATH, the same key again the group's next page, round (CHOIR, CHOIR II, CHOIR III).
On GLINT: GLINT I, GLINT II, GLINT DELAY; on BASS: BASS I, BASS II, BASS TONE; on the LEAD: LEAD I, LEAD II then
LEAD III, LEAD DELAY; on MIDI: MIDI OUT, MIDI CC, MIDI CC II. Those keys sound nothing; the others are
silent while EDIT is held. Let EDIT go: the page stays, the keys' lights come back. A tap on EDIT opens its first page,
as ever. With OCT− held, EDIT is COMPARE instead (section 11).

**PLAY restarts the beat.** When PLAY starts the transport (a tap), when it is held (RELEASE ALL, and again,
RESTORE), and at a CUT, the grid starts again from its top at that moment, as a MIDI Start does: a beat and a bar
begin there. Everything on the grid starts with it: OCT's blink, REC's flash and the metronome, the LFOs on the grid
(from the top of their turn), PUMP, the arpeggios (from the top of their patterns), the three sequences (from their
first steps, at once) and PULSE's divisions. While a MIDI clock comes in, the beat is the clock's: PLAY leaves it
where it is, and the sequences start on its next step (MIDI Start resets it). A tap that stops the transport changes
nothing. A scene loaded with its notes (LOAD on SND+NOTES) starts the beat there too, as PLAY does (section 11).

**A page button and SELECT.** Hold a page button and turn SELECT: its pages, one a detent, in the order its taps go
(an ARP or SEQ that is OFF has only its first), round; from another button's page, its first (turned back, its last).
The page shows at once. Let go: nothing more, no next page, no hold. If the hold acted before SELECT moved (held past
0.4 s), the first detent undoes it: FREEZE and the arpeggio's LATCH back as they were, COMPARE and SWELL over, EDIT's
key map closed. HOME is the exception: once its help is up, SELECT turns the help's pages.

| Button | Tap | Hold | Held, with |
| --- | --- | --- | --- |
| **FX** | GENERATIVE FX; again: CLOUD, CLOUD II, CLOUD III, MASTER FILTER, LOFI TAPE, LOFI TAPE II (only while MEDIA is on), PUMP, PUMP II | FREEZE on or off | SELECT turned: its pages |
| **SEL** | HARMONY | | held alone, then let go: NOTES, SINGLE NOTE or CHORD (FM-1 only) · a key: a single note · K1–K4 turned: the AMOUNT of that setting, on its LFO or its macro (section 10) · SELECT: its page |
| **ENV** | the track's envelope: DRONE SHAPE, GLINT ADSR, BASS ADSR, or LEAD ADSR and LEAD FILTER | SWELL of the drone, while held | SELECT: its page |
| **LFO** | LFO 1; again: its targets, LFO 2, its targets, LFO 3, its targets, MACROS, MACROS II | | K1–K4 turned: that setting onto an LFO or a macro · a key: the key takes what was turned last (section 10) · SELECT: its pages |
| **EDIT** | the track's sound: DRONE TONE, DRONE MOTION and the drone's layers (9 pages), GLINT I, II, DELAY, BASS I, II, TONE, or LEAD I, II, III, DELAY | the key map: F♯, G♯, A♯ jump to the track's groups | with OCT− held, COMPARE: the scene as saved (section 11) · SELECT: its pages |
| **GLO** | GLOBAL; again: MIDI, MIDI II, MASTERING, MASTER EQ, MASTER EQ II, ROUTING, SCREEN, RECORD | | a CC from a controller: MIDI learn (section 12) · PLAY tapped in time: TAP, the TEMPO (section 4) · SELECT: its pages |
| **HOME** | the play page; again: KEYS, MIXER, CLOUD SEND, TRACKS LINK, PERFORM, VISUALIZER, the logo | help, on the page with this page's button | SELECT: its pages |
| **SAVE** | LOAD or SAVE: the scenes, or storing a scene or a preset (section 11) | | a white key: that scene · REC: STORE the current scene |
| **ARP** | the track's arpeggio: its ON/OFF first, its pages while ON. On the DRONE: NOT AVAILABLE FOR DRONE; on the LEAD: NOT AVAILABLE FOR LEAD | the track's arpeggio LATCH (on: ARP ON too); nothing on the DRONE or the LEAD | SELECT: its pages |
| **SEQ** | the track's sequence: its ON/OFF first, its pages while ON. On the LEAD: NOT AVAILABLE FOR LEAD | the track's STACK, on or off; nothing on the LEAD | SELECT: its pages |
| **PLAY** | start (the beat from there; with nothing playing, the scene's DRONE, GLINT and BASS), stop the sequences and arpeggios; twice quick: RELEASE ALL; on SCENES: load (with nothing playing, it plays at once) | RELEASE ALL; with nothing playing: RESTORE, the scene again (the beat from there) | pressed with OCT− held: CUT, every sound gone at once · with GLO held: TAP, the TEMPO |
| **REC** | record into the track's sequence, from any page (its SEQ II opens): LIVE; again STEP; again OFF. On the LEAD: NOT FOR LEAD | 0.8 s: the metronome off, or on again | pressed with OCT− held, on the track's SEQ pages: CLEAR |

---

## 5. Harmony and the keys

SEL opens HARMONY. You set a key once, then every key you tap plays something that belongs to it.

| K1 | K2 | K3 | K4 |
| --- | --- | --- | --- |
| ROOT: C to B | SCALE | CHORD | VOICING |

![HARMONY: A, PHRYGIAN, SUS4, OPEN](img/screen-harmony.png "SEL")

**Scales:** CHROMATIC, MAJOR, MINOR, DORIAN, PHRYGIAN, LYDIAN, MIXOLYDIAN, LOCRIAN, HARMONIC, MELODIC,
PENTA MAJ, PENTA MIN. A key outside the scale plays the scale's note just below it. The scale's keys glow faintly.

**Chords in the scale:** SINGLE, FIFTH, TRIAD, SEVENTH, SUS2, SUS4, ADD9, QUARTAL. Each key builds the chord from
the scale's own notes. In D MINOR with SEVENTH, D plays Dm7, E plays Em7♭5 and F plays Fmaj7.

**Fixed chords:** MAJ, MIN, MAJ7, MIN7, DOM7, AUG, DIM: the same shape on every key.

**Voicing**, for D MINOR with TRIAD:

- **CLOSE:** D3 F3 A3, tight, within an octave.
- **OPEN:** D3 A3 F4, the second note an octave up. More air.
- **WIDE:** D2 F3 A3, the root an octave down. A bass under the chord.

**KEYS** (HOME, second page) says how the keys play the selected track. Each track keeps its own four:

| K1 | K2 | K3 | K4 |
| --- | --- | --- | --- |
| HARMONY (OFF, ON) | NOTES (SINGLE NOTE, CHORD) | LATCH (OFF, ON) | STACK (OFF, ON) |

- **HARMONY:** ON, the keys follow HARMONY: in the scale, and chords if NOTES says so. OFF, each key plays its own
  note, chromatic.
- **NOTES:** SINGLE NOTE, one note a key; CHORD, the chord CHORD builds on it. CHORD needs HARMONY ON: with HARMONY OFF
  it stays in slate, and turning NOTES to CHORD turns HARMONY ON too. CHORD can always be chosen; where the keys still
  play one note, it is in slate and says why under it: on GLINT with SEQUENCE ON, (NOT ON SEQ); on the bass, which plays one
  note at a time, (ARP ONLY), its chords heard only through its arpeggio; on the LEAD in MONO, (POLY ONLY). The drone's turns, its sequence on or off.
- **LATCH:** ON, a tap holds the note until you tap it again; OFF, it sounds while the key is down. Turned OFF, it lets
  that track's latched notes go at once, under a finger too, so it changes only on a second detent the same way within
  2 seconds (LATCH, TURN AGAIN smaller beside it). GLINT has none: its keys sound while down, and a key lets go what
  still rings; with ARP ON, the arpeggio's own LATCH (ARP II) holds them.
- **STACK:** ON, a new key or chord joins what is latched; OFF, it takes its place, keys pressed together staying
  together. Hold **SEQ** to turn it from any page; the SEQ and ARP
  pages say it at their foot, STACK ON (HOLD SEQ) in amber, or STACK OFF (HOLD SEQ).

A choice that doesn't apply stays where it is, in slate. The strip above draws an octave of keys as a key plays now:
the scale's dots with HARMONY ON, a chord's notes with CHORD, a solid outline for LATCH, a dotted one for HOLD, the word
beside it, and under the word NOTES or CHORDS while STACK is ON.

![KEYS on the DRONE: HARMONY ON, NOTES CHORD, LATCH ON, STACK OFF; the strip, a chord lit on its keys, the outline solid](img/screen-keys.png "HOME, twice")

![KEYS on GLINT: HARMONY OFF, CHORD in slate, no LATCH; the strip without the scale's dots, its outline dotted, HOLD beside it](img/screen-keys-glint-hold.png "HOME, twice, on GLINT")

![KEYS on MIDI: HARMONY ON, NOTES CHORD, CHORD · MIDI in the header; the strip with HOLD and a chord's three notes lit in violet](img/screen-keys-midi.png "HOME, twice, on MIDI")

At first, and on NEW SHARD:

| Track | HARMONY | NOTES | LATCH | STACK | Plays |
| --- | --- | --- | --- | --- | --- |
| DRONE | ON | CHORD | ON | OFF | SEQUENCE OFF |
| GLINT | ON | SINGLE NOTE | none | OFF | ARP ON |
| BASS | ON | SINGLE NOTE | ON | OFF | SEQUENCE OFF |
| MIDI | OFF | SINGLE NOTE | none | none | SEQUENCE OFF |
| LEAD | OFF | SINGLE NOTE | none | none | no ARP, no SEQ |

KEYS are the FM-1's, not a scene's: kept with the settings through power-off, and a scene you load leaves them as
they are. Only NEW SHARD puts them back to these. ARP and SEQUENCE are the scene's. MIDI and the LEAD have only HARMONY and NOTES.
Notes coming in over MIDI on the drones' channel take only the drone's HARMONY and NOTES (section 12). LATCH takes over from the KEY MODE of earlier FRASILs: its LATCH or HOLD becomes
the drone's and the bass's LATCH.

The LEAD has HARMONY and NOTES too, its keys sounding only while held (section 8).

**Hold SEL alone, then let go:** NOTES of the selected track flips, SINGLE NOTE to CHORD or back (to CHORD turns
HARMONY ON too), and the header says NOTES CHORD or NOTES SINGLE NOTE. It works on the DRONE, GLINT, BASS, MIDI and the
LEAD, on the FM-1 only (the SMK-37's FADER BANK flips NOTES there). It counts only if SEL was held alone: SEL with a key
is still one note, SEL with a K turned is still LFO AMOUNT, and then nothing flips. A short tap of SEL opens HARMONY, as
before. It does nothing in SAVE's flow or on SCENES.

**TRACKS LINK** (HOME, fifth page): tracks that follow the drone or the bass. **FOLLOW** (K1) is the track they
follow, DRONE or BASS. K2 to K4 are the three others, DRONE or BASS, then GLINT and MIDI, each NO LINK or **LINKED**.
Turning a track LINKED moves nothing: the followed track's note at that moment is its starting point (after
power-on, the first note the followed track plays). From then on, the track moves by as many steps of SCALE as the
followed note moves from there, so it stays in the key, as TRANSPOSE does. In C MINOR, BASS followed, the bass on C
when DRONE is LINKED: the bass to F, three steps up, and a C chord on the drones sounds F A♭ C. Each track LINKED has
its own starting point: linking or unlinking one moves no other. The drone's note is its chord's root (a single note,
its sequence step's lowest).

What moves: the drones' chord (struck again where it goes), the bass (gliding there, as GLIDE says), GLINT's notes
(its keys, its arpeggio, its sequence) and the MIDI track's; NOTES OUT sends GLINT's and the bass's as they sound.
The LEAD never moves. GLINT's and MIDI's notes already sounding end where they are; the next ones move. The followed
track's notes let go, the others stay where they went. A take records the notes as played. A track turned back to NO
LINK plays as played.

Turning FOLLOW moves nothing and keeps each LINKED: their starting point becomes the newly followed track's note,
and the track now followed is not moved while it leads. TRACKS LINK is the FM-1's, as KEYS are: kept through
power-off, in no scene, and SAVE doesn't light. Loading a scene or NEW SHARD sets new starting points: the scene's
first followed note. Scenes, the River's shards and older streams play as before.

![TRACKS LINK: FOLLOW DRONE, BASS LINKED, GLINT LINKED, MIDI NO LINK; the drones and the bass in the river above](img/screen-link.png "HOME, five times")

---

## 6. GLINT

Turn **SELECT** to GLINT: the keys play GLINT, the header turns ice blue. Each note is an icy FM bell in the scale,
OCTAVE octaves up (two by default, from +0 to +3). Pressing a key makes it louder (up to +8 dB) and makes it ring
longer. At first a key plays its note through the arpeggiator (KEYS' SINGLE NOTE, ARP ON); KEYS' CHORD makes it a chord. With ARP OFF, a key
sounds while it is down, then rings out on its own (section 5).

**VIBRATO** (GLINT II, K3): once your finger has pressed in, wiggling it bends the glint's pitch, both ways around
its note, like a string player's finger. A steady press stays in tune. Up to 25 cents at 100; about 10 at its
default; OFF at 0. **AUTO VIB** (GLINT II, K4) is a vibrato of its own on every glint, whatever plays it: some five
times a second, coming in as the note settles, up to 50 cents at 100. OFF at 0, its default.

![GLINT notes shining above the river](img/screen-glints.png "SELECT on GLINT, then a few keys")

**Its pages.** GLINT selected, **EDIT** opens its sound, three pages; **ENV** its envelope; **ARP** its arpeggiator;
**SEQ** its sequencer.

| Button | Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| EDIT | GLINT I | PRESET | LEVEL | BRIGHT (FM index) | RATIO (×0.5 to ×13.6) |
| EDIT | GLINT II | OCTAVE (+0 to +3: every glint) | PING (strike or ring) | VIBRATO (OFF, the wiggle's depth) | AUTO VIB |
| EDIT | GLINT DELAY | TIME (1/32 to 1/2, triplet and dotted; always ping-pong) | FEEDBACK | MIX | SPACE (GLINT's reverb send) |
| ENV | GLINT ADSR | ATTACK (2 ms to 1.5 s; with OCT− held, its SHAPE: CURVE or LINE) | DECAY (80 ms to 6 s) | SUSTAIN (0 to 100 %, the level held) | RELEASE (20 ms to 6 s) |
| ARP | GLINT ARP | ARP (OFF, ON) | MODE (UP, DOWN, UPDOWN, RANDOM, DRIFT) | RATE (1/1 to 1/32, triplets) | RANGE (1 to 3 octaves) |
| ARP | GLINT ARP II (ARP ON) | CHANCE | LATCH (OFF, ON) | | |
| SEQ | GLINT SEQ | SEQUENCE (OFF, ON) | SEQ LENGTH (1 to 32 steps) | RATE (the arpeggiator's) | GATE (a note's length) |
| SEQ | GLINT SEQ II (SEQUENCE ON) | STEP (1 to SEQ LENGTH) | NOTE (REST, a note, TIE) | LENGTH (the note's, in steps) | ACCENT (OFF, ON) |
| SEQ | GLINT SEQ II, recording LIVE | SEQ LENGTH | RATE | UNDO TAKE (turn twice) | |
| SEQ | GLINT SEQ III (SEQUENCE ON) | CHANCE (the arpeggiator's) | TRANSPOSE (−14 to +14 steps of the scale) | UNDO TAKE (turn twice) | |

With GLINT selected, ALGORITHM (C) turns BRIGHT and PRESETS (B) its PRESET, on any page.

![GLINT I: the SINE preset](img/screen-glint-params.png "SELECT on GLINT, then EDIT")

**Presets:** ICE, BELL, BLIP, GLASS, CHIME, DROP, FROST, CELESTA, SINE (the default), KALIMBA, MARIMBA, MUSIC BOX,
VIBES, HARP, PIPE, BOWED, six leads: WARM LEAD, BRASS, SQUARE, SUB LEAD, STRINGS, REED, and PIANO, a lofi upright
piano: the hammer's brightness falls fast, a long dark ring. A preset sets GLINT's sound, its RELEASE too (all but
VIBRATO, AUTO VIB and the delay's TIME, FEEDBACK and MIX). Turn RATIO, BRIGHT and the rest from there. Your own GLINT
presets come after these (section 11).

**The envelope** (GLINT ADSR, in its usual order): ATTACK, how long a glint takes to rise; DECAY, how long it then
takes to die away to silence, or, while its key is down, to SUSTAIN's level; SUSTAIN, the level it holds while the
key is down; RELEASE, how long it rings on once its key is let go (600 ms by default). Scenes and shards from
before RELEASE come with one that matches what their DECAY did then (DECAY's time up to 0.6 s, else half of it, 0.6 s
at least): they sound as they did.

**SUSTAIN** (GLINT ADSR, K3) turns a bell into a lead. At 0 a glint fades out over DECAY, even while you hold its key.
Turned up, it settles at that level for as long as the key is down, then rings out over RELEASE when you let go.
DECAY is then how long it takes to settle, and PING (GLINT II) the brightness at the start, as a filter's sweep would
be. The leads use it, with RATIO at ×1 (all the harmonics, as a saw has), ×2 (the odd ones, hollow, as a square) or
×0.5 (an octave under).

On GLINT ADSR the river gives way to the envelope: ATTACK up to the top, DECAY down to SUSTAIN's level, SUSTAIN's
plateau, RELEASE down to nothing, each part as wide as its knob is turned (the plateau takes what is left), its time
across it, A D S R under it. The part whose knob you turn is lit. Each glint sounding, up to four, is a little ice-blue
glint riding the curve: it waits at the end of the plateau while its key is held, then goes down RELEASE once let go.

**ATTACK SHAPE.** An ATTACK rises in a curve: quickly at first, easing into the top. Hold **OCT−** and turn K1 on an
ENV page (DRONE SHAPE, GLINT ADSR, BASS ADSR, LEAD ADSR, LEAD FILTER): right, LINE, a straight rise at an even pace,
as a classic synth's; left, CURVE again. K1 shows ATTACK SHAPE while OCT− is held, and the drawing's ATTACK turns
straight; the drone's page draws its envelope too (ATTACK, held, RELEASE). The page's foot says it: SHAPE: HOLD OCT−
AND K1. Each envelope has its own. Not in the scenes: back on CURVE at every power-on.

![GLINT ADSR: WARM LEAD's envelope, a glint just struck at its top, two let go on its RELEASE](img/screen-glint-adsr.png "SELECT on GLINT, then ENV")

**OCTAVE** (GLINT II, K1) is GLINT's own: it moves every glint GLINT plays, a key's, a MIDI note's, the arpeggio's,
the sequence's. Turned, it moves the glints sounding at once, without striking them again. The arpeggio and the
sequence keep their notes without it, and play them with it.

**ARP and SEQ: ON or OFF.** ARP and SEQ each open on their ON/OFF (K1). OFF, that page is all there is: only its
ON/OFF, the other cells empty, no dots under the title; ARP or SEQ again stays there. Turned ON, its other pages
appear, and the track's other one turns OFF: GLINT plays its keys through the arpeggiator, or from its sequence, never
both. The header says so for a moment (ARP ON · SEQ OFF). Both OFF, the keys play GLINT as KEYS says. The page on screen
stays where it is as the other one turns off. A scene keeps which one is on.

![GLINT ARP with ARP OFF: its ON/OFF alone, the strip's bars dotted](img/screen-arp-off.png "SELECT on GLINT, ARP")

**The arpeggiator** (ARP ON) plays the notes of the held GLINT keys one at a time, at RATE, over RANGE octaves. CHANCE (GLINT ARP
II) decides whether each step plays. It follows MIDI clock when one comes in, and TEMPO (GLOBAL, K1) otherwise. It
stays on the grid: a new chord, an added or a lifted note waits for the next point of **ARP SNAP** (GLOBAL, K4: 1/4 at
first, the next beat) and starts the pattern there from its lowest note; the old one plays on until then. Keys a little
apart are one chord, and a chord up to 80 ms late lands on the point it just missed. ARP SNAP OFF: the next RATE step.
The bass's arpeggio does the same. MIDI Start resets the grid.

**Latch:** hold **ARP**, or turn LATCH (GLINT ARP II, K2). With LATCH on (the default), the arpeggio keeps playing
after you lift your hands, even with another track selected. A new hand replaces the chord (with KEYS' STACK ON, it joins it). Hold ARP again to turn it
off. Turned on, LATCH turns ARP ON too, and the sequence OFF if it was on (a sequence playing stops; the header says
ARP LATCH, ON, ARP ON); turned off, it leaves ARP as it is. Tap **PLAY** and the arpeggio waits, its notes kept (ARPEGGIO ·
WAITING); tap it again and it goes on from the top, the beat beginning there. Hold PLAY to let it go with everything
else.

![GLINT ARP: ARP ON, MODE UPDOWN, RATE 1/8, RANGE 2 OCT](img/screen-glint-arp.png "SELECT on GLINT, ARP, ARP ON")

**The sequencer** (SEQUENCE ON, or tap REC: below). In place of the arpeggio, a 32-step sequence plays GLINT, on the
same grid: RATE, MIDI clock or TEMPO, CHANCE for each step (the arpeggiator's RATE and CHANCE, on GLINT SEQ and SEQ
III too). It plays on without end while it is on. **PLAY** stops it, and starts it again from its first step, at once,
the beat beginning there, with the other tracks' sequences. MIDI Start starts it from the top too.

- **STEP** (GLINT SEQ II, K1) is the step the other three show and change: its **NOTE** (as it sounds, OCTAVE on it;
  REST all the way down, TIE all the way up, the last note held on through it), the note's **LENGTH** in steps (its
  step and the TIEs after it; turned, it writes them, to SEQ LENGTH's end; – on a step with no note) and its
  **ACCENT**.
- **GATE** (GLINT SEQ, K4) is how long each note sounds, from a twentieth of its step to all of it. A TIE holds a note
  on, legato; with SUSTAIN up, GLINT's leads then sing through.
- **CLEAR:** hold **OCT−** and press **REC**, on any of GLINT's SEQ pages: every step a rest (SEQUENCE CLEARED; on an
  empty one, SEQUENCE EMPTY, and nothing changes). The octave doesn't move, and REC starts nothing. The corner of the
  header says it on every SEQ page: CLEAR [OCT−] + [REC].
- **UNDO TAKE** (GLINT SEQ III): turned twice: the sequence as it was before the last take or CLEAR. Again: back to
  the one after.
- **RECORD OFF, the sequence stopped, or on GLINT SEQ's pages:** the keys play GLINT as KEYS says, to try a line before
  you record it. The sequence goes on as it was, TRANSPOSE and the steps untouched.
- **RECORD OFF, the sequence playing, on any other page:** the keys transpose it. A key moves it from its first note to
  that key's, along the scale, so it stays in the key. TRANSPOSE shows how far, and turns it back. The sequence also
  starts again from its first step, on the nearest beat of the grid (MIDI clock or TEMPO): a key in the first half of a
  beat, from the beat just gone, transposed at once (it catches up: the step it would be on now sounds now); in the
  second half, it goes on as it was until the next beat, then starts from its first step there, transposed from then.
  A sequence with no note in the steps it plays has nothing to transpose: the keys play GLINT.

**Recording.** **REC** records into the selected track's sequence, GLINT's, the bass's or the drone's, from any page.
It takes you straight in: that track's SEQUENCE ON (its ARP OFF), its SEQ II on screen, RECORD on LIVE. REC again:
STEP. Once more: OFF, and the page stays. A take lives on the track's SEQ and ARP pages: leave them, stop the
sequences with PLAY, or hold PLAY, and RECORD is OFF. Each take keeps the sequence as it was before it, for UNDO TAKE;
a take that wrote nothing leaves the track as it found it. To record over nothing, CLEAR first, then REC.

- **COUNT-IN.** With no sequence and no arpeggio running (a latched drone doesn't count, nor a sequence with no
  notes), REC on LIVE counts you in for a bar: the title says COUNT-IN and the beat (COUNT-IN · 2), REC flashes on the
  four counts, then every sequence that is on starts with the take, from its first step. A note in the count's last
  half beat goes into the first step. While a sequence plays, LIVE records at once, over what is there (overdub), and
  the track's sequence joins the one playing where it is, in time with it. COUNT-IN (GLO › RECORD, K2) OFF: no count,
  the take starts at once.
- **LIVE:** play while it runs. Each note sounds and goes into the step nearest the playhead, as it sounds (TRANSPOSE
  taken back off it, so it plays as you played it). SEQ II is no step editor then: K1 SEQ LENGTH, K2 RATE, K3 UNDO
  TAKE (K4, on the DRONE, STACK). The title says GLINT LIVE.
- **STEP:** SEQ II's steps, as ever. A GLINT key (or a note on GLINT's MIDI channel) writes its note on STEP, a step
  long; STEP stays where it is: K1 moves it, never the keys. A hard strike writes an accent. K2 changes the step's NOTE,
  K3 its LENGTH, K4 its ACCENT. The metronome is silent and REC stays lit. The title says GLINT STEP.
- While a recording runs, the keys play that track and SELECT waits (RECORDING, REC: OFF smaller beside it).

![GLINT LIVE: SEQ II while it records, SEQ LENGTH 16, RATE 1/8, UNDO TAKE; the strip ruled, the column playing lit; STACK OFF (HOLD SEQ) at the foot](img/screen-seq-live.png "REC, GLINT's sequence playing")

![COUNT-IN · 2 as the title, CLEAR [OCT−] + [REC] beside it, over DRONE SEQ II on LIVE: SEQ LENGTH 4, RATE 1 BAR, UNDO TAKE, STACK ON; three steps of chords](img/screen-count-in.png "REC, from silence")

**The metronome** (GLO › RECORD, K1): **REC**, it ticks while you record LIVE and through the count-in; **ALWAYS**,
on every beat, recording or not; **OFF**, never. Hold REC 0.8 s to turn it off, or back to the last value it had on. It
counts the sequence's own beats from its first step: a tick each beat, the higher one as the sequence comes round to
its first step. A sequence that is not a whole number of beats long starts its beats again from its first step each
time round (SEQ LENGTH 5 at 1/16, a beat and a quarter: the high tick, a tick a beat later, the high one again a
quarter beat after). REC flashes on the same beats, twice as quick as OCT. Both settings are kept with the settings,
not the scenes.

The screen draws the sequence as a line of time, SEQ LENGTH's steps alone, as wide as the next block of four (5 to 8
steps take a step as wide): each note a line at its note's height, a mark where it starts (taller with an accent), on
through its TIEs, the water under it down to the bed; a rest, nothing. STEP stops at SEQ LENGTH. The note playing is
bright, a line of light going along; the step on STEP has an amber line under it (none on LIVE). While RECORD is on, the
strip is ruled, faintly: a line each whole tone, so a note sits on a line or between two (fewer lines when the notes
span more than the strip has room for, the Cs a touch brighter), and a column each step. The column being recorded
into is lit in ice: on STEP, the one the next key writes; on LIVE, the one playing. RECORD OFF, the rules go. The keys
light the note playing. Each scene keeps its own sequence.

![GLINT SEQ II: STEP 1, NOTE D4, LENGTH 1 STEP, ACCENT ON; over it sixteen steps, the playhead going along; CLEAR [OCT−] + [REC] in the header, STACK OFF (HOLD SEQ) at the foot](img/screen-glint-seq.png "SELECT on GLINT, SEQ, SEQUENCE ON, then SEQ")

**The delay** is GLINT's alone. TIME runs from 1/32 to 1/2, with triplets and dotted values (twelve), always
ping-pong; a scene from before keeps its time, a mono one becomes ping-pong. Its time follows MIDI clock, or TEMPO.
Its echoes go into the cloud with GLINT: SPACE, on the same page, is how much.

---

## 7. BASS

Turn **SELECT** to BASS: the keys play BASS, the header turns orange. One note at a time, deep and
steady: one of eight MODELs, DRIVE into a soft clip, through a resonant low-pass. Only its SPACE goes into the reverb.

**Models:** SINE (pure), TRIANGLE (soft, a little hollow), SQUARE (hollow, woody), SAW (bright, buzzing), REESE (two
saws ten cents apart, beating slowly), SUB (the sine and its octave below), ORGAN (three drawbars: the note, its
octave and its twelfth), FM (a sine modulating itself: round, growling). Turning MODEL while the bass sounds crosses
over in a few milliseconds, without a click. PRESETS (B) turns MODEL, on any page; your own bass presets come after
the eight (section 11).

![The bass under three drones: a slow swell across the river, D2 on the right](img/screen-bass.png "SELECT on BASS, then a key")

| Gesture | What happens |
| --- | --- |
| **Tap a key** | the bass holds that note: the key's note in the scale, OCTAVE octaves down. It rises over ATTACK, then settles over DECAY to SUSTAIN |
| **Tap another key** | the bass glides to its note (GLIDE), without a gap: it rises to the top again from where it is (with SUSTAIN at 100 %, it simply goes on); with PULSE on, PULSE strikes it on its next division (below) |
| **Tap the bass's key** | it lets go, over RELEASE |
| **Hold its key and press** | louder, and its filter opens. Let go: it stays |
| **Hold SEL, tap a key** | as a tap: the bass has one voice, so the note takes the place of what it holds (with ARP ON, it joins the arpeggio's notes) |

With KEYS' LATCH OFF (section 5), the bass sounds while its key is down. Holding PLAY lets it go with everything
else. It stays when you select another track.

**Its pages.** BASS selected, **EDIT** opens its sound, three pages; **ENV** its envelope; **ARP** its arpeggiator;
**SEQ** its sequencer.

| Button | Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| EDIT | BASS I | MODEL (SINE, TRIANGLE, SQUARE, SAW, REESE, SUB, ORGAN, FM) | LEVEL | FILTER (40 Hz to 5 kHz) | RESONANCE (Q 0.5 to 6) |
| EDIT | BASS II | OCTAVE (−2, −1, 0: every note the bass plays) | GLIDE (OFF to 2 s) | PULSE (OFF, 1/8 BEAT to 4 BEATS) | SPACE (the bass's reverb send) |
| EDIT | BASS TONE | DRIVE (clean to soft-clipped) | WEIGHT | PUNCH | BITE |
| ENV | BASS ADSR | ATTACK (5 ms to 5 s; with OCT− held, its SHAPE) | DECAY (10 ms to 10 s) | SUSTAIN (0 to 100 %) | RELEASE (30 ms to 15 s) |
| ARP | BASS ARP | ARP (OFF, ON) | MODE (UP, DOWN, UPDOWN, RANDOM, DRIFT) | RATE (the sequence's) | RANGE (1 to 3 octaves) |
| ARP | BASS ARP II (ARP ON) | CHANCE | LATCH (OFF, ON) | | |
| SEQ | BASS SEQ | SEQUENCE (OFF, ON) | SEQ LENGTH (1 to 32 steps) | RATE (1/16 to 16 BARS) | GATE |
| SEQ | BASS SEQ II (SEQUENCE ON) | STEP (1 to SEQ LENGTH) | NOTE (CUT, a note, HOLD) | LENGTH (the note's, in steps) | ACCENT (OFF, ON) |
| SEQ | BASS SEQ II, recording LIVE | SEQ LENGTH | RATE | UNDO TAKE (turn twice) | |
| SEQ | BASS SEQ III (SEQUENCE ON) | CHANCE | TRANSPOSE (−14 to +14 steps of the scale) | UNDO TAKE (turn twice) | |

With BASS selected, ALGORITHM (C) turns FILTER, on any page.

![BASS I: MODEL SUB, LEVEL 71, FILTER 146 HZ, RESONANCE 8](img/screen-bass-page.png "SELECT on BASS, then EDIT")

**BASS TONE** keeps the bass in its place in the mix. At 0, each leaves the bass as it is. **DRIVE** pushes it into a
soft clip. **WEIGHT** adds a sine an octave under the note (at the note itself when that is too low to hear), into a
soft clip whose harmonics carry it on a small speaker. **PUNCH** opens the filter and lifts the level as each note is
struck, falling back within some 50 ms. **BITE** adds an edge, the wave clipped hard through a band of 700 Hz to 3 kHz:
what cuts through the drones.

**The envelope** (BASS ADSR, in its usual order): ATTACK, how long a note takes to rise to the top; DECAY, how long
it then takes, while the note is held, to come down to SUSTAIN's level; SUSTAIN, the level it holds while the note is
held; RELEASE, how long it fades once let go. Each note played rises from where the bass is, over ATTACK, then decays
again. At SUSTAIN 100 %, as it starts, DECAY does nothing: there is nothing to come down to, and the bass holds, as it
always has. Lower SUSTAIN to hear DECAY; at 0 % a held note fades to silence over DECAY.

On BASS ADSR the river gives way to the envelope: ATTACK up to the top, DECAY down to SUSTAIN's level, SUSTAIN's
plateau, RELEASE down to nothing, each part as wide as its knob is turned (the plateau takes what is left), its time
across it, A D S R under it. The part whose knob you turn is lit. The bass's note is a little glint of lamp light
riding the curve: it waits at the end of the plateau while the note is held, then goes down RELEASE once let go.

![BASS ADSR: the envelope, the held note's glint waiting at the end of the SUSTAIN plateau](img/screen-bass-adsr.png "SELECT on BASS, then ENV")

**PULSE** (BASS II, K3) makes the held note pulse on the grid (MIDI clock, else TEMPO, from the beat): OFF, 1/8 BEAT,
1/4 BEAT, 1/2 BEAT, 1 BEAT, 2 BEATS or 4 BEATS. On each, the note is let go for a moment and played again: it fades
over RELEASE through a short gap, then rises over ATTACK and settles over DECAY to SUSTAIN once more, the same note at
the same velocity, without gliding; pressing into it carries on. The gap is a quarter of the division, 8 ms at least
and 60 ms at most: at 120 BPM, 16 ms on 1/8 BEAT, 31 ms on 1/4 BEAT, 60 ms from 1/2 BEAT on. A short RELEASE and a low
SUSTAIN make a hard, gated pulse; a long RELEASE, a gentle swell on each beat. It pulses whatever plays the bass: a
key, a latched note, MIDI, the arpeggio or the sequence, inside its NOTEs only: never in a CUT, and a step that
begins with a NOTE is that division's attack itself.

PULSE keeps the beat. While the bass sounds, a note changed by hand (a key, a MIDI note) is not struck off the grid:
the bass goes to it (gliding, as GLIDE says) and PULSE strikes it on its next division. From silence, a key strikes
at once.

**OCTAVE** (BASS II, K1) is the bass's own: it moves every note the bass plays, a key's, a MIDI note's, the
arpeggio's, the sequence's (C1 the lowest). Turned, it moves the note sounding at once, gliding as GLIDE says.

A pure sine this low barely reaches the FM-1's small speaker: DRIVE, WEIGHT or a richer MODEL gives it the harmonics
that let you hear it there. In headphones or a mixer, SINE with DRIVE at 0 is a clean sub.

**The arpeggiator** (ARP ON) plays the held bass keys one at a time, on the bass's RATE, over RANGE octaves, as
GLINT's does (section 6), its CHANCE and LATCH its own. ARP and SEQ: one or the other, as on GLINT.

**The sequencer** (SEQUENCE ON, or REC with BASS selected). Up to 32 steps play the bass one after the other, all as
long as **RATE**: 1/16, 1/8, 1/4 (a beat), 1/2, 1 BAR, 2 BARS, 4 BARS, 8 BARS or 16 BARS (the arpeggio's too), on the
same grid as the others: MIDI clock when one comes in, else TEMPO. Each step is a **NOTE**, a **CUT** or a **HOLD**. As
a step begins, a NOTE plays its note (gliding from the last, as GLIDE says), a CUT stops the bass (it fades over
RELEASE), a HOLD changes nothing: a note lasts until the next NOTE or CUT, or as far into its last step as **GATE**
says (at 100 %, on to the next NOTE or CUT). **LENGTH** (BASS SEQ II, K3) is the note on STEP's: its step and the
HOLDs after it, written as you turn it. An **ACCENT** strikes the note at full velocity, pressed in: brighter and
louder. **SEQ LENGTH** is how many of the 32 play.

The steps keep their notes as the keys play them, without OCTAVE (BASS II): turning OCTAVE moves the whole sequence.
Two NOTEs of the same pitch in a row are one note held on (with SUSTAIN under 100 %, the second rises to the top
again): a CUT between them makes two.

PLAY starts and stops it with the other tracks' sequences (section 4). Turned on, the sequence starts on the grid's
next step; MIDI Start starts it from its first step. Hold PLAY: RELEASE ALL stops it with everything else; hold it
again, RESTORE starts it again from its first step. Both start the beat there too.

- **RECORD OFF, the sequence stopped, or on BASS SEQ's pages:** the keys play the bass as KEYS says, to try a line.
  Over a sequence running, a key sounds while it is down, latching nothing, the steps silent under it.
- **RECORD OFF, the sequence playing, on any other page:** the keys transpose it. A key moves it from its first NOTE
  to that key's, along the scale. TRANSPOSE (BASS SEQ III, K2) shows how far, and turns it back. The keys sound
  nothing themselves. A sequence with no NOTE in its SEQ LENGTH has nothing to transpose: the keys play the bass, as
  with SEQUENCE OFF, and its CUTs leave it sounding.
- **RECORD on STEP** (REC twice): a key (or a note on BASS's MIDI channel) writes its note on STEP, a step long; it
  sounds while the key is down. K3 (LENGTH) then draws it out, its HOLDs after it. STEP stays where it is: K1 moves it.
  K2 changes the note on STEP (as the bass plays it, OCTAVE on it; CUT all the way down, HOLD all the way up).
- **RECORD on LIVE** (REC): play while it runs: a take, counted in as GLINT's (section 6, Recording); BASS SEQ II
  shows SEQ LENGTH, RATE and UNDO TAKE. Each note sounds
  as you play it and goes in as you played it, its start and its length to the step (a step at least), over what was
  there: a NOTE, then HOLDs as long as you held it. The loop keeps its SEQ LENGTH. A key pressed while another is down
  ends that one where it begins (legato); let go, the one still down takes over. While a key is down the sequence's
  own steps under it are silent, the bass playing one note at a time: what you hear is what the loop will hold.
- **CLEAR:** hold OCT− and press REC, on BASS's SEQ pages: every step a CUT (BASS SEQUENCE CLEARED), as GLINT's.
- **UNDO TAKE:** turned twice: the sequence as it was before the last take or CLEAR. Again: back to the one after.

The screen draws the sequence as a line of time, SEQ LENGTH's steps alone, as GLINT's: each NOTE a line at its note's
height, on through its HOLDs, the water under it down to the bed, as the bass's in the river; a CUT, nothing. The note
playing is bright, the playhead a line of lamp light going along; the step on STEP has a lamp line under it (none on
LIVE). While RECORD is on, the strip is ruled, faintly: a line each whole tone (fewer when the notes span more),
a column each step; the column being recorded into is lit in lamp: on STEP, the one the next key writes, on LIVE, the
one playing. On LIVE, the note you hold is drawn bright as you hold it, from where you pressed it to the playhead; let
go, it is written in. With SEQUENCE OFF, it is all slate. The keys light the note playing.

![BASS SEQ II: STEP 6, NOTE HOLD, LENGTH 2 STEPS, ACCENT OFF; over it a line of notes and HOLDs, a CUT in the middle, the playhead after it; CLEAR [OCT−] + [REC] in the header](img/screen-bass-seq.png "SELECT on BASS, SEQ, SEQUENCE ON, then SEQ")

Each scene keeps its own bass sequence: its notes, its RATE, SEQ LENGTH, GATE and TRANSPOSE, and whether ARP or SEQ is
on. A scene loaded plays its own, or none, from its first step. While SEQUENCE is on, notes on BASS's MIDI channel go
into the sequencer as the keys do.

---

## 8. LEAD

Turn **SELECT** one step past BASS, to LEAD: the keys play the LEAD, the header turns rose. The LEAD is a warm voice
for melodies, over everything. It has two oscillators, a soft drive, a low-pass filter with its own envelope, and its
own delay. Its SPACE sends it into the cloud.

![The play page with the LEAD selected: the header rose, LEAD at its right; TRACK LEAD, its PRESET and its FILTER at the bottom](img/screen-lead.png "SELECT on LEAD")

| Gesture | What happens |
| --- | --- |
| **Hold a key** | its note sounds while the key is down. Nothing latches |
| **Let it go** | the note fades over RELEASE |
| **Tap harder** | louder, and the filter opens more |
| **Hold a key and press** | louder and brighter while you press |

KEYS (HOME, second page) gives the LEAD two settings: K1 HARMONY, K2 NOTES; K3 and K4 stay empty. HARMONY OFF and
NOTES SINGLE NOTE, the default: each key plays its own note, as played. HARMONY ON: the key's note follows the scale
(ROOT, SCALE). NOTES CHORD: each key plays the chord CHORD builds on it (CHORD and VOICING of HARMONY). NOTES to CHORD
with HARMONY OFF turns HARMONY ON too. Chords play only in POLY (LEAD III, K1 MODE): in MONO the keys still play one
note, and CHORD shows in slate with (POLY ONLY) under it. While the LEAD plays chords, the header says CHORD · LEAD.
Hold SEL and tap a key: one note, whatever NOTES says. Its KEYS are kept with the FM-1's settings, not a scene's; NEW
SHARD puts them back to OFF and SINGLE NOTE. Perform LIVE and streams get every note of a chord.

![KEYS on the LEAD: HARMONY ON, NOTES CHORD, CHORD · LEAD in the header](img/screen-keys-lead.png "HOME, twice, on LEAD")

The LEAD has no arpeggio and no sequence: **ARP** and **SEQ**
open a page that says NOT AVAILABLE FOR LEAD, and **REC** says NOT FOR LEAD. Holding ARP or SEQ does nothing.

**MONO and POLY.** MODE (LEAD III, K1) sets how notes play together.

- **MONO:** one note at a time. A key pressed while another is down glides there (GLIDE): the note is not struck
  again. Let it go, and the LEAD goes back to the key still down. Let the last one go: the note fades over RELEASE.
- **POLY:** each key plays its own voice, struck and let go with its key, so you can play chords. When every voice is
  busy, the quietest note that is fading out gives way to the new one. Each voice glides from its last note, as GLIDE
  says (OFF: none).

Changing MODE stops the notes that are playing.

**Its pages.** LEAD selected, **EDIT** opens its sound, four pages; **ENV** its two envelopes.

| Button | Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| EDIT | LEAD I | PRESET | WAVE (SAW, SQUARE, PULSE, WHISTLE) | FILTER (60 Hz to 12 kHz) | RESONANCE |
| EDIT | LEAD II | GLIDE (OFF to 2 s) | FILTER ENV (how far the filter's envelope opens it, up to 5 octaves) | VIBRATO (OFF, its depth) | OCTAVE (−2 to +2: every note the LEAD plays) |
| EDIT | LEAD III | MODE (MONO, POLY) | DETUNE (the second oscillator, up to 25 cents higher) | BREATH (OFF, noise before the filter) | DRIVE (clean to soft-clipped) |
| EDIT | LEAD DELAY | TIME (1/32 to 1/2, triplet and dotted; always ping-pong) | FEEDBACK | MIX | SPACE (the LEAD's reverb send) |
| ENV | LEAD ADSR | ATTACK (5 ms to 5 s; with OCT− held, its SHAPE) | DECAY (10 ms to 10 s) | SUSTAIN (0 to 100 %) | RELEASE (30 ms to 15 s) |
| ENV | LEAD FILTER | F.ATTACK (with OCT− held, its SHAPE) | F.DECAY | F.SUSTAIN | F.RELEASE (the filter's envelope, with LEAD ADSR's times) |
| ARP, SEQ | LEAD ARP, LEAD SEQ | NOT AVAILABLE FOR LEAD | | | |

With the LEAD selected, ALGORITHM (C) turns FILTER and PRESETS (B) its PRESET, on any page. EDIT held: F♯ LEAD I, G♯
LEAD II then LEAD III, A♯ LEAD DELAY (section 4).

![LEAD II: GLIDE 112 MS, FILTER ENV 43, VIBRATO OFF, OCTAVE +1](img/screen-lead-ii.png "SELECT on LEAD, EDIT twice")

![LEAD III: MODE MONO, DETUNE 31, BREATH OFF, DRIVE 25](img/screen-lead-iii.png "SELECT on LEAD, EDIT three times")

**The sound.** WAVE turns a saw into a square, reached in the middle, then a thinner and thinner pulse. Past PULSE is
**WHISTLE**: a whistled tone with a little breath always in it (BREATH adds more). Each WHISTLE note slides up into
its pitch. DETUNE tunes the second oscillator a few cents over the first: a slow beating, then a chorus. BREATH adds
noise before the filter, on any WAVE. DRIVE pushes the sound into a soft clip; the level stays about the same. FILTER
follows the note, and a harder tap opens it more; RESONANCE gives it a peak. VIBRATO is a pitch wobble on every note,
deeper as you turn it up. OCTAVE moves every note the LEAD plays. Pressing into a held key makes it louder and
brighter.

**The envelopes.** LEAD ADSR shapes the level, as BASS ADSR does (section 7): ATTACK, DECAY to SUSTAIN's level while
the key is down, RELEASE once it is let go. LEAD FILTER (ENV again) is the filter's own envelope: F.ATTACK, F.DECAY,
F.SUSTAIN and F.RELEASE move FILTER up and back down, as far as FILTER ENV (LEAD II, K2) says. At 0, the filter stays
where FILTER sets it. Set the two the same, and the sound gets brighter as it gets louder. Both pages draw their curve
in place of the river, A D S R under it.

![LEAD ADSR: ATTACK 11 MS, DECAY 450 MS, SUSTAIN 71, RELEASE 347 MS; the envelope drawn in rose](img/screen-lead-adsr.png "SELECT on LEAD, then ENV")

![LEAD FILTER: the filter's own envelope, F.ATTACK to F.RELEASE](img/screen-lead-filter.png "SELECT on LEAD, ENV twice")

**The delay** is the LEAD's own, ping-pong, its first echo on the left. TIME is on the beat (MIDI clock, else TEMPO),
from 1/32 to 1/2, with triplets and dotted values. A time longer than half a second is halved, and stays on the beat.
Each echo is a little darker than the one before. FEEDBACK is how many come back, MIX how loud they are. **SPACE**
sends the LEAD into the cloud, its echoes too, whatever MIX says: MIX at 0 and SPACE up, the LEAD stays dry with the
cloud around it. CLOUD SEND's K4 is the same SPACE.

![LEAD DELAY: TIME 1/8T, FEEDBACK 40, MIX 31, SPACE 55](img/screen-lead-delay.png "SELECT on LEAD, EDIT four times")

**Presets.** PRESET (LEAD I, K1), or PRESETS (B) on any page, opens the name grid, as the other tracks' presets do
(section 3): you hear each as you stop on it, SEL keeps it, FX goes back. Some are MONO, some POLY. A preset sets
every LEAD setting but its level. Your own LEAD presets come after the factory ones: SAVE, WHAT LEAD PRESET
(section 11).

**The mix.** The LEAD's level is the MIXER's K4 (HOME's third page): 100 as it is, up to 127. The LEAD has no pan. It
plays over everything: PUMP and MASTER FILTER leave it alone, and so does LOFI's sound; SPEED still moves its
pitch, as it moves every voice's. SINK, MASTER EQ and MASTERING act on it.

**Scenes.** Each scene keeps its LEAD: its sound and its level. A scene stored before the LEAD, a factory scene and
NEW SHARD bring the LEAD's default sound.

**LFOs and MIDI.** The LEAD's settings are LFO targets, all but PRESET, MODE and OCTAVE, in rose, in three boxes:
LEAD, LEAD ENV and LEAD DELAY (section 10). MIDI notes play it on LEAD CH, OFF at first, and MIDI learn doesn't take
its settings (section 12).

---

## 9. DRONE SEQ

The drone has a sequence of its own: its chords, a step at a time. Each step holds the notes the drone plays there
(up to eight: a chord as HARMONY builds it, single notes stacked over it), a rest, or a tie. Select the DRONE and press
**SEQ**: DRONE SEQ, its ON/OFF first. The drone has no arpeggiator: **ARP** on the DRONE opens a page, DRONE ARP, that
only says NOT AVAILABLE FOR DRONE, and holding it does nothing.

![DRONE ARP: NOT AVAILABLE FOR DRONE, nothing else](img/screen-noarp.png "SELECT on DRONE, ARP")

| Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| DRONE SEQ | SEQUENCE (OFF, ON) | SEQ LENGTH (1 to 32 steps; 4 at first) | RATE (1/16 to 16 BARS; 1 BAR at first) | GATE |
| DRONE SEQ II (SEQUENCE ON) | STEP (1 to SEQ LENGTH) | NOTES (REST, its notes, TIE) | LENGTH (the chord's, in steps) | STACK (KEYS', OFF, ON) |
| DRONE SEQ II, recording LIVE | SEQ LENGTH | RATE | UNDO TAKE (turn twice) | STACK |
| DRONE SEQ III (SEQUENCE ON) | CHANCE | TRANSPOSE (−14 to +14 steps of the scale) | UNDO TAKE (turn twice) | |

As a step begins, its notes sound on the drone as a held chord does, every layer of it, each voice on its own
envelope (DRONE SHAPE's ATTACK and RELEASE). They are let go as the next step begins, or as far into the step as
GATE says (100 %, the default: all of it); a TIE holds them on. A note a latched chord holds already sounds once.
**NOTES** (DRONE SEQ II, K2) shows the step on STEP: REST, how many notes (3 NOTES), or TIE; turned, it makes it a
rest or a tie. **LENGTH** is the chord's: its step and the ties after it. RATE runs from 1/16 to 16 BARS, as the
bass's: the default, 1 BAR a step over SEQ LENGTH 4, is four bars round. **STACK** (K4) is KEYS' own for the drone,
at hand: it says whether a new hand replaces a step or joins it.

It plays on the beat with GLINT's and the bass's, from the top with them: PLAY, a scene loaded, MIDI Start. TRANSPOSE
moves it along the scale. CHANCE may leave a step out.

The strip draws a column a step, SEQ LENGTH's steps alone, each note a line at its height; a tie carries the step
before on. The step playing is lit, and on DRONE SEQ II the step on STEP has a line under it (none on LIVE).

![DRONE SEQ II: STEP 2, NOTES 8 NOTES, LENGTH 1 STEP, STACK ON; over it three steps of chords, the second underlined; STACK ON (HOLD SEQ) at the foot, in amber](img/screen-drone-seq-ii.png "SELECT on DRONE, SEQ, SEQUENCE ON, then SEQ")

**Recording.** With the DRONE selected, **REC** records into its sequence: LIVE, then STEP, then OFF, as GLINT's
(section 6): DRONE SEQ II on screen, SEQUENCE ON, counted in from silence.

- **LIVE:** what the drone's keys sound goes into the step under the playhead (the nearest at quicker RATEs), as it
  sounds (TRANSPOSE taken back off it): a key, a chord latched or tapped again, a note on the drones' MIDI channel.
  STACK OFF, your first hand on a step joins what an earlier take left there, another hand in the same turn takes its
  place, and once the loop comes round, a hand takes the whole step. STACK ON, every hand joins the step (none twice,
  eight notes at most). The keys latch as ever; RECORD OFF lets go of what the take latched.
- **STEP:** a chord held goes into STEP's step, sounding while its keys are down: nothing latches, so what you hear
  after is the sequence. STACK OFF, a new hand takes the step's place; STACK ON, it joins it. STEP stays: K1 moves it.
- **RECORD OFF:** the keys play chords over the sequence, as ever.

Each scene keeps its drone sequence.

---

## 10. The pages

Press a page's button again for its next page. A button opens its page when you let it go, because holding it may do
something else (section 4, the buttons). The dots under the page's name say where you are among them.

- **Whatever the track:** FX ×8 (×9 while MEDIA is on), SEL ×1, LFO ×8 (the three LFOs and their targets, MACROS,
  MACROS II), GLO ×9 (GLOBAL, MIDI, MIDI II, MASTERING, MASTER EQ, MASTER EQ II, ROUTING, SCREEN, RECORD), HOME ×8
  (SOUND, KEYS, MIXER, CLOUD SEND, TRACKS LINK, PERFORM, VISUALIZER, the logo), SAVE (section 11).
- **The selected track's:** EDIT (the DRONE ×9, GLINT ×3, BASS ×3, the LEAD ×4), ENV ×1 (the LEAD ×2), ARP (×1 while
  OFF, ×2 while ON; the DRONE and the LEAD none), SEQ (×1 while OFF, ×3 while ON; the LEAD none).

| Button | Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| HOME | SOUND | CHOIR | PARTIALS | BREATH | WARMTH (soft saturation) |
| HOME | KEYS | HARMONY (OFF, ON) | NOTES (SINGLE NOTE, CHORD) | LATCH (OFF, ON: two detents) | STACK (OFF, ON) |
| HOME | MIXER | DRONE | BASS | GLINT | LEAD (each 0 to 127, 100 as it is; with OCT− held, K1–K3 the PAN: L50 to C to R50; the LEAD has none; while the computer's audio comes back, a fifth: RETURN, on ALGORITHM) |
| HOME | CLOUD SEND | DRONE | GLINT | BASS | LEAD |
| HOME | TRACKS LINK | FOLLOW (DRONE, BASS) | BASS, or DRONE while BASS is followed (NO LINK, LINKED) | GLINT (NO LINK, LINKED) | MIDI (NO LINK, LINKED) |
| HOME | PERFORM | TRAILS (how long the light stays; 0 to 127, 64 as it comes) | SPIN (how fast the rings turn) | GLOW | SIZE |
| EDIT (DRONE) | DRONE TONE | PRESET (CUSTOM, the 36, yours) | TIMBRE (all three layers' brightness) | SPACE (the reverb's share) | BODY (100 %: as set; down: thinner) |
| EDIT (DRONE) | DRONE MOTION | MOTION (the drift's depth) | RATE (20 s to 0.5 s) | TIDE (a swell of the timbre) | PERIOD (5 min to 10 s) |
| EDIT (DRONE) | CHOIR | CHOIR (level) | DETUNE (0 to 40 cents) | FILTER (follows the note) | WARMTH |
| EDIT (DRONE) | CHOIR II | SHAPE (SAW, SQUARE in the middle, then narrower pulses) | INTERVAL (the centre saw: UNISON, −12, +7, +12) | RESONANCE (the filter's peak, Q 0.5 to 20) | TYPE (LOW, BAND, HIGH) |
| EDIT (DRONE) | CHOIR III | SOFT (the wave softened: 50 %, a square becomes a triangle; 100 %, near a sine) | | | |
| EDIT (DRONE) | PARTIALS | PARTIALS (level) | TILT (bright to dark) | ODD (odd harmonics) | STRETCH (toward a bell) |
| EDIT (DRONE) | PARTIALS II | EVOLVE (their levels wander, deeper and quicker) | BEAT (each one pulses at its own pace) | FORMANT (its place, H1 to H8) | PEAK (up to that harmonic alone) |
| EDIT (DRONE) | BREATH | BREATH (level) | RESONANCE (air to glass) | COLOR (harmonic, odd, bell) | SPREAD (the voices' width) |
| EDIT (DRONE) | BREATH II | GRAIN (a hiss to sparse grains) | PITCH (the resonators: −12, UNISON, +12, +19, +24) | TONE (the noise darker or brighter) | AIR (the noise itself, beside them) |
| EDIT (GLINT) | GLINT I, II, DELAY | section 6 | | | |
| EDIT (BASS) | BASS I, II, TONE | section 7 | | | |
| EDIT (LEAD) | LEAD I, II, III, DELAY | section 8 | | | |
| ENV (DRONE) | DRONE SHAPE | ATTACK (5 ms to 30 s; with OCT− held, its SHAPE: CURVE or LINE) | RELEASE (50 ms to 60 s) | PRESSURE (its effect) | VELOCITY |
| ENV (GLINT, BASS) | GLINT ADSR, BASS ADSR | ATTACK | DECAY | SUSTAIN | RELEASE |
| ENV (LEAD) | LEAD ADSR, LEAD FILTER | section 8 | | | |
| EDIT (MIDI) | MIDI OUT, MIDI CC, MIDI CC II | section 12 | | | |
| ARP (GLINT, BASS) | ARP, ARP II | ARP (OFF, ON) · CHANCE | MODE · LATCH | RATE | RANGE |
| SEQ | SEQ, SEQ II, SEQ III | SEQUENCE (OFF, ON) · STEP · CHANCE | SEQ LENGTH · NOTE · TRANSPOSE | RATE · LENGTH · UNDO TAKE | GATE · ACCENT (the DRONE: STACK) · – |
| SEQ | SEQ II, recording LIVE | SEQ LENGTH | RATE | UNDO TAKE | the DRONE: STACK |
| LFO | LFO 1, LFO 2, LFO 3 | SHAPE (SINE, TRIANGLE, SAW, RAMP, SQUARE, RANDOM, DRIFT) | RATE (200 s to 10 Hz, then 16 BARS to 1/16) | DEPTH (0: off) | POLARITY (BIPOLAR, UP, DOWN) |
| LFO | LFO 1, 2, 3 TARGETS | TARGET 1 | TARGET 2 | TARGET 3 | TARGET 4 (each OFF or a setting) |
| LFO | MACROS | MACRO 1 | MACRO 2 | MACRO 3 | MACRO 4 (each −100 to +100 %, 0 in the middle) |
| LFO | MACROS II | MACRO 5 | MACRO 6 | MACRO 7 | MACRO 8 |
| SEL | HARMONY | ROOT | SCALE | CHORD | VOICING |
| FX | GENERATIVE FX | SWELL (every voice swelled, held) | SPARKLE (glints by themselves) | BLUR (the drone into the cloud) | SINK (a low-pass on everything) |
| FX | CLOUD | SIZE | DECAY (0.4 s to 60 s) | TONE (how long the highs last) | FREEZE (OFF, ON) |
| FX | CLOUD II | DIFFUSION | MODULATION | PRE-DELAY (0 to 200 ms) | WIDTH (the tail's stereo width) |
| FX | CLOUD III | SHIMMER | INTERVAL (+12, +7, +5, +19, −12) | BRIGHT (the shimmer's brightness, 700 Hz to 8 kHz) | LEVEL (the cloud's, 0 to 127, 100 as it is; with OCT− held, its PAN) |
| FX | MASTER FILTER | TYPE (OFF, LOW PASS, HIGH PASS) | CUTOFF (20 Hz to 20 kHz) | RESONANCE | TRACKS (ALL, DRONE, GLINT, BASS, or two of them) |
| FX | LOFI TAPE | MEDIA (OFF, TAPE, VINYL, AM, PHONE) | SATURATION | WOBBLE (wow, flutter, hiccups; a record's wow; a radio's fading; a line's level drifting) | TRACKS (as MASTER FILTER's) |
| FX | LOFI TAPE II | SPEED (×0.25 to ×2.00) | TONE (dark to bright) | NOISE (hiss; crackle; static; line hiss) | DROPOUT |
| FX | PUMP | RATE (OFF, 4 BARS, 2 BARS, 1 BAR, 1/2, 1/4, 1/8) | DRONE (its depth) | BASS | GLINT |
| FX | PUMP II | RELEASE (10 to 100 % of the period) | ATTACK (1 to 300 ms) | OFFSET (0 to 100 % of the period) | |
| GLO | GLOBAL | TEMPO (30 to 240 BPM) | LOW CUT (20 to 500 Hz) | TUNE (±50 cents) | ARP SNAP (OFF, 1/16, 1/8, 1/4, 1/2, 1 BAR) |
| GLO | MIDI | DRONE CH | GLINT CH | BASS CH | LEAD CH (each OFF, 1 to 16, OMNI; LEAD CH OFF at first) |
| GLO | MIDI II | CLOCK OUT (OFF, ON) | TRANSPORT (FOLLOW, TEMPO ONLY) | NOTES OUT (OFF, ON) | CLOCK (AUTO, INTERNAL) |
| GLO | MASTERING | THRESHOLD (−40 to 0 dB) | RATIO (OFF, 1.5:1 to 20:1) | RELEASE (30 ms to 1.5 s) | GAIN (0 to +18 dB) |
| GLO | MASTER EQ | PRESET (OFF, CUSTOM, then the seven) | LOW | MID | HIGH (each −12 to +12 dB) |
| GLO | MASTER EQ II | LOW FREQ (a shelf, 30 to 600 Hz) | MID FREQ (a bell, 80 Hz to 12 kHz) | Q (the bell's width, 0.4 to 8) | HIGH FREQ (a shelf, 1.5 to 16 kHz) |
| GLO | ROUTING | FILTER (POST CLOUD, PRE CLOUD) | TAPE, VINYL, AM or PHONE, as MEDIA (POST CLOUD, PRE CLOUD) | CLOUD PUMP (ON, OFF) | SPK/JACK (ON, OFF) |
| GLO | SCREEN | ANIMATIONS (NORMAL, LOW) | SCREENSAVER (ON, OFF) | IDLE TIME (1 to 60 MIN) | HEADER (INVERT, DARK) |
| GLO | RECORD | METRONOME (OFF, REC, ALWAYS) | COUNT-IN (OFF, 1 BAR) | TUNE A4 (415 to 466 HZ) | USB AUDIO (STEREO, TRACKS) |
| SAVE | SCENES | the slot, 1 to 16, or NEW SHARD above | MORPH (CUT, 1 S to 2:00) | LOAD (SND+NOTES, SND ONLY) | |

GLINT's pages are in section 6, BASS's in section 7, the LEAD's in section 8, the DRONE's sequence in section 9.

**GLOBAL** (GLO): TEMPO, the grid's when no MIDI clock comes in (the arpeggiators, the sequences, GLINT's delay, PUMP,
the LFOs on the grid), each scene its own (section 11); LOW CUT; TUNE; ARP SNAP, where a new chord joins an arpeggio
(section 6), kept through power-off. While a MIDI clock leads (CLOCK on AUTO), TEMPO reads **TEMPO (EXT)**: the
clock's tempo, greyed, K1 not turning it. Your TEMPO stays as it was, and comes back when the clock stops. To set TEMPO
by ear, hold GLO and tap PLAY on the beat: TAP (section 4), as the page's foot says.

![GLOBAL: TEMPO 90 BPM, LOW CUT 83 HZ, TUNE 0 CT, ARP SNAP 1/4; the processor's load in the header](img/screen-global.png "GLO")

**RECORD** (GLO, last page): METRONOME and COUNT-IN, for recording (section 6, Recording); TUNE A4, the pitch A4
sounds at, 415 to 466 Hz, 440 at first: every voice moves with it, the notes stay the same. A quick turn stops at 432
and at 440. USB AUDIO: the mix to your computer in STEREO, or the tracks apart, TRACKS (section 12, The tracks apart).
All four are kept with the settings, not in scenes (GLOBAL's TUNE, ±50 cents, is the scene's).

![RECORD: METRONOME REC, COUNT-IN OFF, TUNE A4 440 HZ, USB AUDIO STEREO](img/screen-record.png "GLO, eight times")

**GENERATIVE FX** is FX's first page, to perform with, on the whole sound:

- **SWELL** swells every drone voice as far as it is turned, and holds it there (with ENV's and CC 11's, the most of
  them). A scene keeps it, and ANCHOR glides it back; one made by an earlier FRASIL comes in at 0. ENV held and CC 11
  swell only while they last.
- **SPARKLE** plays glints by themselves, now and then, on the notes the drones hold: GLINT's OCTAVE up, one in three
  an octave more, soft and short, in GLINT's sound. From a few a minute to about six a second. No drone, no sparkle.
- **BLUR** dissolves the drone into the cloud: wetter (SPACE toward 90 %), a longer DECAY, more DIFFUSION and
  MODULATION, the glints further in too. The settings themselves stay where they are.
- **SINK** takes everything under: a low-pass on the whole mix, from 12 kHz down to about 120 Hz (some 2.4 kHz at
  25, 800 Hz at 50), with a small resonance as it goes down.

A scene keeps SWELL, SPARKLE, BLUR and SINK. An LFO can move the last three.

![GENERATIVE FX: a little SPARKLE and BLUR](img/screen-genfx.png "FX")

![CLOUD](img/screen-cloud.png "FX, twice")

**CLOUD III** (FX, fourth page) is the shimmer, and the cloud's return: SHIMMER, INTERVAL and BRIGHT, then **LEVEL**
(K4), the cloud's level in the mix, 100 as it is, up to 127. Hold **OCT−** and turn K4: the cloud's PAN, L50 to C to
R50 (an LFO's CLOUD PAN). The page's foot says it: PAN: HOLD OCT− AND K4.

![CLOUD III: SHIMMER 0, INTERVAL +12, BRIGHT 45, LEVEL 100; PAN: HOLD OCT- AND K4 at the foot](img/screen-cloud-iii.png "FX, four times")

**MASTER FILTER** (FX, fifth page) is a low-pass or a high-pass, 12 dB an octave, on the tracks you choose: TYPE (OFF,
LOW PASS, HIGH PASS), CUTOFF (20 Hz to 20 kHz), RESONANCE (its peak), TRACKS (ALL, DRONE with its CLOUD, GLINT with its
echoes, BASS, or two of them; never the LEAD). An LFO can move CUTOFF and RESO. On any page, hold GLO and turn ALGORITHM
(C): CUTOFF; with TYPE OFF, the filter turns on, LOW PASS. The page draws the filter's response: the resonance's peak,
what passes as water under the curve, CUTOFF's badge at the corner.

**LOFI TAPE** (FX, sixth page) puts the tracks you choose on tape, on a record, on the radio or on a phone line: MEDIA (OFF, TAPE,
VINYL, AM, PHONE), SATURATION (the tape's; the output
stays about as loud as what goes in, so it changes the colour and the density, not the volume, and duller as it grows,
from 16 kHz down to 6 kHz), WOBBLE (wow, up to about 3 % at 100 with a slow drift under it, and flutter; now and then,
more often as it grows, the tape drags: slower for a tenth of a second to well over a second, up to 8 % at 100, its
level dipping, then it catches up), TRACKS (as MASTER FILTER's). The page shows a cassette's reels, turning
anticlockwise as the tape runs, the right one filling as the left empties, with a quick rewind at the end: a wow sways
them, a drag nearly stops them. The tape runs round two rollers and over the head; WOBBLE loosens and sways it,
SATURATION warms it and lights a glow round the head.

**VINYL** plays the tracks from a record on a turntable: no hiss, the lows under about 150 Hz in mono, as a record is
cut, the highs a little softer (from 10 kHz, lower as SATURATION grows). SATURATION is a gentler warmth than the tape's.
WOBBLE sets the record off its centre: a slow wow once a turn, 33⅓ turns a minute, subtle at first, about 1 % at 100,
never a drag; past half, a warp too, a hiccup at the same place each turn. NOISE is its surface as the stylus picks it
up: a soft hush, ticks of dust (in clusters now and then), fewer and larger pops, now and then a scratch, a few marks
that tick again at their place each turn, a little rumble under them. DROPOUT is a worn patch now and then: the level
and the highs dip for a tenth of a second to half a second, noisier there. TONE softens or opens the highs, the
surface's too. SPEED plays the record slower or faster, its wow and its marks at that pace. When music first
reaches the record (PLAY, or VINYL chosen while something plays), the needle drops: a thump, a bounce, the lead-in's
crackle. CUT stops the turntable: the brake's knock, the record slowing to a stop in three quarters of a second, its
pitch falling with it, then the needle lifts; PLAY during the stop starts at once. MIDI Stop, RELEASE ALL, a scene
loaded and MORPH leave it turning. At NOISE 0 the record makes no sound of its own (no needle, no knock, no surface);
CUT still slows it to a stop. The page shows the record turning, its label warmer as SATURATION grows and swaying off
the spindle as WOBBLE grows, the arm on the groove, dust going round on the record as NOISE grows.

**AM** plays them from an AM radio: one speaker (mono), the band from about 200 Hz to 4 kHz, held level by a soft
compressor and a little distortion. SATURATION is more of both. WOBBLE is the signal fading slowly, its level and its
top sinking together over a few seconds. NOISE is static in the band, now and then a crackle, louder as the signal
fades. DROPOUT: now and then the station fades away for half a second to two and a half. TONE moves the band's top,
from about 800 Hz to 9 kHz (4 kHz in the middle). SPEED still moves the pitch and the pace, as on the tape. The
page shows a radio's dial, its needle on a station, the lamp behind it dimming as the signal fades, static on the
glass as NOISE grows.

**PHONE** plays them through an old handset on a landline: one side (mono), the lows cut hard (from about 400 Hz), the
mids pushed (around 1.4 kHz), the highs muffled (from about 2.4 kHz). SATURATION is the line's compression and the
earpiece's drive, harder than AM's and a little lopsided, like an old carbon microphone. WOBBLE is the line's level
drifting slowly, never as deep as AM's fades; the band stays as it is. NOISE is the line's hiss, with a faint mains
hum under it. DROPOUT: now and then the line cuts for a moment, from a twelfth of a second to over half a
second; its hiss and hum stay on. TONE moves the band's top, from 1 kHz to 4.5 kHz (2.4 kHz at its default). SPEED
still moves the pitch and the pace, as on the tape.

On every medium, NOISE at 0 makes no sound of its own: silence in, silence out. A new MEDIA comes in through a short
fade (the old one out, the new one in, no click). An FM-1 with an earlier FRASIL plays a scene on VINYL, AM or PHONE as TAPE,
its settings as they are.

The page is named after its MEDIA: LOFI TAPE (OFF or TAPE), LOFI VINYL, LOFI AM, LOFI PHONE; LOFI TAPE II the same
(LOFI VINYL II...).

**LOFI TAPE II** (FX, right after LOFI TAPE) is the tape's other four settings: SPEED (the whole sound slowed
down or sped up, as a tape played slower or faster: ×0.25 to ×2.00, ×1.00 in the middle; ×0.50 is an octave lower and
half as fast, ×2.00 an octave higher and twice as fast, ×0.25 two octaves lower and four times slower. It moves every
voice's pitch, the grid's tempo (the arpeggios, the sequences, DRONE SEQ), the LFOs' rates, the envelopes' times and
the tape's own wow and flutter; CLOUD and the delays stay in real time, as if the tape came before them. With a MIDI
clock coming in, the tempo stays the clock's and only the pitch moves. A change glides briefly, as a tape slowing
down. On a half-tone, the page shows the change in tones between the reels: -1.5 TONES, -1 TONE, +3.5 TONES), TONE (how dull or bright the
tape is: the pole SATURATION sets, from a quarter of its cutoff to four times, the middle leaving it where it was),
NOISE (the tape's hiss, up from nothing: it has no low end, and TONE dulls it too) and DROPOUT (now and then, more
often as it grows, up to about twice a second, the level dips for a tenth of a second or so, as a bad patch of tape
does; a deep one nearly silences it). A new scene starts at ×1.00, TONE +10, NOISE 0 and DROPOUT 0. A scene made
before this page comes in at ×1.00, TONE 0, NOISE 0 and DROPOUT 0, so it sounds as it did, its flutter at 5 Hz.
The page is there only while MEDIA is on (TAPE, VINYL, AM or PHONE): when it is OFF, FX goes past it (the page is skipped,
not greyed), and SELECT turned with FX held does the same. The cassette's reels (the record, the dial) are on this page
too. The four are LFO targets: SPEED,
LOFI TONE, LOFI NOISE and DROPOUT (an LFO on SPEED glides it as the knob does, a tape slowing and speeding up).

When MASTER FILTER's TYPE or LOFI TAPE's MEDIA is OFF, the page's other settings are grey; they still turn.

![MASTER FILTER: a low pass on the drones and GLINT, its resonance's peak](img/screen-filter.png "FX, five times")

![LOFI TAPE: the cassette's reels](img/screen-tape.png "FX, six times")

![LOFI VINYL: the record and its arm](img/screen-vinyl.png "FX, six times, MEDIA VINYL")

![LOFI AM: the radio's dial](img/screen-am.png "FX, six times, MEDIA AM")

![LOFI PHONE: a handset and its cord](img/screen-phone.png "FX, six times, MEDIA PHONE")

**PUMP** (FX, seventh page) ducks the tracks on the beat, as a sidechain from a kick would, without a kick: at RATE, on
the arpeggiator's grid (MIDI clock, else TEMPO), each track dips and comes back up. DRONE, BASS and GLINT set how deep
each one goes; the cloud pumps with the drones. The LEAD doesn't pump. The river breathes with it. PUMP II shapes it:
RELEASE, how much of the period it takes to come back (short: a tight pump; all of it: a slow breath); ATTACK, how fast
it goes down (1 ms: a kick's; 300 ms: a soft wave); OFFSET, where in the period it goes down (50 %: on the off-beat).

**MASTERING** (GLO, fourth page) is a compressor on the whole output, before the soft limit: THRESHOLD, RATIO (OFF by
default), RELEASE (its attack is 10 ms) and GAIN, the make-up. The page shows the gain reduction, live.

**MASTER EQ** (GLO, fifth page) shapes the whole output before MASTERING: three bands, LOW and HIGH (shelves) and MID
(a bell), each −12 to +12 dB in half decibels. PRESET sets the three; turn a band then, and PRESET says CUSTOM. OFF
bypasses the EQ and keeps the bands, grey on both pages: CUSTOM again, they are as they were (turn between the two to
hear the sound with and without). **MASTER EQ II** sets where they are: LOW FREQ, MID FREQ and its Q, HIGH FREQ. Both
pages draw the EQ's curve: what it raises warm, what it cuts ice, each band's knob a small badge on it.

| PRESET | |
| --- | --- |
| FLAT | 0 dB everywhere |
| WARM | +2.5 dB under 150 Hz, −2 dB over 7 kHz |
| AIR | +3 dB over 10 kHz |
| MUD CUT | −3.5 dB at 300 Hz |
| BOX CUT | −3 dB at 600 Hz, narrower |
| LOUD | +3 dB under 100 Hz, +2.5 dB over 9 kHz, −1 dB around 1 kHz |
| SMALL SPEAKER | −6 dB under 120 Hz (what a small speaker cannot carry), +2 dB of presence at 2.5 kHz |

**ROUTING** (GLO, seventh page) says where MASTER FILTER and LOFI TAPE sit against the cloud, and whether the drone ducks
its return, and quiets the FM-1's own output.

- **FILTER** (POST CLOUD, PRE CLOUD): PRE CLOUD, each track the filter is on goes through it before the cloud takes its
  share, so the cloud is fed filtered and its return is left as it is. POST CLOUD (as before): after the cloud; on
  DRONE the cloud's return is filtered with it.
- **TAPE** (VINYL, AM or PHONE, as LOFI TAPE's MEDIA; POST CLOUD, PRE CLOUD): PRE CLOUD, the tape is on the tracks
  themselves only; the cloud is fed and comes back clean, untaped. POST CLOUD (as before): after the cloud; on DRONE
  the cloud's return is taped with it.
- **CLOUD PUMP** (ON, OFF): ON (as before), PUMP ducks the cloud's return with the drone. OFF, the return is not ducked.
- **SPK/JACK** (ON, OFF): OFF quiets the FM-1's own output, the speaker and the headphone jack (one output serves both),
  while the USB audio goes on (section 12). A setting of the FM-1, kept through power-off, not in the scenes.

The strip draws the chain: the tracks, the cloud on a lane below (its share down, its return up), FILTER and TAPE (its
MEDIA's name) before or after it, slate when off; a small saw on the return for CLOUD PUMP; a speaker at the end, crossed out when SPK/JACK
is OFF.

**SCREEN** (GLO, eighth page): ANIMATIONS, NORMAL or LOW, kept through power-off. LOW, what only decorates stands
still (the river and its particles, the tape's reels, the logo screen); the screen is drawn again when a value changes,
and four times a second for what informs (the meters, the playheads) and for the visualizer. SCREENSAVER, ON or OFF
(ON at first), kept through power-off: ON, after IDLE TIME without a touch of a button, a knob or a key (1 to 60 minutes, 10 at first, kept
too; slate while SCREENSAVER is OFF), the screen goes black and the logo drifts across it; the sound goes on as it was, and MIDI does not wake it. Any control wakes it, and only wakes it:
that touch changes nothing. HEADER, INVERT or DARK (INVERT at first), kept through power-off: INVERT, the band at the top
in the selected track's colour, its words and marks dark; DARK, the band dark, its words and marks in the track's colour,
no line under it.

A scene keeps MASTER FILTER, LOFI TAPE (its MEDIA, LOFI TAPE II's four too) and MASTER EQ, as it keeps MASTERING, and ROUTING's
FILTER, TAPE and CLOUD PUMP; one made by an earlier FRASIL comes in with the three off, and one made before LOFI TAPE II
with its four in the middle, at nothing, as it sounded.

![MASTER EQ on LOUD: its curve, each band's badge on it](img/screen-eq.png "GLO, four times")

**The drone's second pages.**

- **CHOIR II.** SHAPE takes each saw toward a square, reached in the middle: hollow, woody, the even harmonics
  gone. Past it, the pulse narrows: brighter, nasal. Its width sways on its own, as an old synthesizer's pulse width
  modulation does, more so toward the narrow end. It stays as loud all the way. INTERVAL moves the centre saw an
  octave down, a fifth up or an octave up, under or over its two detuned neighbours. RESONANCE gives the filter a
  peak, a soft vowel by the middle, a whistle at the top. TYPE is the filter: LOW (the low-pass, as on the first
  page), BAND (a band-pass: nasal, vocal) or HIGH (a high-pass: thin, airy). FILTER sets where it sits either way.
  Above the page, the wave: faint, as SHAPE makes it; bright, as heard.
- **CHOIR III.** SOFT rounds the choir's wave off, the harmonics going down, the fundamental as loud: at 50 % a
  square becomes a triangle, at 100 % the wave is near a sine. At 0, the wave as SHAPE makes it. Its wave above the
  page, as on CHOIR II. The presets set it to 0.
- **PARTIALS II.** EVOLVE makes the partials' levels wander much further, and up to four times quicker, than
  MOTION alone does: partials come and go, and the spectrum changes colour by itself. At 0 they wander as MOTION has
  them. BEAT makes each partial pulse at its own pace, slow and shallow at first, quick and deep at the top (about
  7 Hz): a shimmering, beating texture, as loud as before. FORMANT and PEAK lift the partials around one harmonic, as
  a vowel does. The higher PEAK, the narrower, and the more the rest go down: at the top only that harmonic sounds,
  as in overtone singing. Sweep FORMANT with PEAK up. At 0, PEAK leaves the spectrum as TILT and ODD make it.
- **BREATH II.** GRAIN turns the hiss into grains, sparser as you turn it up: the resonators then ring like ice
  ticking, or rain on glass, more so with RESONANCE high. PITCH moves the resonators an octave down or up, a twelfth
  or two octaves up: an airy halo over the drone. TONE makes the noise darker (turned left) or brighter (right)
  before it reaches them. AIR adds the noise itself, beside the resonators: breath, or with GRAIN, crackle.

They all start where the sound was before them. SHAPE, RESONANCE, TYPE, BEAT and AIR take more of the processor.
With many voices and several of them up, FRASIL thins out the partials, then the voices, to keep the sound going.

**LFO 1, LFO 2 and LFO 3** move the sound on their own. Tap LFO: LFO 1, then its targets, LFO 2, its targets, LFO 3,
its targets, then MACROS and MACROS II (below).

- **SHAPE:** SINE, TRIANGLE, SAW (up), RAMP (down), SQUARE, RANDOM (a new value each turn, held) or DRIFT (a new value
  each turn, glided to).
- **RATE:** one knob, free first: from a 200-second turn to 10 Hz. Past the fastest it is on the grid: 16 BARS to 1/16,
  with triplets, following MIDI clock when one comes in, else TEMPO (GLOBAL, K1). MIDI Start puts those back to the top
  of their turn.
- **DEPTH:** 0 is off. Up, it reaches the whole range of each target.
- **POLARITY:** BIPOLAR moves a setting both ways around where you set it, UP only above, DOWN only below.
- **TARGET 1–4:** each OFF or one of 89 settings, as the screen writes them: TIMBRE, SPACE, MOTION, WARMTH, CHOIR,
  PARTIALS, BREATH; CHOIR's CH DETUNE, CH FILTER, CH SHAPE, CH RESO, CH SOFT; PARTIALS' PA TILT, PA ODD, PA STRETCH, PA
  EVOLVE, PA BEAT, PA FORMANT, PA PEAK; BREATH's BR RESO, BR COLOR, BR GRAIN, BR TONE, BR AIR, BR SPREAD; GLINT's GL
  LEVEL, GL BRIGHT, GL PING, GL SPACE, GL CHANCE (the arpeggiator's and the sequencer's CHANCE), SEQ LEN (its SEQ
  LENGTH), GL ATTACK, GL DECAY, GL SUSTAIN, GL RELEASE; the bass's BS FILTER, BS RESO, BS DRIVE (they glide, so a FILTER
  swept by an LFO is a smooth wobble), BS ATTACK, BS DECAY, BS SUSTAIN, BS RELEASE; DRONE LVL, GLINT LVL and BASS LVL
  (the MIXER's), BODY, SPARKLE, BLUR, SINK, MS CUTOFF and MS RESO (MASTER FILTER's), DRONE PAN, BASS PAN and GLINT PAN
  (the MIXER's pans: chosen here, the MIXER's knobs being the levels), CLOUD PAN (CLOUD III's), LOFI SAT and WOBBLE
  (LOFI TAPE's SATURATION and WOBBLE), SPEED, LOFI TONE, LOFI NOISE and DROPOUT (LOFI TAPE II's four; LOFI's
  six sound once MEDIA is on); the LEAD's LD FILTER, LD RESO, LD WAVE (short of WHISTLE), LD DETUNE, LD BREATH, LD DRIVE,
  LD GLIDE, LD VIBRATO, LEAD LVL (the MIXER's K4), LD FLT ENV, LD ATTACK, LD DECAY, LD SUSTAIN, LD RELEASE, LD F.ATK, LD
  F.DEC, LD F.SUS, LD F.REL, LD TIME, LD FEEDBK, LD MIX and LD SPACE (all its settings but PRESET, MODE and OCTAVE);
  the LFOs' own LFO1 RATE, LFO1 DEPTH, LFO2 RATE, LFO2 DEPTH, LFO3 RATE and LFO3 DEPTH (one LFO on another, or on
  itself: below). Each is written in its track's colour: GLINT's ice blue (the GL ones, GLINT LVL, SEQ LEN, SPARKLE,
  GLINT PAN), BASS's orange (the BS ones, BASS LVL, BASS PAN), the LEAD's rose (the LD ones, LEAD LVL), the drone's
  white, the whole mix's green (MS CUTOFF, MS RESO, BLUR, SINK, CLOUD PAN, LOFI's six, the LFOs' six). TARGET's
  list opens in the name grid, on seven screens by section, two a screen (section 3): you hear a target as you stop on
  it, SEL keeps it, FX goes back to the one before.

An LFO runs freely and without end while it is on, with DEPTH up and a target set; a key does not start or restart
it. Its four targets move together, each by its AMOUNT (below), and LFOs on one setting add up. The setting keeps the
value you gave it, and that is what a scene saves, with the LFOs; the LFO moves the sound around it. On every page,
a setting's gauge shows a small ice-blue mark where the LFO has it now. On an LFO's pages the river gives way to
its shape and a glint where it is, grey while it is off. GL BRIGHT and GL PING are set at each strike: an LFO on
them changes the next notes. The engine glides between the LFO's steps, so a SQUARE or a RANDOM steps softly.

**LFO held and an encoder.** On any page, hold LFO and turn K1, K2, K3 or K4: the setting under that encoder goes
onto LFO 1, then LFO 2, LFO 3, MACRO 1 to MACRO 8, then none (turned back, the other way), into that LFO's or macro's
first free TARGET, an LFO's AMOUNT at ×1.00, a macro's at +50 %. An LFO's DEPTH at 0 comes up to 25 %. Each step takes
the setting off the one before: it is on one LFO or one macro. A macro with its four TARGETs taken is skipped, either
way. The header says where it went: FILTER > LFO 2, CH FILTER > MACRO 3, FILTER > NO LFO (in bold, deep red), LFO 2
FULL (its four TARGETs taken: the setting stays where it was), or NOT AN LFO TARGET. Let LFO go without turning
anything and it opens its pages, as ever.

**SEL held and an encoder: the AMOUNT.** Each TARGET has its AMOUNT, a multiplier of how far the LFO moves that
setting: ×1.00 the LFO as it is (as at first), ×0.50 half as far, ×0.00 not at all, ×3.00 three times, up to ×5.00
(the setting still stops at its ends). On any page, hold SEL and turn K1, K2, K3 or K4: the AMOUNT of the setting
under that encoder, on the LFO it is on. The header says it large, LFO 1 AMOUNT ×0.35, a bar under it from ×1.00 at
its middle, filling to the left down to ×0.00, to the right up to ×5.00. On an LFO's TARGETS page, it is that
TARGET's. A setting on a macro: the macro's AMOUNT (below). A setting on neither: NO LFO; an empty TARGET: NO
TARGET. On the TARGETS pages, a target whose AMOUNT is not ×1.00 has a small gauge under its name, lamp while SEL
turns it. A scene keeps the AMOUNTs; one made by an earlier
FRASIL comes in with every AMOUNT at ×1.00, as it sounded.

**One LFO on another.** LFO1 RATE to LFO3 DEPTH put an LFO on another's RATE or DEPTH, or on its own. On RATE it
moves the pace in octaves, smoothly, the wave going on where it was (on the grid it leaves the beat while it moves,
from 16 BARS to 1/16 at the most). On DEPTH it widens and narrows the swing; an LFO at DEPTH 0 still runs while another
LFO opens it. Each LFO follows the others a moment later, so two on each other never run away.

![LFO 1: a sine, its shape drawn, a glint where it is](img/screen-lfo.png "LFO")

![LFO 1's targets in their tracks' colours: CH SHAPE and CH DETUNE white, GL LEVEL ice blue, BS FILTER orange](img/screen-lfo-targets.png "LFO, twice")

**MACROS and MACROS II** are LFO's last two pages: K1–K4 turn MACRO 1 to MACRO 4, then MACRO 5 to MACRO 8. From any
other page, hold OCT− and turn K1–K4 for MACRO 1 to MACRO 4, or hold OCT+ for MACRO 5 to MACRO 8: the page stays, the
header says where the macro is (MACRO 2 +40%), the octave doesn't move. Where OCT− already has a gesture (MIXER's pans,
CLOUD III's K4, an ENV page's ATTACK SHAPE, a preset picked unheard), it keeps it. A macro moves up to four settings at
once, its TARGETs, chosen from the LFO TARGETs (the same 89). It rests in the middle, at 0 %, each setting at its own
value; turned right it pushes them up, turned left down. Each has its AMOUNT, −100 % to +100 %: one side's whole travel
moves the setting by that much of its whole range (a new TARGET's +50 %: half its range up at the right end, half down
at the left); below 0, the other way. A macro moves its settings from where they are: one you turn or load meanwhile goes
on from its own value. Turned back, they come back exactly. A scene loaded puts every macro back in the middle, the
scene's sound as stored. A macro with no TARGET stays there (EMPTY).

- **A setting onto a macro:** hold LFO and turn its knob, on any page, past LFO 3 (above). It goes into the macro's
  first free TARGET, its AMOUNT at +50 %. The page lists each macro's TARGETs under it, a minus before an AMOUNT
  below 0.
- **AMOUNT:** hold SEL and turn the setting's knob, on its own page, 5 % a detent: MACRO 3 AMOUNT −30%.
- **MIDI learn:** turn a macro, hold GLO and move a knob on your controller: that CC moves the macro, 0 to 127 its
  whole travel, 64 the middle.
- **The keys:** hold LFO and press a key, on any page: the key takes what you turned last, a setting or a macro, at
  the value it has now (FREEZE ON > KEY 1; the keys count 1 to 27 from the left). Again: the key is let go (KEY 1 >
  NONE). A setting that isn't a scene's, as ANIMATIONS: NOT FOR A KEY. On MACROS and MACROS II the keys play nothing:
  a key sets its setting to its value; again, back where it was (an ON/OFF setting already at the key's value: the
  other). The header says what a tap did (FREEZE ON). Only the keys that hold something light, faint, bright while
  their setting is at the key's value; the small keyboard at the page's foot shows the same. Elsewhere the keys play as
  ever.

The macros, their CCs and the keys are the FM-1's, the same for every scene: kept once nothing sounds, as the other
settings, and in its USB backup; a backup from an earlier FRASIL leaves them as they are. A scene, a shard, the River,
PERFORM and the iPad hold none of them. On the SMK-37 they work the same with its buttons' names (LFO is NOTE REPEAT,
SEL is SCALE); it has no key lights, the page's small keyboard shows them.

![MACROS: MACRO 1 at +48 %, up from its middle, on CH FILTER, WARMTH (its AMOUNT below 0) and CH DETUNE, MACRO 2 in the middle on BLUR, MACRO 3 and 4 EMPTY; on the small keyboard a key faint, another bright](img/screen-macros.png "LFO, seven times")

---

## 11. Scenes and presets

A **scene** is the whole sound with what plays: the four tracks and their settings, the latched drones (up to 8 chords),
the arpeggios' notes, the bass's note, the three sequences, the effects, the LFOs and their AMOUNTs, SWELL, TEMPO, its
name. A **preset** is one track's sound alone: a drone, a GLINT sound, a bass, a LEAD sound. Sixteen scene slots; your
presets come after the factory ones.

**SAVE** opens a page of two: **LOAD** and **SAVE**, on K1, SAVE at first, then your last choice until power-off. Its
title follows K1: SCENES on LOAD, SAVE on SAVE. As every question: **SEL** goes on with the one chosen, **FX** goes back
where you were, and those two are lit. **SAVE** again goes straight to saving: SAVE twice opens WHAT and INTO. The other
buttons still work, dark: they leave SAVE.

![LOAD and SAVE, two tiles on K1, SAVE chosen; SEL NEXT and FX BACK at the foot](img/screen-save.png "SAVE")

**LOAD** opens SCENES. The page lists five lines around the one K1 picks (framed in ice; SELECT scrolls it the same
way, both ways, and leaves the track as it is; a page button held with it still turns that button's pages): NEW SHARD
first, then the sixteen slots, each its number, its name and what it holds (what it plays, FACTORY, EMPTY; a long name
takes its room, as large as the others; the one K1 picks rolls slowly along and back, as on the play page), NOW by the
one loaded. Under them a box says what the buttons do: PLAY LOAD, and SAVE + REC STORE (on NEW SHARD, PLAY LOAD
alone). K2 and K3 are MORPH and LOAD. **PLAY** loads the slot K1 points at. SAVE goes back
where you were; FX here opens FX's pages.

- **NEW SHARD**, above slot 01 (turn K1 below slot 1): not a slot, a sound to start a new shard from, fresh. Its line
  has a plus for a number and says START FRESH; K1 on it, it is framed in lamp. PLAY loads it as any scene (MORPH,
  LOAD); it is then the current scene: the play page's header says NEW SHARD, SAVE lights while the sound differs from
  it, COMPARE plays it. It puts KEYS back to their first values (section 5). It plays nothing: tap a key. A new FM-1, with nothing stored yet, starts on it.
- **Load:** with nothing playing, the scene plays at once: its own notes (not those a RELEASE ALL kept for RESTORE)
  and its sequences from their first steps, the beat beginning there. Only power-on stays quiet. On any page, hold
  **SAVE** and press a white key: the 16 white keys are the 16 scenes, F2's key the first. That key sounds nothing, and
  the page stays. While SAVE is held, the white keys light: the current scene's bright, the slots that hold a scene
  faintly. MIDI Program Change loads them too (section 12). Every load comes in as MORPH and LOAD say.

![SCENES: NEW SHARD loaded (NOW), slot 02, LUMIERE NOCTURNE, picked, between the factory scenes; the box PLAY LOAD, SAVE + REC STORE; MORPH CUT, LOAD SND+NOTES](img/screen-scenes.png "SAVE, LOAD, SAVE")

**SAVE** stores, in three steps. On WHAT and INTO the header turns red: something is about to be written.

1. **WHAT** (K1): SCENE, DRONE PRESET, GLINT PRESET, BASS PRESET or LEAD PRESET.
2. **INTO** (K2): for a scene, its slot, 01 to 16. It starts on the current scene's slot if that scene is yours, else
   (a factory scene, NEW SHARD) on the first empty slot, or 01 if none is empty. For a preset, NEW, or one of your
   presets of that track, which it replaces. It starts on the one of yours you took or stored last, changed since or
   not; a factory preset or another scene ends that, and it starts on NEW. SEL: on to its name; FX: back.
3. **NAME IT:** the name, written in place of the old one, which it starts from. The page writes its controls:
   **OCT** or **K1** move the cursor, **K2** puts a space, **K3** turns a digit (then - and .), **K4** a letter (a space
   before A). A scene's name: 32 characters at most, in two rows; a preset's: sixteen. **SAVE** stores it (STORED 09 ABYSS), SEL too; **FX**, CANCEL, goes back a
   step. Only SAVE and FX are lit, OCT half. A name of spaces alone: nothing is stored, the name stays up.

![SAVE's second page, its header red: WHAT SCENE, INTO 08 EMPTY; SEL NEXT and FX BACK](img/screen-save-what.png "SAVE, SAVE")

![NAME IT: GLINT PRESET NEW, the name WARM LEAD, its first letter under the cursor; OCT / 1 MOVE CURSOR, 2 SPACE, 3 DIGITS, 4 LETTERS; CANCEL FX, and SAVE framed](img/screen-save-name.png "SAVE, SAVE, GLINT PRESET, SEL")

**SAVE + REC** is the quick STORE: hold **SAVE** and press **REC**, on any page. No WHAT, no INTO: the current scene
goes into its slot, then NAME IT, where SAVE or SEL keeps the name and FX leaves it as stored. On SCENES, it goes into the slot
K1 points at (on NEW SHARD, the header says STORE, CHOOSE A SLOT). NEW SHARD loaded, it goes into the first empty slot;
none empty, SCENES opens to choose one.

A scene stored keeps the sound and what plays, as above, and TEMPO. It keeps its LEAD too: its sound and its level. A
scene stored before the LEAD, a factory scene and NEW SHARD bring the LEAD's default sound. Into a free slot (8 to 16)
with a drone preset on, the scene's name starts as the preset's; else as SCENE and its number. A preset keeps that
track's sound: the drone's, everything a factory drone sets; GLINT's, everything its presets set, VIBRATO and AUTO VIB
too; the bass's, its pages' settings but LEVEL and OCTAVE; the LEAD's, every LEAD setting but its level. It comes after
the factory ones in PRESETS' grid and its page's PRESET (or MODEL): CUSTOM, the 36, then yours. Your presets are the
FM-1's, whatever scene is loaded, and go into its backups. Each track holds 16. Then INTO has no NEW: a seventeenth
takes the place of one of them. A preset can't be deleted, only stored over.

**MORPH** (SCENES' K2) is how the sound comes in: CUT, at once, or over 1 S, 2 S, 4 S, 8 S, 15 S, 30 S, 60 S or 2:00.
Over a time, the settings that glide go from where they are to the scene's; the choices (the presets, MODEL, ROOT,
SCALE, CHORD, RATIO, TYPE, ARP and SEQUENCE, the TARGETs, INTERVAL, the rates, TIME, SEQ LENGTH, TRANSPOSE, TUNE)
switch at once. A setting you turn during the morph leaves it: your hand wins (a preset, all it sets). On the play page
and SCENES, the header shows an arrow, the scene's name and a line for how far it has come; on the other pages, only
the line, under the page's name. On every page, a green frame round the screen erases itself from the top's middle,
counter-clockwise, as ANCHOR's does on its way back: whole as the morph starts, gone when it ends. With an ANCHOR set,
the anchor's violet frame breathes where the green has gone. A new load starts from the values as they are.

**LOAD** (SCENES' K3) is what a load brings. SND+NOTES: the sound, its TEMPO and its notes: everything is let go, then
the scene's notes play (its drones, the bass, the arpeggios and the three sequences), if it has any. Its sequences
start from their first steps, and the beat begins there, as PLAY starts it (following a MIDI clock: on its next step,
its beats kept); PULSE falls on the bass's NOTEs, none of them doubled. SND ONLY: the sound alone; what plays goes on
(the drones, the bass, the arpeggios and the sequences, with whether ARP or SEQ is on and the settings that play them:
MODE, RATE, RANGE, CHANCE, SEQ LENGTH, GATE, TRANSPOSE), and TEMPO stays as it is.

MORPH is back on CUT at every power-on. LOAD is kept with the settings (SND+NOTES at first), not in the scenes.

**COMPARE:** hold **OCT−**, then **EDIT**. As long as EDIT stays down, the scene sounds as it was saved or last
loaded, whatever you have turned since; the header says COMPARE · AS SAVED. Let go of EDIT: the sound as it is now.
EDIT held alone opens its key map instead (section 4).

Slots 1 to 7 hold the factory scenes. Each plays something once loaded with its notes (LOAD on SND+NOTES), at its own
TEMPO. The first four were made on the FM-1 by FRASIL's author, and are kept whole:

| Scene | Key · TEMPO | What plays |
| --- | --- | --- |
| NORTH RIVER | F# PENTA MIN · 90 BPM | two sevenths latched wide, on B2 and F#3; FROST's arpeggio at random, in sixteenths over three octaves; SUB's line of five steps, struck on each beat (PULSE) |
| LUMIERE NOCTURNE | A MAJOR · 60 BPM | an ADD9 latched wide on D2, the drone all PARTIALS and BREATH, slow to come and to go, in a long, bright hall; GLINT's arpeggio on one note; SAW's A2 held, struck on each half beat (PULSE) |
| RESILIENCE | F# PENTA MIN · 90 BPM | two sevenths latched wide, on B2 and A3, a full drone; HARP's arpeggio at random, in sixteenths over three octaves, through a long ping-pong echo; REESE's line of nine steps far under |
| LONG NIGHT | A PHRYGIAN · 60 BPM | NOCTURNE's low drone on a wide FIFTH; REESE's line gliding in bars; BOWED glass in long tied notes, far in an echo; a slow LFO drift |
| OPEN WATER | D DORIAN · 118 BPM | the PULSE preset's drone on a SUS2, ducked on each beat (PUMP); MARIMBA's sequence in syncopated sixteenths; a driven SAW, plucked, its line in eighths, its FILTER swept by LFO 1 |
| WHITEOUT | C# MINOR · 72 BPM | WIND's breath alone, on a wide SUS4; FROST's flurries, an arpeggio at random in sixteenth triplets; a slow SUB far under; BLUR |
| THAW | D# MAJOR · 78 BPM | EMBER's choir on an open ADD9, its WARMTH and BODY swaying (LFO 1); DROP's arpeggio drifting in eighth triplets; FM's bass held, struck on each half beat (PULSE) |

NEW SHARD is a calm drone in A minor, SEVENTH open (A on the keys: Am7), at 90 BPM: CUSTOM, BODY 50 %, MOTION 50 % with
a slow drift; the choir soft, a little PARTIALS and BREATH, some WARMTH; slow to come (3.6 S) and to go (7.6 S); a lush
cloud (DECAY 10 S, SPACE 52), its low end cut (LOW CUT 83 HZ). The three LFOs on, slow sines, each on two settings:
LFO 1 on TIMBRE and BREATH (23 S), LFO 2 on SPACE and SPREAD (37 S), LFO 3 on GLINT's BRIGHT and the bass's FILTER
(16 S). GLINT: SINE, BRIGHT 25, ARP ON. BASS: SUB, DRIVE and FILTER low, slow to come. No notes.

Slots 8 to 16 are free: an empty one loads as NEW SHARD, named SCENE and its number. While the sound differs from the
one last loaded or saved (its TEMPO too), SAVE lights, the SCENES page says CHANGED and the play page's header has a
dot beside the scene's name (back to it, they go). Storing also keeps the settings: at power-on FRASIL comes back
with the sound you stored last, silent. Nothing plays until you play: tap PLAY and the scene plays, its DRONE, GLINT and
BASS and their sequences from their first steps, the beat beginning there. A new FM-1, with nothing stored yet, starts on
NEW SHARD. Scenes saved by an earlier FRASIL come back as they were, the settings added since at their defaults (the
drone's sequence empty and OFF), their TEMPO the one the settings had. A bass sequence whose steps each had a length of
their own comes in on the one grid, sounding as it did: its RATE the longest that divides every step, each step its
NOTE and HOLDs. The arpeggiator's old MODE (OFF, the five modes, SEQ) becomes ARP or SEQUENCE ON and MODE, the delay's
TIME and MODE one TIME, and the arpeggio's and the sequence's notes lose the OCTAVE they were kept with (it is put on
as they play now).

**Backing up** (FRASIL 1.1 and later): the scenes, your presets and the settings go to a file over USB, and come
back from it.

- **The River** (https://river.frasilsynth.com/, Chrome or Edge): **Back up** reads the FM-1 and shows each slot as a
  card, a *shard*: its drone, what plays, the sequences and arpeggios, every page's settings as the screen writes
  them. Download everything (a `.frasil` file) or the shards you select (a `.frasilscenes` package). Open a file to see
  it without the FM-1. Put a backup back whole, or shards into the slots you choose, several at once: the River reads
  the FM-1 first, and the other slots and the settings stay as they are. Shards go into the slots of an FM-1 that runs
  FRASIL 3.1 or later; an earlier FRASIL is asked to update first (UPDATE FRASIL). A shard keeps its scene's TEMPO, its
  whole name, 32 characters, and its LEAD. An FM-1 on FRASIL 3.1 or 3.2 takes shards without their LEAD.
- **A terminal:** `python3 base/tools/fm1_backup.py backup scenes.frasil --magic FRBK`, then
  `python3 base/tools/fm1_backup.py restore scenes.frasil`; `info` shows what a file holds.

A backup can be taken while FRASIL plays (what you haven't stored yet isn't in it). A restore can't: the River lets
everything go first (it sends MIDI's All Sound Off); from a terminal, hold **PLAY** to release everything,
or the screen says STOP FIRST. A key held down still waits. The FM-1 receives the whole file and checks it before
anything changes, then asks: RESTORE FROM USB? **SEL** yes, **FX** no (a minute, then no). Restoring everything
brings back the settings too, the sound at power-on with them; never the panel's calibration, which is your FM-1's.
A backup from an earlier FRASIL restores: its scenes are brought up to date. Your presets on the FM-1 stay, unless the
backup holds presets: then it replaces them (a backup from before 3.0 holds none). The question says so, IT REPLACES ALL
SCENES, THE SETTINGS AND ITS PRESETS, and the result, THE SCENES, THE SETTINGS AND ITS PRESETS ARE BACK. While a backup is sent, saving doesn't
happen (NOT STORED, a pop-up). Back up before you switch firmwares.

FRASIL 3.1 saves its scenes in a new layout. Scenes, shards and backups from earlier versions load as before, the new
settings at their defaults. A 3.1 backup does not restore on 3.0: `python3 tools/backup_for_3_0.py IN.frasil
OUT.frasil` writes a copy that does (`--3.0.1` for 3.0.1).

---

## 12. MIDI

FRASIL takes MIDI over USB and the TRS input. The DRONE, GLINT, BASS and LEAD each have their own channel, whatever
the keys play: the drones on 1, GLINT on 2, BASS on 3 by default, the LEAD OFF (MIDI notes don't play it until you give
it a channel). Press GLO twice for the MIDI page: DRONE CH, GLINT CH, BASS CH and LEAD CH, each OFF, 1 to 16 or OMNI.
**CLOCK** (GLO three times, MIDI II's K4): AUTO, a MIDI clock coming in leads the grid (below); INTERNAL, TEMPO's
always, the clocks and the transport that come in not taken (a device sending a clock you don't want). Kept through
power-off, not in the scenes. **SPK/JACK** (GLO, ROUTING's K4) OFF quiets
the FM-1's own output, the speaker and the headphone jack (one output serves both), while the USB audio goes on as ever:
for recording into a computer or a phone without the room hearing it. It is kept through power-off.

**The tracks apart.** Over USB your computer gets the mix in stereo, as you hear it. **USB AUDIO** (GLO › RECORD, K4)
on **TRACKS** sends the tracks apart instead, to record each on its own in a DAW: the computer then sees the FM-1 as a
sound card with 10 inputs, at 44.1 kHz.

| Inputs | |
| --- | --- |
| 1-2 | DRONE |
| 3-4 | GLINT |
| 5-6 | BASS |
| 7-8 | LEAD |
| 9-10 | FX: the CLOUD, as it comes back into the mix |

Each track comes out as it goes into the mix: its level, pan and PUMP, GLINT's and the LEAD's echoes. FX holds every
track's CLOUD SEND, at the cloud's LEVEL. Together the five pairs make the mix before its master effects: LOFI TAPE,
MASTER FILTER, SINK, MASTER EQ and MASTERING are on the mix only, and the mix itself is in STEREO only. All follow
MASTER. Where a DAW shows its inputs' names, they read DRONE L, DRONE R, GLINT L and so on.

When USB AUDIO changes, the FM-1 leaves the computer and comes back about a second later as the other device (the
header says USB RECONNECTS): choose its inputs again in your DAW if it asks. STEREO at first, kept through power-off.
To hear your DAW through the FM-1 as well (RETURN, below), choose FRASIL FM-1 as its audio output too: macOS shows the
FM-1 as two devices of the same name, one an input, the other an output. The same on the SMK-37.

- **The drones' notes** go through the harmony, as the DRONE's HARMONY and NOTES say (KEYS, section 5): at first a
  sequencer's single note plays a chord. Sustain (CC 64) holds
  them. Channel pressure swells them all (SWELL). While the drone's sequence records, they go into it.
- **GLINT's notes** play as they come, no scale, with GLINT's OCTAVE on them as on a key's. While its arpeggiator or
  its sequence is on, they go into it, as held keys would.
- **BASS's notes** play as they come too, the bass's OCTAVE on them, one at a time: the last one sounds, and letting
  it go brings back the one still held under it. While the bass's arpeggiator or sequence is on, they go into it, as
  the keys would.
- **The LEAD's notes** play as they come, its OCTAVE on them, MONO or POLY as its MODE says. On POLY, with the LEAD's
  NOTES on CHORD (KEYS), each plays a chord. The pitch wheel (two semitones) and CC 1 (its VIBRATO) move it; no sustain.

Notes sound only while held. Polyphonic aftertouch swells a note; channel pressure, the whole track. The CCs below
come in on the drones' channel (sustain too); 123 releases the notes of the track whose channel it comes on, 120 (All
Sound Off), on any channel, lets everything go and stops the sequences, as PLAY held, RESTORE after it (the River
sends it before it sends to the FM-1).

| CC | | CC | |
| --- | --- | --- | --- |
| 1 | MOTION | 74 | TIMBRE |
| 91 | SPACE | 11 | SWELL |
| 70 · 71 · 72 | CHOIR · PARTIALS · BREATH | 73 · 75 | ATTACK · RELEASE |
| 76 · 77 | SIZE · DECAY | 78 · 79 | SHIMMER · WARMTH |
| 12 · 13 | BODY · the drone's PRESET | 14 · 15 · 16 | SPARKLE · BLUR · SINK |
| 17 · 18 · 19 | the MIXER's DRONE · GLINT · BASS | 80 | FREEZE (64 and up) |
| 120 | all sound off, any channel: everything let go, the sequences stopped (PLAY held again: RESTORE) | 123 | release the notes of the track on that channel |

**Program Change** 0 to 15, on the drones' channel, loads scenes 1 to 16, as SCENES' MORPH and LOAD say (NEW SHARD,
no slot, has none).

**MIDI learn:** turn a setting, hold GLO, and move a knob on your controller (a CC on the drones' channel): from then on
that CC turns that setting (CC 21 · SINK). FRASIL learns 8 at most, the oldest replaced, and keeps them with the
settings. The LEAD's settings are not learned: the header says MIDI LEARN, NOT ON LEAD; nor is TRANSPORT. A learned CC
comes before the table's (SWELL's 11 and FREEZE's 80 too), but for 64, 120 and 123, which keep their jobs. A macro
learns its CC the same way: turn it on MACROS, then hold GLO and move the knob (section 10). A CC moves one thing,
the macro or the setting it learned last.

MIDI clock drives the arpeggiators, the three sequences and GLINT's delay (with CLOCK on AUTO, MIDI II's K4: on
INTERNAL it is not taken, nor the transport). Start resets the grid, and starts the sequences from their first steps.
With no clock coming in, PLAY does the same when it starts the transport, or is held (section 4); while one comes in,
PLAY leaves its beats as they are. The clock's tempo is followed smoothly: GLINT's delay holds steady, and a change of
tempo settles within a bar or two.

The DAW's transport is followed too (GLO, MIDI II's K2, **TRANSPORT**: FOLLOW). Stop stops the three sequences and
MIDI's, and the arpeggiators wait; the drones, and what the keys hold or latch, sound on. Continue goes on from where
Stop left them, not from the top. Song Position (the DAW started mid-song, or looping) puts each sequence on the step
it would be on had it played from the start: a step under way stays silent until the next. TEMPO ONLY: the clock leads
the tempo, Start, Stop, Continue and Song Position are not taken. Kept through power-off. Over USB; the TRS input
takes no Song Position.

A PERFORM page (section 13) or a Learn page (section 3) talks with the FM-1 in SysEx over USB. Without one, the FM-1 sends none of it.

**MIDI OUT.** Turn SELECT one step past the LEAD, to **MIDI**: the header turns violet, and the keys send MIDI notes
over USB to your computer. They play nothing on the FM-1, and what already plays goes on: latch a drone, select MIDI,
and play an instrument in your DAW over it. A note goes out as hard as you tap; pressing into a held key sends its
pressure (aftertouch). With HARMONY OFF, each key sends its own note; KEYS has a HARMONY and NOTES of its own for chords (below). ENV says
NOT AVAILABLE FOR MIDI. A note always ends on the channel and the octave it started on, whatever you change while you hold it.

![The play page with MIDI selected: the header violet, MIDI at its right; the drones in the river; TRACK MIDI, CHANNEL 1 and RETURN 100 % at the bottom](img/screen-midi.png "SELECT one step past LEAD")

| Button | Page | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| EDIT | MIDI OUT | CHANNEL (1 to 16) | OCTAVE (−3 to +2) | VELOCITY (SOFT, NORMAL, HARD, FIXED: 100) | PRESSURE (OFF, CHANNEL, POLY) |
| EDIT | MIDI CC, MIDI CC II | CC 20 (0 to 127) · CC NUMBER (0 to 119) | CC 21 · CC NUMBER | CC 22 · CC NUMBER | CC 23 · CC NUMBER |
| HOME | KEYS | HARMONY (OFF, ON) | NOTES (SINGLE NOTE, CHORD) | | |
| ENV | MIDI ENV | NOT AVAILABLE FOR MIDI | | | |
| ARP | MIDI ARP, MIDI ARP II, MIDI ARP III | ARP (OFF, ON) · CHANCE · VELOCITY (AS PLAYED, 1 to 127) | MODE · LATCH | RATE · GATE (5 to 100 %, LEGATO) | RANGE · SWING (OFF, 51 to 75 %) |
| SEQ | MIDI SEQ, SEQ II, SEQ III | SEQUENCE (OFF, ON) · STEP · CHANCE | SEQ LENGTH · NOTE · TRANSPOSE | RATE · LENGTH · UNDO TAKE | GATE · ACCENT |
| GLO | MIDI II | CLOCK OUT (OFF, ON) | TRANSPORT (FOLLOW, TEMPO ONLY) | NOTES OUT (OFF, ON) | CLOCK (AUTO, INTERNAL) |

PRESETS (B) turns its CHANNEL from any page, ALGORITHM (C) its RETURN (below). MIDI has its own octave: OCT− and OCT+
move it while MIDI is selected (at 0 the keys play F3 to G5), and the drones' octave comes back when you leave it.
VELOCITY: NORMAL sends how hard you tap, SOFT more for a light touch, HARD less, FIXED always 100. PRESSURE: CHANNEL
sends the hardest key's as channel aftertouch, POLY each key's own (polyphonic aftertouch), OFF none.

**MIDI CC** (EDIT, twice): K1 to K4 send CCs on CHANNEL, 0 to 127, for your DAW to learn or a synth to follow: CC 20,
21, 22 and 23 at first, each at 64 when the FM-1 starts. A knob sends only when its value moves: opening the page sends
nothing, nor does a knob at its end. **MIDI CC II** sets the CC each knob sends, 0 to 119. The numbers are kept with the
settings, the values are not. Sent back to FRASIL FM-1 on the drones' channel within a second of a turn, they move
nothing on FRASIL.

![MIDI CC: CC 20 at 70, CC 21 at 64, CC 22 at 64, CC 23 at 62, the last turned lit; above, the keys and USB as on MIDI OUT](img/screen-midi-cc.png "MIDI selected, EDIT twice")

KEYS, on MIDI, is HOME's second page: K1 HARMONY, K2 NOTES; K3 and K4 stay empty, the keys sounding only while held
(the strip says HOLD). HARMONY OFF, the default: each key sends its own note, as played. HARMONY ON: the key sends the
scale's note at or below it. NOTES CHORD: the chord CHORD builds on that note (HARMONY's ROOT, SCALE, CHORD, VOICING),
all its notes sent on MIDI's CHANNEL at the key's velocity, each ended when you let go. NOTES to CHORD with HARMONY OFF
turns HARMONY ON too. Hold SEL and tap a key: one note, whatever NOTES says. With MIDI's SEQUENCE ON, a key is one
note: CHORD shows in slate with (NOT ON SEQ) under it. With MIDI's ARP ON, a chord's notes go into its arpeggio. While
MIDI plays chords, the header says CHORD · MIDI. HARMONY and NOTES are kept like the other tracks' KEYS (section 5).

![KEYS on MIDI: HARMONY ON, NOTES CHORD, CHORD · MIDI in the header; the strip with HOLD and a chord's three notes lit in violet](img/screen-keys-midi.png "HOME, twice, on MIDI")

The strip shows the notes sent to the computer (a chord's notes each), those held rising as you press, their range under them, the last
note sent and its velocity, and USB: violet while a computer listens, grey when none does.

![MIDI OUT: CHANNEL 1, OCTAVE 0, VELOCITY NORMAL, PRESSURE CHANNEL; above, the keys F3 to G5 as lines, three held as violet bars, the last note G4 at velocity 64, USB in a violet box](img/screen-midi-out.png "MIDI selected, EDIT")

On the computer the FM-1 is FRASIL FM-1, an audio input (FRASIL's sound) and a MIDI device. In Logic Pro, a software
instrument track selected plays from every MIDI input and channel; choose FRASIL FM-1 as the audio input to record
FRASIL beside it. In Ableton Live, turn Track on for the FRASIL FM-1 input (Settings, Link, Tempo & MIDI), and set a
MIDI track's MIDI From to it. Don't send the notes back to FRASIL: a DAW track sending MIDI out to FRASIL FM-1 would
play the drones too (set it elsewhere, or DRONE CH to OFF).

**Its ARP and SEQ** are GLINT's, on FRASIL's beat, their notes out on CHANNEL: hold a chord on ARP, its notes go out
one by one (LATCH: on after you let go; ARP held turns it). SEQ plays up to 32 steps with PLAY, from the top with
FRASIL's sequences; REC on MIDI records into it, LIVE (on the playhead, while it plays), then STEP (at STEP, LENGTH
long, then on), then off; OCT− and REC on its pages: CLEAR; UNDO TAKE turned twice. STOP, RELEASE ALL and CUT end every
note they sent.

**For an instrument in your DAW**, MIDI ARP II and III shape the arpeggio's notes. GATE: how long each note lasts, 5 to
100 % of its step (50 % at first), then LEGATO: each note held until the next one starts, for a mono synth's glide.
SWING: every second step later, 51 to 75 % (66 %: a triplet's lilt). VELOCITY: AS PLAYED (how hard you tapped, through
MIDI OUT's VELOCITY), or one value for every note, 1 to 127. Each scene keeps them.

![MIDI ARP: ARP ON, MODE UP, RATE 1/8, RANGE 2 OCT; above, the notes going out, rising](img/screen-midi-arp.png "MIDI selected, ARP")

![MIDI ARP II: CHANCE 100, LATCH ON, GATE 30 %, SWING 58 %](img/screen-midi-arp-ii.png "MIDI selected, ARP twice")

![MIDI SEQ II: STEP 1, NOTE C4, LENGTH 1 STEP, ACCENT ON; above, the steps and the playhead; CLEAR [OCT−] + [REC] beside the title](img/screen-midi-seq.png "MIDI selected, SEQ twice")

**RETURN.** With your DAW's audio output on FRASIL FM-1, its instrument plays through the FM-1's speaker and
headphones. On MIDI, ALGORITHM (C) sets that sound's level, 0 to 100 % (as sent). Nothing coming back, nothing changes.
While it comes back, MIXER shows it as a fifth fader, ALGORITHM turning it there too.

![RETURN 72 %, large, as ALGORITHM turns it on MIDI; C RETURN 72 % at the bottom too](img/screen-midi-return.png "MIDI selected, ALGORITHM")

**CLOCK OUT** (GLO, MIDI II): MIDI clock out at 24 a beat, TEMPO's (or the clock FRASIL follows), Start and Stop with
PLAY's sequences (a DAW's Continue goes out as Start). OFF at first. **TRANSPORT** (K2) is the MIDI clock's that comes
in (section 12).

**NOTES OUT** (GLO, MIDI II, K3): the notes FRASIL plays by itself go out too, for your DAW to record. GLINT's
arpeggio and sequence on channel 14, SPARKLE's glints on 15, the bass's arpeggio and sequence on 16 (PULSE's strikes
too), each as it sounds: its octave, its velocity, its length. FRASIL's sound doesn't change. Your keys, the drones and
the LEAD stay out of it (your DAW has what it sends). STOP, RELEASE ALL, CUT, a scene loaded and NOTES OUT turned OFF
end every note it sent. OFF at first. In Ableton Live, a MIDI track with MIDI From on FRASIL FM-1, channel 14, records
GLINT's notes. FRASIL's tracks listen on channels 1 to 3 at first: these notes, sent back, play nothing.

![MIDI II: CLOCK OUT ON, TRANSPORT FOLLOW, NOTES OUT OFF, CLOCK AUTO](img/screen-midi-clock.png "GLO, three times")

CHANNEL, OCTAVE, VELOCITY, PRESSURE, RETURN, CLOCK OUT, TRANSPORT and NOTES OUT are kept with the settings; MIDI's
arpeggio and sequence with each scene stored. At power-on the DRONE is selected. MIDI is in no shard, and PERFORM's LIVE
doesn't hear it: your DAW records it.

---

## 13. PERFORM

**PERFORM** (https://perform.frasilsynth.com/, Chrome or Edge) shows your play on a large screen as it goes: a
projector on a stage, a filmed performance. Plug the FM-1 into the computer by USB, open the page and press F for full
screen.

The river fills the screen, very large, drawn from what the FM-1 plays. Under it: **LIVE**, what your hand does as
it does it (a page opened, a knob turned and its value, a scene loaded, the keys played, a button), then gone, leaving
room for the next; the **LFOs**, each its shape, a glint where it is and what it moves, in its track's colour; and
the effects drawn rather than their numbers: **CLOUD**, **LOFI** (its MEDIA: the cassette, the record, the dial, the handset) and **FILTER** (its curve), dim while
off, lit a moment while you turn one of their settings.

**The first screen:**

- **ENTER YOUR ARTIST NAME**, if you like: it shows under the scene's name, after BY. The browser remembers it.
- **FM-1 AUDIO** or **COMPUTER AUDIO**: where you hear it. FM-1 AUDIO, the FM-1's own speaker or jack, as always.
  COMPUTER AUDIO plays the FM-1's USB audio through the computer's speakers (the browser asks once to use it, an audio
  input: allow it), and quiets the FM-1's own output while the page is connected. SPK/JACK itself doesn't change:
  once the page lets go, or 5 seconds after it is last heard, the FM-1 sounds as SPK/JACK says.
- **CONNECT**: the page finds the FM-1 (the browser asks once to allow MIDI: allow it), and the river comes up.
  **DEMO**, without an FM-1: FRASIL's factory scenes play in the browser, with sound, an AUTO hand turning the knobs
  and changing the scene.

**The header**, at the top: the logo, the scene's name, and at the right the transport: DR, GL and BS, the first three
tracks, each a glowing play triangle while it plays (the drones: a chord latched or held, or their sequence running;
GLINT: its arpeggio going or its sequence running; the bass: its note, its arpeggio or its sequence), a dim square while
it is stopped. Under each, where its notes come from: ARP or SEQ, else LATCH or HOLD (KEYS' LATCH). On an FM-1 with the
LEAD (FRASIL 3.3 and later), LD follows them, lit while a LEAD key is held, nothing under it. PERFORM's LIVE sends the
LEAD too: the listeners hear it.

| Key | What it does |
| --- | --- |
| **H** | hides the header: the logo glides to the centre, the transport to the right. Again: back |
| **F** | full screen |
| **ESC** | back to the first screen |
| **← →** (DEMO) | the scene |
| **TAB**, **1–4**, **↑ ↓** (DEMO) | the page, its knob, turning it (the wheel too; SHIFT faster) |
| **K**, **SPACE** (DEMO) | the keys' notes; AUTO on or off |

The FM-1 says nothing until a page asks: the page says HELLO (SysEx) every 2 seconds, and the FM-1 answers with what
it plays, some 18 times a second. Unheard for 5 seconds, it goes quiet again. It costs the sound nothing measurable.
FRASIL 2.5 is the first with PERFORM: an earlier one doesn't answer (NO ANSWER · THIS FM-1 NEEDS FRASIL WITH
PERFORM).

**The FM-1's PERFORM page** (HOME, sixth page): Perform's DREAM view in small, a ring for each drone voice, fire from
below for the bass. Without Perform open, it says where to find it, and the keys play as ever. With Perform open, on
this page the keys play the light, on the FM-1's screen and on Perform's, and sound nothing: Perform turns to DREAM.

- **A white key:** a spark where its note sits (C at the top, higher notes further out) and its ripple. Press in:
  brighter, wider. Held: it pulses again.
- **The black keys,** from the left: Perform's eight palettes, crossing over 2 seconds (the name top right). The same
  key again: FIRE AND ICE, as at the start. The **ninth**: FREEZE, the picture still (the sound goes on).
- **K1–K4:** TRAILS, SPIN, GLOW, SIZE. In the middle, the picture as it comes. With OCT− or OCT+ held, the macros
  as on every page, their name at the foot of the picture.

MIDI's notes, the hands and the buttons work as ever; HOME, or closing Perform, gives the keys their sound back. The
palette, FREEZE and the four knobs stay until power-off, in no scene.

![PERFORM with Perform open: rings in ROSE AND ELECTRIC BLUE, a spark and its ripple](img/screen-perform.png "HOME, six times")

---

## 14. The lights

| Light | Means |
| --- | --- |
| Keys, bright | the roots of the latched drones, and the keys held |
| Keys, faint | the scale's notes |
| Keys, GLINT with the arpeggio on | faint: the arpeggio's notes. Bright: the one sounding, for as long as it sounds |
| Keys, a sequence on | bright: the note playing. Faint: the scale's notes |
| Keys, BASS | bright: the bass's note. Faint: the scale's notes |
| Keys, SAVE held | the white keys, the scenes: bright, the current one; faint, the slots that hold a scene |
| Keys, EDIT held | F♯, G♯ and A♯ of the lowest octave at half light, the group on screen bright; every other key dark |
| Keys, MACROS or MACROS II | faint: the keys that hold something. Bright: those whose setting is at the key's value. Every other key dark |
| Keys, PERFORM with Perform open | faint: the white keys and the first nine black ones. Bright: the palette picked, FREEZE while on, the keys held |
| The function buttons, faint | always: their names stay readable in the dark |
| The page's button, bright | the page on screen |
| SAVE, bright | the sound differs from the scene's (SCENES says CHANGED) |
| LFO | faint as the others while an LFO runs; fainter, as PLAY, while none does |
| ARP, a flash | each step the selected track's arpeggio plays, while its ARP pages are not on screen |
| ARP, fainter | the DRONE or the LEAD selected: neither has an arpeggio |
| SEQ, a flash | each step the selected track's sequence plays (the drone's too), while its SEQ pages are not on screen |
| PLAY | faint; bright while it plays: while a sequence runs (or an arpeggio plays) when one is on, else while anything is held. It goes out the moment you stop, the sound fading on as it does |
| REC | the faintest, as PLAY (brighter, red, it read as recording); while a sequence records: lit on STEP, flashing on the sequence's beats (as the metronome counts them, from its first step), twice as quick as OCT, on LIVE; flashing on the four counts of COUNT-IN |
| OCT− and OCT+ | faint, a little brighter on the beat: MIDI clock when one comes in, else TEMPO (GLOBAL, K1) |
| FX, bright | one of FX's pages is on screen, or FREEZE is on |
| ENV, bright | the track's envelope on screen, and SWELL while you hold it (until it has come back down) |

---

## 15. Troubleshooting

**No sound:** turn MASTER up, and tap a key: drones need a tap to start. Check the drone's mix (HOME, K1–K3) and the
MIXER. Look at the header's colour: orange, the keys play BASS; ice blue, GLINT; rose, the LEAD. Turn SELECT back to
DRONE.

**The buttons open another track's pages:** EDIT, ENV, ARP, SEQ and REC follow the track SELECT picks; the header's
colour says which. Turn SELECT, or hold OCT− and turn it to change the keys without leaving the page: the header then
says the keys' track over the other's page, a white band titled BASS ADSR.

**ARP says NOT AVAILABLE FOR DRONE:** the drone has no arpeggiator. Select GLINT or BASS, or use the drone's sequence
(SEQ).

**ARP or SEQ says NOT AVAILABLE FOR LEAD:** the LEAD has no arpeggiator and no sequence. Select another track.

**ARP or SEQ shows only its ON/OFF:** it is OFF. Turn K1 ON and its pages appear; the other one turns OFF.

**Everything went silent:** PLAY held, or tapped twice quick, lets everything go; OCT− held and PLAY (CUT) silences
it at once. Hold PLAY again, or tap it, before you play anything else: RESTORE brings back what it let go. A single
tap while something plays does not let the drones go: it starts and stops the sequences and the arpeggios.

**The bass, GLINT, MIDI or the drones play other notes than the keys:** TRACKS LINK moves them with the drone or the
bass (HOME, fifth page, section 5). Turn the track to NO LINK.

**LATCH doesn't change:** turned OFF it lets that track's notes go, so it takes a second detent the same way within 2
seconds (LATCH, TURN AGAIN smaller beside it).

**SELECT doesn't move:** a recording is running (RECORDING, REC: OFF beside it). Tap REC until it is OFF, or leave the
track's SEQ and ARP pages.

**No CLEAR on SEQ III:** it is OCT− held and REC, on the track's SEQ pages.

**A CC from a controller moves another setting than the table's:** it was learned (section 12). Learn it again onto
the setting you want.

**Crackles or a voice dropping out:** when the load passes 82 %, or a render runs over its time, FRASIL lightens the
sound one step (fewer drone partials, then fewer voices, each faded out, not cut), and gives a step back after a calm
that doubles each time it fails (4 s, 8, 16, up to 64 s) and while the load is at most 75 %. A small dot by the track's
name, for 3 seconds, says it did. The CPU line at the bottom of the screen shows the load, yellow from 85 %, red from
92 % (section 3); GLOBAL's header says it too. Fewer voices, or SHIMMER at 0, give it room.
If the screen lags with a heavy scene, ANIMATIONS LOW (GLO, SCREEN) keeps it quick (the sound comes first either way:
it takes no load from it).

**Pale colours, no reds, or a blank screen:** a newer FM-1, with the M-VAVE logo under its screen, needs FRASIL 3.5 or
later: it sets that screen up as M-VAVE's firmware does.

**The installer doesn't find the FM-1:** use Chrome or Edge, allow MIDI when asked, and close other programs that
use the FM-1's MIDI port.

**PERFORM doesn't find the FM-1:** as for the installer; for COMPUTER AUDIO, allow the audio input too. NO ANSWER: the
FM-1 needs FRASIL 2.5 or later. THIS COMPUTER PLAYS THROUGH THE FM-1: the computer's sound output is the FM-1 itself,
and COMPUTER AUDIO would play back into it: pick the computer's own speakers as its output, or choose FM-1 AUDIO.

**The River says UPDATE FRASIL:** shards go only into an FM-1 that runs FRASIL 3.1 or later. Install it (section
1), then send again.

**The FM-1 doesn't start after an install:** hold OCT− while you switch it on, then install again, or put the
official firmware back.
