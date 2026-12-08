/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Styves Goupil */
/* The FM-1's pages: each a button's, its four settings on K1 .. K4 (engine/params.c has the settings). Part of the
 * unity build (app.c includes it, after the engine) */

/* the pages: a page button, the track it belongs to (T_ANY: every track's), and the four parameters K1 .. K4 turn; a
 * button with more than one page steps through them, in PAGE_ORDER, those of the selected track. Numbered as they came
 * (PERFORM and the iPad's FM1Remote have the numbers), new ones last */
enum { PG_SON, PG_DRONE, PG_CHOEUR, PG_CHOEUR2, PG_CHOEUR3, PG_PARTIELS, PG_PARTIELS2, PG_SOUFFLE, PG_SOUFFLE2, PG_GLINT, PG_GLINT2, PG_GLINT3, PG_GDELAY, PG_ARP, PG_SEQ, PG_SEQ2, PG_SEQ3, PG_BASS,
       PG_BASS2,
       PG_BASS3, PG_FORME, PG_MOUVEMENT, PG_LFO1, PG_LFO1T, PG_LFO2, PG_LFO2T, PG_LFO3, PG_LFO3T, PG_HARMONY, PG_GENFX, PG_NUAGE, PG_NUAGE2, PG_NUAGE3, PG_FILTER, PG_TAPE, PG_PUMP, PG_PUMP2, PG_GLOBAL, PG_GLOBAL2,
       PG_MASTER, PG_EQ, PG_EQ2, PG_MIXER, PG_SCENES,
       PG_BSEQ, PG_BSEQ2,
       PG_ROUTING, PG_SCREEN,
       PG_BARP, PG_BSEQ3, PG_BDRIVE,
       PG_CSEND,
       PG_ARP2, PG_BARP2,                /* ARP II: CHANCE, LATCH (3.0) */
       PG_DSEQ, PG_DSEQ2, PG_DSEQ3,      /* the drone's sequence */
       PG_NOARP,                         /* ARP with DRONE selected: NOT AVAILABLE FOR DRONE */
       PG_KEYS,                          /* HOME's second: the selected track's HARMONY, NOTES, LATCH, STACK */
       PG_RECORD,                        /* GLO's last: METRONOME, COUNT-IN, TUNE A4, USB AUDIO */
       PG_SAVE, PG_SAVEAS,               /* SAVE: LOAD or SAVE; WHAT, INTO (app.c) */
       PG_TAPE2,                         /* LOFI TAPE II: TAPE SPEED, TONE, NOISE, DROPOUT (skipped while TAPE is off) */
#if FRS_LEAD
       PG_LEAD, PG_LEAD2, PG_LDELAY,     /* LEAD's (card #144, the SMK-37's alone for now): EDIT's three, */
       PG_LADSR, PG_LNOARP, PG_LNOSEQ,   /* ENV's, ARP's and SEQ's (NOT AVAILABLE FOR LEAD); (MIXER II gone: its
                                          * level MIXER's K4, admin #744; its load the CPU line) */
       PG_LEAD3,                         /* EDIT's LEAD III (MODE, DETUNE, BREATH, DRIVE), after LEAD II */
       PG_LFENV,                         /* ENV's LEAD FILTER: FILTER ENV's own ADSR, after LEAD ADSR (admin #619) */
#endif
#if FRS_MIDI_OUT
       PG_MOUT,                          /* MIDI's (card #164): EDIT's MIDI OUT; ENV's NOT AVAILABLE FOR MIDI; its ARP and */
       PG_MNOENV, PG_MARP, PG_MSEQ,      /* SEQ (card #169: app/mseq.c), as GLINT's, their second and third pages last, */
       PG_MARP2, PG_MSEQ2, PG_MSEQ3,     /* then GLO's MIDI II (CLOCK OUT). The FM-1's own: past the River's */
       PG_MIDI2,                         /* (NPAGES_RIVER: the schema's) */
       PG_MARP3,                         /* MIDI ARP III (card #172): VELOCITY, after MIDI ARP II */
#endif
       PG_LINK,                          /* HOME's TRACKS LINK (card #212), after CLOUD SEND: the FM-1's own, as MIDI's */
       PG_MACRO, PG_MACRO2,              /* LFO's MACROS and MACROS II (card #317), after LFO 3 TARGETS: the FM-1's own */
       PG_VISUALIZER,                    /* HOME's VISUALIZER (card #321), its last before the logo (PAGE_ORDER): the
                                          * whole screen, the FM-1's own (ui.c vz_scene); MACROS' numbers kept */
       PG_PERFORM,                       /* HOME's PERFORM (card #96), after TRACKS LINK in HOME's round (PAGE_ORDER): the
                                          * FM-1's own (app.c pvs); the VISUALIZER's number kept */
#if FRS_MIDI_OUT
       PG_MCC, PG_MCC2,                  /* MIDI's EDIT, after MIDI OUT: MIDI CC, MIDI CC II (card #333); last, the */
#endif                                   /* numbers before them kept */
       NPAGES };
#if FRS_MIDI_OUT
#define NPAGES_RIVER PG_MOUT             /* the pages the schema tells (app.c schema_write): MIDI's are the FM-1's alone */
#else
#define NPAGES_RIVER PG_LINK
#endif
#define T_ANY (3u + FRS_LEAD)            /* (LEAD the fourth track, 3, with FRS_LEAD) */
#define K_ARP (NPARAM + 1u)              /* K1 of ARP and SEQ: ON, OFF, over the track's PLAYS (app.c ways_turn) */
#define K_SEQ (NPARAM + 2u)
#define K_IDLE (NPARAM + 3u)             /* SCREEN's K3, IDLE TIME: the screensaver's minutes (app.c saver.min; no setting
                                          * in the schema: kept in SCREENSAVER's byte, saver_byte) */
#define K_HEAD (NPARAM + 4u)             /* SCREEN's K4, HEADER: INVERT or DARK (app.c hdr; no setting in the schema
                                          * either: settings_t.head) */
#define K_TUNE (NPARAM + 5u)             /* RECORD's K3, TUNE A4: 415 .. 466 Hz (app.c a4; the device's, no setting in the
                                          * schema: settings_t.a4) */
#if FRS_MIDI_OUT
#define T_MIDI (T_ANY + 1u)              /* MIDI, the fifth track (card #164): SELECT one past LEAD, the app's alone (app.c
                                          * mout: the engine's P_KB stays on LEAD's, nothing of it in the schema) */
#define K_MO_CH (NPARAM + 6u)            /* MIDI OUT's K1 .. K4: CHANNEL 1 .. 16, OCTAVE, VELOCITY, PRESSURE (app.c mout; */
#define K_MO_OCT (NPARAM + 7u)           /* the device's, as TUNE A4: settings_t.mout and HEADER's byte, mout_byte) */
#define K_MO_VEL (NPARAM + 8u)
#define K_MO_PRS (NPARAM + 9u)
#define K_MO_RET (NPARAM + 10u)          /* C on MIDI: RETURN, the computer's audio back over USB (card #169: mout.ret) */
#define K_CLKOUT (NPARAM + 11u)          /* GLO › MIDI II's K1, CLOCK OUT (card #169: mout.clk) */
#define K_MD0 (NPARAM + 12u)             /* MIDI's ARP and SEQ, each a GLINT setting's (app/mseq.c md: K_MD0 + MD_*); the */
#define K_MDN (K_MD0 + 22u)              /* arpeggio's own 15 .. 17 (card #172), KEYS' 18, 19, the LEAD's KEYS 20, 21 (card
                                          * #194); (past the last) */
#define K_NOUT K_MDN                     /* GLO › MIDI II's K3, NOTES OUT (card #201: app.c nout, the device's as CLOCK OUT) */
#endif
#if FRS_MIDI_OUT                         /* an ENV page's K1, OCT- held: its ATTACK SHAPE, CURVE or LINE (card #122: the
                                          * engine's st.ashape, page_shape; no setting, none in the schema) */
#define K_SHAPE (K_MDN + 1u)
#else
#define K_SHAPE (NPARAM + 6u)
#endif
#define LD_CH_PAGE (FRS_LEAD && FRS_MIDI_OUT)   /* GLO › MIDI's K4, LEAD CH (card #228: the engine's st.ldch, the device's
                                          * in OBJ_MSEQ's head, app/mseq.c md_dev_*; no setting, none in the schema);
                                          * CLOCK on MIDI II's K4 for it */
#if LD_CH_PAGE
#define K_LDCH (K_SHAPE + 1u)
#endif
#define K_LINK (K_SHAPE + 2u)            /* TRACKS LINK's K1, FOLLOW: DRONE or BASS (card #212: the engine's lk, the device's
                                          * as TUNE A4, settings_t.keys; no setting, none in the schema), past LEAD CH's */
#define K_LK0 (K_LINK + 1u)              /* and each track's NO LINK, LINKED: K_LK0 + 0 DRONE, 1 BASS, 2 GLINT, 3 MIDI (the
                                          * engine's LK_* bit), K2 .. K4 the three not followed (app.c page_knob) */
#define K_MC0 (K_LK0 + 4u)               /* the macros (card #317: app/macro.c), MACROS' K1 .. K4 the first four, MACROS
                                          * II's the next; the device's, none in the scene, none in the schema */
#define MC_N 8u
#define K_USB (K_MC0 + MC_N)              /* RECORD's K4, USB AUDIO: STEREO, TRACKS (card #313: app.c uaud; the device's, in
                                          * OBJ_MSEQ's head; no setting, none in the schema), with FRS_STEMS */
#if FRS_LEAD
typedef uint16_t prm_t;                  /* a setting's number on a page, the one turned last: past 255 with LEAD's (card #144) */
#else
typedef uint8_t prm_t;
#endif
#define K_PV0 (K_MC0 + MC_N + 1u)        /* PERFORM's K1 .. K4 (card #96): TRAILS, SPIN, GLOW, SIZE, the picture's (app.c
                                          * pvs.k: the FM-1's and Perform's, told in VISUALS; none in a scene); K_MC0 +
                                          * MC_N left to RECORD's USB AUDIO (card #313, K_USB) */
_Static_assert(K_PV0 + 3u <= (prm_t)-1, "PERFORM's knobs, past the settings, fit a page's bytes");
#if FRS_MIDI_OUT                         /* MIDI CC's K1 .. K4 (card #333: app.c mcc_*): each its CC's value, sent on
                                          * MIDI's CHANNEL; MIDI CC II's, each knob's CC number (the device's, in
                                          * OBJ_MACRO: macro.c mc_rec_t.cc_out); none in the scene, none in the schema.
                                          * Past RECORD's USB AUDIO (card #313: K_MC0 + MC_N) and PERFORM's four
                                          * (K_PV0 .. K_PV0 + 3); on lines of their own, as PERFORM's */
#define K_CC0 (K_PV0 + 4u)
#define K_CCN0 (K_CC0 + 4u)
_Static_assert(K_CCN0 + 3u <= (prm_t)-1, "MIDI CC's knobs (card #333), past the settings, fit a page's bytes");
#endif
typedef struct {
    const char *name;
    uint8_t button;
    uint8_t track;                       /* 0 DRONE, 1 GLINT, 2 BASS, (3 LEAD,) T_ANY */
    prm_t p[4];
} page_t;
static const page_t PAGES[NPAGES] = {
    [PG_SON] = {"SOUND", B_HOME, T_ANY, {P_CHOEUR, P_PARTIELS, P_SOUFFLE, P_CHALEUR}},
    [PG_DRONE] = {"DRONE TONE", B_EDIT, 0, {P_DR_PRESET, P_TIMBRE, P_ESPACE, P_DR_FULL}},
    [PG_MOUVEMENT] = {"DRONE MOTION", B_EDIT, 0, {P_MOUVEMENT, P_VITESSE, P_MAREE, P_PERIODE}},   /* EDIT's second on DRONE */
    [PG_CHOEUR] = {"CHOIR", B_EDIT, 0, {P_CHOEUR, P_DESACCORD, P_FILTRE, P_CHALEUR}},
    [PG_CHOEUR2] = {"CHOIR II", B_EDIT, 0, {P_CH_SHAPE, P_CH_INTERVAL, P_CH_RESO, P_CH_TYPE}},   /* the source, the filter */
    [PG_CHOEUR3] = {"CHOIR III", B_EDIT, 0, {P_CH_SOFT, NPARAM, NPARAM, NPARAM}},   /* the wave softened (ui.c choir_scope) */
    [PG_PARTIELS] = {"PARTIALS", B_EDIT, 0, {P_PARTIELS, P_PENTE, P_IMPAIRS, P_ETIREMENT}},
    [PG_PARTIELS2] = {"PARTIALS II", B_EDIT, 0, {P_PA_EVOLVE, P_PA_BEAT, P_PA_FORMANT, P_PA_PEAK}},
    [PG_SOUFFLE] = {"BREATH", B_EDIT, 0, {P_SOUFFLE, P_RESONANCE, P_COULEUR, P_ECART}},
    [PG_SOUFFLE2] = {"BREATH II", B_EDIT, 0, {P_BR_GRAIN, P_BR_PITCH, P_BR_TONE, P_BR_AIR}},
    [PG_GLINT] = {"GLINT I", B_EDIT, 1, {P_GL_PRESET, P_GL_LEVEL, P_GL_BRIGHT, P_GL_RATIO}},
    [PG_GLINT2] = {"GLINT II", B_EDIT, 1, {P_GL_OCTAVE, P_GL_PING, P_GL_VIBRATO, P_GL_VIB_AUTO}},
    [PG_GLINT3] = {"GLINT ADSR", B_ENV, 1, {P_GL_ATTACK, P_GL_DECAY, P_GL_SUSTAIN, P_GL_RELEASE}},   /* (ui.c adsr_scope) */
    [PG_GDELAY] = {"GLINT DELAY", B_EDIT, 1, {P_GD_TIME, P_GD_FB, P_GD_MIX, P_GL_SPACE}},   /* and the reverb */
    [PG_ARP] = {"GLINT ARP", B_ARP, 1, {K_ARP, P_ARP_MODE, P_ARP_RATE, P_ARP_RANGE}},
    [PG_ARP2] = {"GLINT ARP II", B_ARP, 1, {P_ARP_CHANCE, P_GA_LATCH, NPARAM, NPARAM}},
    [PG_SEQ] = {"GLINT SEQ", B_SEQ, 1, {K_SEQ, P_SQ_LEN, P_ARP_RATE, P_SQ_GATE}},
    [PG_SEQ2] = {"GLINT SEQ II", B_SEQ, 1, {P_SQ_STEP, P_SQ_NOTE, P_SQ_NLEN, P_SQ_ACC}},   /* the steps (RECORD: REC's) */
    [PG_SEQ3] = {"GLINT SEQ III", B_SEQ, 1, {P_ARP_CHANCE, P_SQ_TRANS, P_SQ_UNDO, NPARAM}},
    [PG_BASS] = {"BASS I", B_EDIT, 2, {P_BS_MODEL, P_BS_LEVEL, P_BS_FILTER, P_BS_RESO}},
    [PG_BASS2] = {"BASS II", B_EDIT, 2, {P_BS_OCTAVE, P_BS_GLIDE, P_BS_PULSE, P_BS_SPACE}},
    [PG_BASS3] = {"BASS ADSR", B_ENV, 2, {P_BS_ATTACK, P_BS_DECAY, P_BS_SUSTAIN, P_BS_RELEASE}},   /* (ui.c adsr_scope) */
    [PG_BDRIVE] = {"BASS TONE", B_EDIT, 2, {P_BS_DRIVE, P_BS_WEIGHT, P_BS_PUNCH, P_BS_BITE}},
    [PG_BARP] = {"BASS ARP", B_ARP, 2, {K_ARP, P_BA_MODE, P_BQ_LEN, P_BA_RANGE}},
    [PG_BARP2] = {"BASS ARP II", B_ARP, 2, {P_BA_CHANCE, P_BA_LATCH, NPARAM, NPARAM}},
    [PG_BSEQ] = {"BASS SEQ", B_SEQ, 2, {K_SEQ, P_BQ_STEPS, P_BQ_LEN, P_BQ_GATE}},
    [PG_BSEQ2] = {"BASS SEQ II", B_SEQ, 2, {P_BQ_STEP, P_BQ_NOTE, P_BQ_NLEN, P_BQ_ACC}},   /* the steps (RECORD: REC's) */
    [PG_BSEQ3] = {"BASS SEQ III", B_SEQ, 2, {P_BA_CHANCE, P_BQ_TRANS, P_BQ_UNDO, NPARAM}},
    [PG_DSEQ] = {"DRONE SEQ", B_SEQ, 0, {P_DQ_ON, P_DQ_LEN, P_DQ_RATE, P_DQ_GATE}},
    [PG_DSEQ2] = {"DRONE SEQ II", B_SEQ, 0, {P_DQ_STEP, P_DQ_NOTES, P_DQ_NLEN, P_KY_DR_STACK}},   /* (no ACCENT: KEYS' STACK, at hand) */
    [PG_DSEQ3] = {"DRONE SEQ III", B_SEQ, 0, {P_DQ_CHANCE, P_DQ_TRANS, P_DQ_UNDO, NPARAM}},
    [PG_NOARP] = {"DRONE ARP", B_ARP, 0, {NPARAM, NPARAM, NPARAM, NPARAM}},
    [PG_KEYS] = {"KEYS", B_HOME, T_ANY, {NPARAM, NPARAM, NPARAM, NPARAM}},   /* (the selected track's: app.c page_knob) */
    [PG_SCREEN] = {"SCREEN", B_GLO, T_ANY, {P_ANIM, P_SAVER, K_IDLE, K_HEAD}},   /* (SCREENSAVER: app.c saver) */
    [PG_ROUTING] = {"ROUTING", B_GLO, T_ANY, {P_FL_PRE, P_TP_PRE, P_PUMP_CLOUD, P_SPEAKER}},   /* (SPK/JACK: the settings') */
#if FRS_STEMS                            /* (TUNE A4, USB AUDIO: the device's, as the metronome is) */
    [PG_RECORD] = {"RECORD", B_GLO, T_ANY, {P_METRO, P_COUNT_IN, K_TUNE, K_USB}},
#else
    [PG_RECORD] = {"RECORD", B_GLO, T_ANY, {P_METRO, P_COUNT_IN, K_TUNE, NPARAM}},
#endif
    [PG_FORME] = {"DRONE SHAPE", B_ENV, 0, {P_ATTAQUE, P_RELACHE, P_PRESSION, P_VELOCITE}},
    [PG_LFO1] = {"LFO 1", B_LFO, T_ANY, {P_L1_SHAPE, P_L1_RATE, P_L1_DEPTH, P_L1_POL}},
    [PG_LFO1T] = {"LFO 1 TARGETS", B_LFO, T_ANY, {P_L1_T1, P_L1_T2, P_L1_T3, P_L1_T4}},
    [PG_LFO2] = {"LFO 2", B_LFO, T_ANY, {P_L2_SHAPE, P_L2_RATE, P_L2_DEPTH, P_L2_POL}},
    [PG_LFO2T] = {"LFO 2 TARGETS", B_LFO, T_ANY, {P_L2_T1, P_L2_T2, P_L2_T3, P_L2_T4}},
    [PG_LFO3] = {"LFO 3", B_LFO, T_ANY, {P_L3_SHAPE, P_L3_RATE, P_L3_DEPTH, P_L3_POL}},
    [PG_LFO3T] = {"LFO 3 TARGETS", B_LFO, T_ANY, {P_L3_T1, P_L3_T2, P_L3_T3, P_L3_T4}},
    [PG_HARMONY] = {"HARMONY", B_SEL, T_ANY, {P_ROOT, P_SCALE, P_CHORD, P_VOICING}},
    [PG_GENFX] = {"GENERATIVE FX", B_FX, T_ANY, {P_SWELL, P_GX_SPARK, P_GX_BLUR, P_GX_SINK}},   /* FX's first: to perform */
    [PG_NUAGE] = {"CLOUD", B_FX, T_ANY, {P_TAILLE, P_DUREE, P_TEINTE, P_FREEZE}},
    [PG_NUAGE2] = {"CLOUD II", B_FX, T_ANY, {P_DIFFUSION, P_MODULATION, P_PREDELAI, P_LARGEUR}},
#if FRS_LEAD                             /* the shimmer, and the cloud's return (MIXER's K4 before the LEAD, Styves admin
                                          * #744: on the cloud's own page; OCT- held, its PAN, as MIXER's) */
    [PG_NUAGE3] = {"CLOUD III", B_FX, T_ANY, {P_SHIMMER, P_INTERVALLE, P_SH_TONE, P_MX_CLOUD}},
#else
    [PG_NUAGE3] = {"CLOUD III", B_FX, T_ANY, {P_SHIMMER, P_INTERVALLE, P_SH_TONE, NPARAM}},   /* the shimmer */
#endif
    [PG_FILTER] = {"MASTER FILTER", B_FX, T_ANY, {P_FL_TYPE, P_FL_CUT, P_FL_RESO, P_FL_TRACKS}},   /* before PUMP */
    [PG_TAPE] = {"LOFI TAPE", B_FX, T_ANY, {P_TP_ON, P_TP_SAT, P_TP_WOBBLE, P_TP_TRACKS}},     /* after the filter */
    [PG_TAPE2] = {"LOFI TAPE II", B_FX, T_ANY, {P_TP_FLUTTER, P_TP_TONE, P_TP_NOISE, P_TP_DROPOUT}},   /* after LOFI TAPE */
    [PG_PUMP] = {"PUMP", B_FX, T_ANY, {P_PUMP_RATE, P_PUMP_DRONE, P_PUMP_BASS, P_PUMP_GLINT}},
    [PG_PUMP2] = {"PUMP II", B_FX, T_ANY, {P_PUMP_REL, P_PUMP_ATT, P_PUMP_OFF, NPARAM}},
    [PG_GLOBAL] = {"GLOBAL", B_GLO, T_ANY, {P_TEMPO, P_COUPEBAS, P_ACCORD, P_ARP_SNAP}},   /* (ARP SNAP: the device's) */
#if LD_CH_PAGE                           /* the four tracks' channels (card #228: LEAD CH), CLOCK on MIDI II */
    [PG_GLOBAL2] = {"MIDI", B_GLO, T_ANY, {P_CANAL, P_CH_GLINT, P_CH_BASS, K_LDCH}},
#else
    [PG_GLOBAL2] = {"MIDI", B_GLO, T_ANY, {P_CANAL, P_CH_GLINT, P_CH_BASS, P_CLOCK}},
#endif
    [PG_MASTER] = {"MASTERING", B_GLO, T_ANY, {P_MS_THRESH, P_MS_RATIO, P_MS_RELEASE, P_MS_GAIN}},
    [PG_EQ] = {"MASTER EQ", B_GLO, T_ANY, {P_EQ_PRESET, P_EQ_LOW, P_EQ_MID, P_EQ_HIGH}},   /* before the compressor */
    [PG_EQ2] = {"MASTER EQ II", B_GLO, T_ANY, {P_EQ_LOWF, P_EQ_MIDF, P_EQ_Q, P_EQ_HIGHF}},
#if FRS_LEAD                             /* HOME's third (app.c): each track's level, K4 the LEAD's (Styves, admin #744;
                                          * the cloud's on CLOUD III) */
    [PG_MIXER] = {"MIXER", B_HOME, T_ANY, {P_MX_DRONE, P_MX_BASS, P_MX_GLINT, P_MX_LEAD}},
#else
    [PG_MIXER] = {"MIXER", B_HOME, T_ANY, {P_MX_DRONE, P_MX_BASS, P_MX_GLINT, P_MX_CLOUD}},   /* HOME's third (app.c) */
#endif
#if FRS_LEAD                             /* each track's share of the cloud (ui.c cell_name); K4 LEAD's */
    [PG_CSEND] = {"CLOUD SEND", B_HOME, T_ANY, {P_ESPACE, P_GL_SPACE, P_BS_SPACE, P_LD_SPACE}},
#else
    [PG_CSEND] = {"CLOUD SEND", B_HOME, T_ANY, {P_ESPACE, P_GL_SPACE, P_BS_SPACE, NPARAM}},   /* each track's share of the cloud
                                                                                                * (ui.c cell_name) */
#endif
    [PG_SCENES] = {"SCENES", B_SAVE, T_ANY, {NPARAM, P_MORPH, P_LOAD, NPARAM}},   /* (K1: the slot, app.c) */
    [PG_SAVE] = {"SCENES", B_SAVE, T_ANY, {NPARAM, NPARAM, NPARAM, NPARAM}},      /* (K1: LOAD | SAVE, app.c) */
    [PG_SAVEAS] = {"SAVE", B_SAVE, T_ANY, {NPARAM, NPARAM, NPARAM, NPARAM}},      /* (K1 WHAT, K2 INTO, app.c) */
    [PG_LINK] = {"TRACKS LINK", B_HOME, T_ANY, {K_LINK, NPARAM, NPARAM, NPARAM}},   /* (K2 .. K4: app.c page_knob) */
    [PG_MACRO] = {"MACROS", B_LFO, T_ANY, {K_MC0, K_MC0 + 1u, K_MC0 + 2u, K_MC0 + 3u}},   /* (app/macro.c; ui.c mc_scope) */
    [PG_MACRO2] = {"MACROS II", B_LFO, T_ANY, {K_MC0 + 4u, K_MC0 + 5u, K_MC0 + 6u, K_MC0 + 7u}},
    [PG_VISUALIZER] = {"VISUALIZER", B_HOME, T_ANY, {P_CHOEUR, P_PARTIELS, P_SOUFFLE, P_CHALEUR}},   /* (SOUND's knobs,
                                                                                    * nothing drawn: ui.c vz_scene) */
    [PG_PERFORM] = {"PERFORM", B_HOME, T_ANY, {K_PV0, K_PV0 + 1u, K_PV0 + 2u, K_PV0 + 3u}},   /* (the whole screen:
                                                                                    * ui.c pv_scene) */
#if FRS_LEAD
    [PG_LEAD] = {"LEAD I", B_EDIT, 3, {P_LD_PRESET, P_LD_WAVE, P_LD_CUT, P_LD_RESO}},
    [PG_LEAD2] = {"LEAD II", B_EDIT, 3, {P_LD_GLIDE, P_LD_FENV, P_LD_VIB, P_LD_OCTAVE}},
    [PG_LEAD3] = {"LEAD III", B_EDIT, 3, {P_LD_MODE, P_LD_DETUNE, P_LD_BREATH, P_LD_DRIVE}},
    [PG_LDELAY] = {"LEAD DELAY", B_EDIT, 3, {P_LD_DTIME, P_LD_DFB, P_LD_DMIX, P_LD_SPACE}},   /* and the cloud */
    [PG_LADSR] = {"LEAD ADSR", B_ENV, 3, {P_LD_ATTACK, P_LD_DECAY, P_LD_SUSTAIN, P_LD_RELEASE}},   /* (ui.c adsr_scope) */
    [PG_LFENV] = {"LEAD FILTER", B_ENV, 3, {P_LD_FATTACK, P_LD_FDECAY, P_LD_FSUSTAIN, P_LD_FRELEASE}},   /* (the same) */
    [PG_LNOARP] = {"LEAD ARP", B_ARP, 3, {NPARAM, NPARAM, NPARAM, NPARAM}},   /* NOT AVAILABLE FOR LEAD */
    [PG_LNOSEQ] = {"LEAD SEQ", B_SEQ, 3, {NPARAM, NPARAM, NPARAM, NPARAM}},
#endif
#if FRS_MIDI_OUT
    [PG_MOUT] = {"MIDI OUT", B_EDIT, T_MIDI, {K_MO_CH, K_MO_OCT, K_MO_VEL, K_MO_PRS}},   /* (ui.c mout_scope) */
    [PG_MCC] = {"MIDI CC", B_EDIT, T_MIDI, {K_CC0, K_CC0 + 1u, K_CC0 + 2u, K_CC0 + 3u}},   /* (card #333: app.c mcc_*) */
    [PG_MCC2] = {"MIDI CC II", B_EDIT, T_MIDI, {K_CCN0, K_CCN0 + 1u, K_CCN0 + 2u, K_CCN0 + 3u}},   /* their numbers */
    [PG_MNOENV] = {"MIDI ENV", B_ENV, T_MIDI, {NPARAM, NPARAM, NPARAM, NPARAM}},   /* NOT AVAILABLE FOR MIDI */
    [PG_MARP] = {"MIDI ARP", B_ARP, T_MIDI, {K_ARP, K_MD0 + 1u, K_MD0 + 2u, K_MD0 + 3u}},   /* MODE, RATE, RANGE */
    [PG_MARP2] = {"MIDI ARP II", B_ARP, T_MIDI, {K_MD0 + 4u, K_MD0 + 5u, K_MD0 + 15u, K_MD0 + 17u}},   /* CHANCE, LATCH,
                                                                                        * GATE, SWING (card #172) */
    [PG_MARP3] = {"MIDI ARP III", B_ARP, T_MIDI, {K_MD0 + 16u, NPARAM, NPARAM, NPARAM}},   /* VELOCITY */
    [PG_MSEQ] = {"MIDI SEQ", B_SEQ, T_MIDI, {K_SEQ, K_MD0 + 6u, K_MD0 + 2u, K_MD0 + 7u}},    /* SEQ LENGTH, RATE, GATE */
    [PG_MSEQ2] = {"MIDI SEQ II", B_SEQ, T_MIDI, {K_MD0 + 9u, K_MD0 + 10u, K_MD0 + 11u, K_MD0 + 12u}},   /* STEP, NOTE,
                                                                                        * LENGTH, ACCENT */
    [PG_MSEQ3] = {"MIDI SEQ III", B_SEQ, T_MIDI, {K_MD0 + 4u, K_MD0 + 8u, K_MD0 + 13u, NPARAM}},   /* CHANCE,
                                                                                        * TRANSPOSE, UNDO TAKE */
#if LD_CH_PAGE
    [PG_MIDI2] = {"MIDI II", B_GLO, T_ANY, {K_CLKOUT, P_TRANSPORT, K_NOUT, P_CLOCK}},   /* (TRANSPORT: the engine's,
                                                                                        * card #204; NOTES OUT, #201;
                                                                                        * CLOCK MIDI's K4 till #228) */
#else
    [PG_MIDI2] = {"MIDI II", B_GLO, T_ANY, {K_CLKOUT, P_TRANSPORT, K_NOUT, NPARAM}},
#endif
#endif
};
_Static_assert(K_USB <= (prm_t)-1 && K_MC0 + MC_N - 1u < K_USB, "the pages' own knobs, past the settings, fit a page's bytes");
/* LOFI TAPE's two as its MEDIA has them (card #229): VINYL, AM or PHONE their own name, LOFI VINYL, LOFI AM II; TAPE
 * or OFF, LOFI TAPE's. The title, the reader, the LFO TARGETs' section; +5 the medium alone (ROUTING's block, its K2).
 * The schema keeps PAGES' names */
static const char *const LOFI_NAME[8] = {"LOFI TAPE", "LOFI VINYL", "LOFI AM", "LOFI PHONE",
                                         "LOFI TAPE II", "LOFI VINYL II", "LOFI AM II", "LOFI PHONE II"};
static const char *lofi_name(uint32_t two)
{
    uint32_t m = st.v[P_TP_ON];
    return LOFI_NAME[(m > FR_TAPE && m <= FR_PHONE ? m - FR_TAPE : 0u) + (two ? 4u : 0u)];
}
static const char *page_name(uint32_t pg)
{
    return pg == PG_TAPE || pg == PG_TAPE2 ? lofi_name(pg == PG_TAPE2) : PAGES[pg].name;
}
static const char *pd_name(uint32_t p) { return p == P_TP_PRE ? lofi_name(0) + 5 : PD[p].name; }   /* (ROUTING's LOFI) */
#if FRS_LEAD
#define LD_(...) , __VA_ARGS__              /* (LEAD's pages in the lists below) */
#else
#define LD_(...)
#endif
#if FRS_MIDI_OUT
#define MD_(...) , __VA_ARGS__              /* (MIDI's) */
#else
#define MD_(...)
#endif
/* the order a button's taps go through its pages, and SELECT with the button held */
static const uint8_t PAGE_ORDER[NPAGES] = {
    PG_SON, PG_KEYS, PG_MIXER, PG_CSEND, PG_LINK, PG_PERFORM, PG_VISUALIZER,
    PG_DRONE, PG_MOUVEMENT, PG_CHOEUR, PG_CHOEUR2, PG_CHOEUR3, PG_PARTIELS, PG_PARTIELS2, PG_SOUFFLE, PG_SOUFFLE2,
    PG_GLINT, PG_GLINT2, PG_GDELAY, PG_BASS, PG_BASS2, PG_BDRIVE LD_(PG_LEAD, PG_LEAD2, PG_LEAD3, PG_LDELAY) MD_(PG_MOUT, PG_MCC, PG_MCC2),
    PG_FORME, PG_GLINT3, PG_BASS3 LD_(PG_LADSR, PG_LFENV) MD_(PG_MNOENV),
    PG_NOARP, PG_ARP, PG_ARP2, PG_BARP, PG_BARP2 LD_(PG_LNOARP) MD_(PG_MARP, PG_MARP2, PG_MARP3),
    PG_DSEQ, PG_DSEQ2, PG_DSEQ3, PG_SEQ, PG_SEQ2, PG_SEQ3, PG_BSEQ, PG_BSEQ2, PG_BSEQ3 LD_(PG_LNOSEQ)
    MD_(PG_MSEQ, PG_MSEQ2, PG_MSEQ3),
    PG_LFO1, PG_LFO1T, PG_LFO2, PG_LFO2T, PG_LFO3, PG_LFO3T, PG_MACRO, PG_MACRO2,
    PG_HARMONY,
    PG_GENFX, PG_NUAGE, PG_NUAGE2, PG_NUAGE3, PG_FILTER, PG_TAPE, PG_TAPE2, PG_PUMP, PG_PUMP2,
    PG_GLOBAL, PG_GLOBAL2 MD_(PG_MIDI2), PG_MASTER, PG_EQ, PG_EQ2, PG_ROUTING, PG_SCREEN, PG_RECORD,
    PG_SAVE, PG_SAVEAS, PG_SCENES,
};
/* an ENV page's ATTACK SHAPE (card #122): OCT- held, its K1 (K_SHAPE) turns it in place of the ATTACK there: the
 * engine's st.ashape bit (0 the drones' .. 4 the LEAD's filter's), -1 none */
static int page_shape(uint32_t pg)
{
#if FRS_LEAD
    if (pg == PG_LADSR || pg == PG_LFENV)
        return pg == PG_LADSR ? 3 : 4;
#endif
    return pg == PG_FORME ? 0 : pg == PG_GLINT3 ? 1 : pg == PG_BASS3 ? 2 : -1;
}
static uint32_t shape_at;                /* K_SHAPE turned last (plat_ms, 0: not yet), on page shape_pg */
static uint8_t shape_pg;
/* SELECT turned on a track's page: the same place on the new track's (first if hidden); a column a track, MIDI's the
 * last (NTRK_COL: app.c track_page) */
#define NTRK_COL (3u + FRS_LEAD + FRS_MIDI_OUT)
static const uint8_t TRACK_PAGES[][NTRK_COL] = {
    {PG_FORME, PG_GLINT3, PG_BASS3 LD_(PG_LADSR) MD_(PG_MNOENV)},
#if FRS_LEAD
    {PG_FORME, PG_GLINT3, PG_BASS3, PG_LFENV MD_(PG_MNOENV)},   /* (LEAD FILTER left: the others' ENV page) */
#endif
    {PG_NOARP, PG_ARP, PG_BARP LD_(PG_LNOARP) MD_(PG_MARP)},
    {PG_NOARP, PG_ARP2, PG_BARP2 LD_(PG_LNOARP) MD_(PG_MARP2)},
#if FRS_MIDI_OUT
    {PG_NOARP, PG_ARP2, PG_BARP2 LD_(PG_LNOARP), PG_MARP3},   /* (MIDI ARP III: the others' second) */
#endif
    {PG_DSEQ, PG_SEQ, PG_BSEQ LD_(PG_LNOSEQ) MD_(PG_MSEQ)},
    {PG_DSEQ2, PG_SEQ2, PG_BSEQ2 LD_(PG_LNOSEQ) MD_(PG_MSEQ2)},
    {PG_DSEQ3, PG_SEQ3, PG_BSEQ3 LD_(PG_LNOSEQ) MD_(PG_MSEQ3)},
};
