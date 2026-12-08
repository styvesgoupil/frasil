/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Styves Goupil */
/* FRASIL's sound engine: up to 8 drone voices, each three layers (CHOEUR: detuned saws or pulses through a
 * low-pass; PARTIELS: additive partials that drift on their own, a formant; SOUFFLE: noise or grains through
 * resonators tuned to the note), their slow drift (MOTION) and a tide on the timbre, then warmth, the NUAGE reverb
 * and a soft limit.
 *
 * Threads: the main loop calls frasil_set and the note functions (the notes are queued); the audio interrupt calls
 * frasil_render. Nothing here plays by itself: a voice sounds because a note was played and stops when it is
 * released. */
#pragma once
#include <stdint.h>
#include "nuage.h"
#include "glint.h"
#include "bass.h"
#include "lead.h"                        /* (FRS_LEAD: the app's builds, card #144) */

#define FR_NV 8

typedef struct {
    /* the layers */
    float choir, partials, souffle;      /* levels 0..1 */
    float timbre;                        /* brightness of all three, 0..1 (0.5 neutral) */
    float detune;                        /* CHOEUR: the saws' spread, 0 .. 40 cents */
    float cutoff;                        /* CHOEUR: low-pass, 0..1: 1 .. 40 harmonics */
    float tilt;                          /* PARTIELS: 0 bright .. 1 dark */
    float odd;                           /* PARTIELS: 0 all harmonics .. 1 odd ones only */
    float stretch;                       /* PARTIELS: 0 harmonic .. 1 bell-like */
    float resonance;                     /* SOUFFLE: 0 air .. 1 glass */
    float color;                         /* SOUFFLE: the resonators' ratios, harmonic .. odd .. bell */
    /* the voices' shape */
    float attack, release;               /* 0..1: 5 ms .. 30 s; 50 ms .. 60 s (past 1 on a scene's MORPH, up to its
                                          * 2:00: params.c u7_env) */
    float pressure;                      /* how much pressure swells and opens a voice, 0..1 */
    float velocity;                      /* how much velocity sets a voice's level, 0..1 */
    float spread;                        /* the voices across the stereo field, 0..1 */
    /* motion */
    float motion, motion_rate;           /* drift: depth, speed (0 slow .. 1 fast) */
    float tide, tide_rate;               /* the tide on the timbre: depth, speed (one turn 5 min .. 10 s) */
    /* out */
    float drive;                         /* warmth, 0..1 */
    float mix;                           /* reverb, 0 dry .. 1 wet */
    float tune;                          /* semitones, -1..1 */
    float a4_l2;                         /* the reference, log2 of A4 over 440 Hz (0: 440; the FM-1's TUNE A4, 415 .. 466
                                          * Hz, the device's): on every voice's frequency, with TAPE SPEED (br_pk) */
    float pump_drone, pump_bass, pump_glint;   /* PUMP: how deep each track ducks on the beat, 0..1 */
    float pump_rel;                      /* the share of the period it takes to come back, 0.1 .. 1 */
    float pump_att;                      /* how long it takes to go down, seconds */
    float pump_off;                      /* where in the period it goes down, 0..1 */
    float comp_thr;                      /* MASTERING: the threshold, dB (-40 .. 0) */
    float comp_ratio;                    /* 1 (off) .. 20 */
    float comp_rel;                      /* its release, seconds */
    float comp_gain;                     /* the make-up gain, linear */
    float mx_drone, mx_bass, mx_glint, mx_cloud;   /* MIXER: each track's level (1 as it is), the cloud's return */
    /* the layers' second pages */
    float ch_shape;                      /* CHOEUR: each saw toward a pulse, 0 saw .. 0.5 square .. 1 a narrow pulse */
    float ch_interval;                   /* CHOEUR: the centre saw's frequency over the note's (1, 0.5, 1.5, 2) */
    float ch_reso;                       /* CHOEUR: the filter's peak, 0 none (Q 0.5) .. 1 (Q 20) */
    float ch_soft;                       /* CHOEUR: its wave softened, 0 as SHAPE makes it .. 0.5 integrated once (the
                                          * square a triangle) .. 1 twice (near a sine) */
    float pa_evolve;                     /* PARTIELS: their levels wandering, beyond MOTION's, 0..1 */
    float pa_beat;                       /* PARTIELS: each one pulsing at its own pace, 0 none .. 1 deep and quick */
    float pa_formant;                    /* PARTIELS: a formant's place, log2 of the harmonic, 0 .. 3 */
    float pa_peak;                       /* PARTIELS: how strong, 0 none .. 1 the harmonic there alone */
    float br_grain;                      /* SOUFFLE: the noise, 0 a hiss .. 1 sparse grains */
    float br_pitch;                      /* SOUFFLE: the resonators' frequencies over the note's (0.5 .. 4) */
    float br_tone;                       /* SOUFFLE: the noise's colour, -1 dark .. 0 white .. 1 bright */
    float br_air;                        /* SOUFFLE: the noise itself beside the resonators, 0..1 */
    float fullness;                      /* the whole drone, 1 as its settings are, down to thin (less detune, fewer
                                          * partials, little breath, narrower, less warmth, its body high-passed) */
    float sink;                          /* GENERATIVE FX's SINK: everything under, a low-pass on the whole mix,
                                          * 0 none .. 1 (some 120 Hz) */
    float tape_l2, time_l2;              /* LOFI TAPE II's TAPE SPEED, log2 of its factor (0: X1, -1 an octave down and half
                                          * as fast): tape_l2 on every voice's frequency (DRONE's, GLINT's, BASS's), time_l2
                                          * on their times (envelopes, GLIDE, MOTION's drift, the tide, the sways, AUTO
                                          * VIB, the tape's wow and flutter); time_l2 0 while a clock leads (the pitch
                                          * alone). Not the cloud, not the delay: they run in real time */
    nuage_params_t rev;
    glint_params_t glint;
    bass_params_t bass;
#if FRS_LEAD
    lead_params_t lead;                  /* LEAD (lead.h): the app's builds alone (FRS_LEAD) */
#endif
    int ch_type;                         /* CHOEUR: the filter, 0 low-pass, 1 band-pass, 2 high-pass */
    /* (after rev: none of these glide as the floats before it do; the effects make their own way between settings)
     * MASTER EQ (after SINK, before MASTERING): on; its LOW and HIGH shelves' and its MID bell's gains (dB), their
     * frequencies (Hz), the bell's Q */
    int eq_on;
    float eq_low, eq_mid, eq_high, eq_lowf, eq_midf, eq_q, eq_highf;
    /* MASTER FILTER (12 dB an octave, on the tracks chosen, where PUMP's gains are): 0 off, 1 low pass, 2 high pass;
     * its cutoff (Hz) and Q. LOFI TAPE (after it): its MEDIA (0 off, FR_TAPE: the tape as it ever was, FR_VINYL, FR_AM:
     * card #99, FR_PHONE: card #218), its saturation and its wobble 0..1. Their tracks: bits, 1 the
     * drones and the cloud, 2 GLINT, 4 BASS. LOFI TAPE II: the flutter's rate (Hz; 5, 7.3 until TAPE SPEED), the tone (times the
     * cutoff its saturation leaves: 1 as it was), the hiss 0..1 (0 none; VINYL's crackle, AM's static, PHONE's line hiss
     * and hum) and the dropouts 0..1 (0 none) */
    int fl_type, fl_tracks, tp_on, tp_tracks;
    float fl_cut, fl_q, tp_sat, tp_wobble, tp_flutter, tp_tone, tp_noise, tp_dropout;   /* (tp_flutter 5 Hz since TAPE
                                                                                       * SPEED) */
    /* ROUTING: the filter and the tape before the cloud (each track through it, the cloud fed what comes out, its
     * return as it is) or after it (0, the tracks as they sound, DRONE's with the cloud's return); PUMP on the cloud's
     * return. The pans (-1 left .. 1 right, a balance): the drones, GLINT, BASS, the cloud's return */
    int fl_pre, tp_pre, pump_cloud;
    float pan[4];
    int a_line;                          /* ATTACK's shape (card #122): 0 CURVE (as ever), 1 LINE: each voice's gain (the
                                          * envelope's square) straight up to the top over ATTACK's time */
} frasil_params_t;

/* RBJ's cookbook at the rate (dsp.h BR_FS): kind 0 a low shelf, 1 a bell (its Q), 2 a high shelf (slope 1); c: b0 b1
 * b2 a1 a2 (a0 divided out). MASTER EQ's, and its curve on the screen */
void frasil_eq_coefs(int kind, float hz, float db, float q, float *c);
float frasil_tape_drag(void);            /* LOFI TAPE's drag under way: how much slower at its deepest (0.02 .. 0.08 times
                                          * WOBBLE), 0 none */
float frasil_tape_speed(void);           /* LOFI TAPE's speed now, 1 as it should run (its wow, flutter and hiccups: the
                                          * screen's reels; VINYL's record, its wow); 1 while it is off, and on AM and
                                          * PHONE */
#define FR_TAPE 1                        /* LOFI TAPE's MEDIA (frasil_params_t's tp_on; card #99) */
#define FR_VINYL 2
#define FR_AM 3
#define FR_PHONE 4                       /* (card #218) */
int frasil_tape_medium(void);            /* the one sounding (its mix in or coming), 0 none */
float frasil_tape_signal(void);          /* AM's signal now, 1 at full, less in its fades (the dial's lamp); PHONE's line,
                                          * 1 at full, less as it drifts, near 0 while it is cut (the handset's light);
                                          * 1 else */

void frasil_init(float fs);                       /* at the rate fs (Hz): the FM-1's 44.1 kHz, up to dsp.h BR_FS_MAX */
/* the rate the engine runs at: a constant on the FM-1 (as dsp.h has it), else the one frasil_init was given */
#if defined __PI32V2__ || defined FRASIL_FS_CONST
#define FRASIL_FS 44100.0f
#else
float frasil_rate(void);
#define FRASIL_FS frasil_rate()
#endif
void frasil_reset(void);                         /* everything as at power-on (frasil_init to follow): for a platform
                                                  * that starts its engine again (the FM-1 never does) */
/* the running state Perform LIVE tells a listener (card #131, brlive.h): the generators, the tide, PUMP's and the
 * tape's phases, the notes queued for the next block, each voice sounding (its drift, envelope, pressure, phases), the
 * bass, the cloud's sway, GLINT's draws. Not the buffers (the cloud, the echoes, the tape), nor a filter's state: a
 * voice loaded starts them from nothing, as the same on every engine. Saving: the main loop's (frasil_renders around
 * it: a block rendered meanwhile, again); loading: between two blocks, frasil_skip_done after it */
#include "brlive.h"
void frasil_lv(br_live *c);
void frasil_live_done(void);                     /* after a load: the settings set heard at once (no glide) */
uint32_t frasil_renders(void);                   /* the blocks begun (the audio interrupt's: a save's check) */
void frasil_set(const frasil_params_t *p);        /* main loop */
uint32_t frasil_ev_room(void);                   /* main loop: the events more the voices take before the next block
                                                  * (past them, dropped: TRACKS LINK's many at once, core.c lk_drones) */
void frasil_note_on(int note, float vel);        /* main loop: vel 0..1 */
void frasil_note_off(int note);
void frasil_all_off(void);
void frasil_pressure(int note, float p);         /* 0..1; note -1: every voice (channel pressure) */
void frasil_swell(float s);
/* GLINT, the icy glints over the drones (glint.h): never latched */
void frasil_glint_on(int note, float vel);
void frasil_glint_off(int note);                 /* note -1: every glint */
void frasil_click(int accent);                   /* main loop: the metronome's tick (accent: the bar's first) */
void frasil_glint_pressure(int note, float p);
/* BASS, one deep note under the drones (bass.h): held until let go; a new note glides from the last */
void frasil_bass_on(int note, float vel);
void frasil_bass_off(void);
void frasil_bass_pressure(float p);
void frasil_bass_pulse(float gap);       /* PULSE: the note let go for gap seconds, then again from its ATTACK */
void frasil_bass_retune(int note, float vel);   /* the note sounding to this one, not struck (PULSE strikes it) */
#if FRS_LEAD
/* LEAD over everything (lead.h): MONO one note, legato gliding there from the note sounding, not struck; POLY a voice
 * a note */
void frasil_lead_on(int note, float vel, int legato);   /* MONO's */
void frasil_lead_off(void);              /* every voice let go */
void frasil_lead_poly_on(int note, float vel);   /* POLY's: a voice struck on the note, let go */
void frasil_lead_poly_off(int note);
void frasil_lead_pressure(int note, float p);   /* note -1: MONO's voice */
void frasil_lead_mod(float m);            /* the mod wheel, 0..1 */
void frasil_lead_bend(float semis);       /* the pitch wheel, semitones */
void frasil_lead_view(lead_view_t *v);
float frasil_lead_meter(void);           /* the LEAD's recent peak, 0..1, as frasil_meters' (MIXER's K4) */
#endif
/* PUMP's beat, from the main loop as often as it likes: where in its period the beat is now (0..1) and how far it
 * moves a sample (0: no pump); the render follows it */
void frasil_pump(float phase, float inc);
void frasil_render(int32_t *lr, uint32_t n, float gain);   /* audio interrupt: n frames (a multiple of 64), 24-bit;
                                                           * gain 0..1 (MASTER) */
void frasil_panic(void);                         /* silence now */
void frasil_cut(void);                           /* CUT: everything silent within two blocks, the tails too */
void frasil_silence(void);                       /* silence now, the glints, their echoes and the cloud's tail too (not
                                                  * on the FM-1) */
#ifndef __PI32V2__
void frasil_skip(uint32_t ms);                   /* ms without a render (frs_skip_to's, not on the FM-1): what the brain
                                                  * sent taken, the drones' and the bass's notes kept, the tide's turn */
void frasil_skip_done(void);                     /* a skip over: the settings where they are, no glide at the next block */
/* an outside input into the cloud (frs_render_in's, not on the FM-1): the next frasil_render's n frames, left and
 * right, added to what the tracks send it, before its diffusion (FREEZE holds it, SHIMMER takes it up); 0, none. Read
 * in that render alone */
void frasil_cloud_in(const float *l, const float *r);
void frasil_cloud_clear(void);                   /* the cloud emptied, the next render fading its return out (no
                                                  * click); its settings kept (frs_cloud_clear's, not on the FM-1) */
/* main loop, every millisecond (frs_stop_all's, card #255; not on the FM-1): every track stopped (off) or not. Told,
 * LOFI's medium stops as they stop (VINYL's record slowing to a stand, the others faded out: nothing comes off it, its
 * own sound none) and turns again as one plays or a note is struck on them; never told, as before it */
void frasil_tracks_off(int off);
#endif
/* the load: 0 everything; 1 .. 3 fewer partials, then fewer voices (the oldest released first). From the
 * platform's overload hook, and back to 0 as the load allows (the main loop). FR_SHED_TOP the lightest: with the LEAD
 * (FRS_LEAD: the FM-1's and the SMK-37's) three steps more (card #144, admin #653: a heavy scene with the LEAD POLY,
 * 98 % at 5, LOFI TAPE on 106 %: every render over, every other half lost), the drone alone down to a voice (frasil.c
 * SHED_NV) */
#if FRS_LEAD
#define FR_SHED_TOP 8
#else
#define FR_SHED_TOP 5
#endif
void frasil_shed(int level);
int frasil_shed_level(void);
/* where the render's time goes: a clock (a free-running count; 0 none) it times its parts with, and each part's count
 * so far with the samples rendered (the FM-1's log, app_log_word; tools/perf/fm1_load.py profile) */
enum { FR_PROF_SETUP, FR_PROF_VBLOCK, FR_PROF_CHOIR, FR_PROF_PARTIALS, FR_PROF_BREATH, FR_PROF_VMIX, FR_PROF_TRACKS,
       FR_PROF_CLOUD, FR_PROF_MIX, FR_PROF_GLINT, FR_PROF_BASS, FR_PROF_N };   /* (TRACKS: the warmth, the filter before
                                                                             * the cloud) */
void frasil_profile(uint32_t (*clock)(void));
/* the FM-1 only (after frasil_profile): the clock's ticks a sample of time; a drone voice to come is then weighed first,
 * and room made for it rather than a render running over (frasil.c make_room). Not called: renders as before */
void frasil_budget(float ticks_a_sample);
void frasil_profile_read(uint32_t acc[FR_PROF_N], uint32_t *samples);
#if FRS_STEMS
/* the tracks apart (cards #257, #313: the FM-1's USB audio input in 10 channels, fm1.toml usb_audio_channels): each
 * frame's DRONE, GLINT, BASS and LEAD as the mix takes them (their level, pan and PUMP, GLINT's echoes; before MASTER
 * FILTER, LOFI, SINK, MASTER EQ and MASTERING), and with FR_STEMS_FX the cloud's return after them, FX (its level, pan
 * and PUMP, as the mix adds it: the five pairs sum to the mix before its master effects), pairs of 16 bits at the
 * master's scale and MASTER's gain, into the frames at(off, &run) hands out from p[0] (plat_usb_ch: stride int16s from a
 * frame to the next, run frames before its ring wraps; NULL: nobody records, nothing done). FR_STEMS_TRACKS: 8 channels,
 * DRONE, GLINT, BASS, LEAD (the mix on 1-2 beside them, #257's); FR_STEMS_FX: 10, DRONE, GLINT, BASS, LEAD, FX. Set
 * from the app's loop, a render between (the next render takes it whole); at NULL: none */
#define FR_STEMS_TRACKS 0u
#define FR_STEMS_FX 1u
void frasil_stems(int16_t *(*at)(uint32_t off, uint32_t *run), uint32_t stride, uint32_t layout);
#endif

/* for the screen */
typedef struct {
    int8_t note;                         /* -1: free */
    uint8_t gate;                        /* held (or latched) */
    float level;                         /* the envelope, 0..1 */
    float pressure;                      /* 0..1 */
} frasil_view_t;
void frasil_view(frasil_view_t v[FR_NV]);
float frasil_tide(void);
void frasil_glint_view(glint_view_t v[GLINT_NV]);                  /* the tide now, -1..1 */
void frasil_bass_view(bass_view_t *v);
void frasil_meters(float m[4]);           /* the tracks' recent peaks, 0..1: drones, bass, glints, the cloud */
float frasil_pump_gain(void);             /* the drones' pump gain now, 0..1 (1: no duck) */
float frasil_pump_duck(void);             /* PUMP's duck now, 0..1: each track's gain 1 - 0.95 DEPTH x it */
/* the effects as they sound now, for a platform's screen (not on the FM-1: its own screen reads what it needs), FR_FX
 * floats: LOFI TAPE (0 its mix, 1 its speed, 2 3 4 the wow's, the drift's and the flutter's phases (turns), 5 a drag's
 * depth now (0: none), 6 7 SATURATION and WOBBLE as they sound), MASTER FILTER (8 its mix, 9 its type (0 off, 1 low pass,
 * 2 high pass), 10 its cutoff now (Hz), 11 its Q now, 12 its tracks (bits: 1 the drones and the cloud, 2 GLINT, 4 BASS),
 * 13 before the cloud), MASTER EQ (14 its mix, 15 .. 29 its three biquads now, each b0 b1 b2 a1 a2, a0 divided out),
 * 30 MASTERING's gain reduction now (dB, 0 or less), 31 the output's recent peak (0..1) */
#define FR_FX 32
void frasil_fx_view(float *out);
float frasil_comp_gr(void);               /* the compressor's gain reduction now, dB (0 or less) */
float frasil_out_level(void);             /* the output's recent peak, 0..1 */
