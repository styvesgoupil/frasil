/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Styves Goupil */
/* FRASIL's settings as a DAW's parameters (card #264): what Frasil Synth's VST3 (plugin/) and its Mac Audio Unit
 * (the iPad app's FrasilKit, vendor/frasil) give a host to automate, a MIDI controller to map and a rack's macros to
 * take. One table for both, so that the two plug-ins name and group the same settings alike.
 *   FRS_DAW_PARAMS: each one its ID (the VST3's ParamID; the Audio Unit's address is its own, from it), its group, the
 * setting it is (frasil_params.h's P_ name: a setting's number moves when one is added, its name never), its name (its
 * track or its page first, as the FM-1's pages have it: DRONE CHOIR DETUNE, GLINT BRIGHT, LFO 1 RATE, HARMONY ROOT) and
 * its label (the FM-1's word under its knob). Its range, default and words are the engine's (frs_param_info,
 * frs_param_text). An ID is for ever: a project's automation names it. A parameter added takes the next free ID (the
 * VST3's own are 0, 6, 13 .. 20 and 239, plugin/source/params.h), none is ever renumbered or reused; a name may change.
 *   FRS_DAW_GROUPS: the groups (VST3 units, AU parameter groups), a track's or a part's, then its pages': ID, parent (0
 * none), name. A group with none of a plug-in's parameters is left out by it.
 *   FRS_DAW_LEFT_OUT: the engine's settings no plug-in gives (each with why). Every setting of the engine is in one list
 * or the other, never both (plugin/tests/host.cpp checks it): one added to the engine waits for its place here. */
#pragma once
#include "frasil_params.h"

#if !FRS_LEAD
#error "the DAW's parameters name the LEAD's settings: FRS_LEAD 1"
#endif

#define FRS_DAW_GROUPS(G)                                                                                              \
    G(1, 0, "DRONE")                                                                                                   \
    G(101, 1, "TONE") G(102, 1, "CHOIR") G(103, 1, "PARTIALS") G(104, 1, "BREATH") G(105, 1, "SHAPE")                \
    G(106, 1, "MOTION") G(107, 1, "SEQ") G(108, 1, "KEYS")                                                             \
    G(2, 0, "GLINT")                                                                                                   \
    G(201, 2, "GLINT") G(202, 2, "ADSR") G(203, 2, "DELAY") G(204, 2, "ARP") G(205, 2, "SEQ") G(206, 2, "KEYS")       \
    G(3, 0, "BASS")                                                                                                    \
    G(301, 3, "BASS") G(302, 3, "TONE") G(303, 3, "ADSR") G(304, 3, "ARP") G(305, 3, "SEQ") G(306, 3, "KEYS")         \
    G(4, 0, "LEAD")                                                                                                    \
    G(401, 4, "LEAD") G(402, 4, "ADSR") G(403, 4, "FILTER") G(404, 4, "DELAY")                                         \
    G(5, 0, "FX")                                                                                                      \
    G(501, 5, "GENERATIVE FX") G(502, 5, "CLOUD") G(503, 5, "MASTER FILTER") G(504, 5, "LOFI") G(505, 5, "PUMP")      \
    G(506, 5, "ROUTING")                                                                                               \
    G(6, 0, "LFO")                                                                                                     \
    G(601, 6, "LFO 1") G(602, 6, "LFO 2") G(603, 6, "LFO 3")                                                           \
    G(7, 0, "MIX")                                                                                                     \
    G(701, 7, "MIXER") G(702, 7, "MASTER EQ") G(703, 7, "MASTERING")                                                   \
    G(8, 0, "GLOBAL")                                                                                                  \
    G(801, 8, "HARMONY") G(802, 8, "GLOBAL") G(803, 8, "SCENES") G(804, 8, "MIDI")

#define FRS_DAW_LFO(X, n, id, g)                                                                                       \
    X(id, g, P_L##n##_SHAPE, "LFO " #n " SHAPE", "SHAPE")                                                              \
    X(id + 1, g, P_L##n##_RATE, "LFO " #n " RATE", "RATE")                                                             \
    X(id + 2, g, P_L##n##_DEPTH, "LFO " #n " DEPTH", "DEPTH")                                                          \
    X(id + 3, g, P_L##n##_POL, "LFO " #n " POLARITY", "POLARITY")                                                      \
    X(id + 4, g, P_L##n##_T1, "LFO " #n " TARGET 1", "TARGET 1")                                                       \
    X(id + 5, g, P_L##n##_T2, "LFO " #n " TARGET 2", "TARGET 2")                                                       \
    X(id + 6, g, P_L##n##_T3, "LFO " #n " TARGET 3", "TARGET 3")                                                       \
    X(id + 7, g, P_L##n##_T4, "LFO " #n " TARGET 4", "TARGET 4")                                                       \
    X(id + 8, g, P_L##n##_AMT1, "LFO " #n " AMOUNT 1", "AMOUNT 1")                                                     \
    X(id + 9, g, P_L##n##_AMT2, "LFO " #n " AMOUNT 2", "AMOUNT 2")                                                     \
    X(id + 10, g, P_L##n##_AMT3, "LFO " #n " AMOUNT 3", "AMOUNT 3")                                                    \
    X(id + 11, g, P_L##n##_AMT4, "LFO " #n " AMOUNT 4", "AMOUNT 4")

#define FRS_DAW_KEYS(X, T, TR, id, g)                                                                                  \
    X(id, g, P_KY_##T##_HARM, TR " KEYS HARMONY", "HARMONY")                                                           \
    X(id + 1, g, P_KY_##T##_NOTES, TR " KEYS NOTES", "NOTES")                                                          \
    X(id + 2, g, P_KY_##T##_LATCH, TR " KEYS LATCH", "LATCH")                                                          \
    X(id + 3, g, P_KY_##T##_STACK, TR " KEYS STACK", "STACK")

#define FRS_DAW_PARAMS(X)                                                                                              \
    /* the first ones, the VST3's since 3.4 (card #235): MIXER's levels, MASTER FILTER's RESONANCE, the macros */      \
    X(1, 701, P_MX_DRONE, "MIXER DRONE", "DRONE")                                                                      \
    X(2, 701, P_MX_GLINT, "MIXER GLINT", "GLINT")                                                                      \
    X(3, 701, P_MX_BASS, "MIXER BASS", "BASS")                                                                         \
    X(4, 701, P_MX_LEAD, "MIXER LEAD", "LEAD")                                                                         \
    X(5, 701, P_MX_CLOUD, "MIXER CLOUD", "CLOUD")                                                                      \
    X(7, 503, P_FL_RESO, "MASTER FILTER RESONANCE", "RESONANCE")                                                       \
    X(8, 502, P_SHIMMER, "CLOUD SHIMMER", "SHIMMER")                                                                   \
    X(9, 102, P_CHOEUR, "DRONE CHOIR", "CHOIR")                                                                        \
    X(10, 106, P_MOUVEMENT, "DRONE MOTION", "MOTION")                                                                  \
    X(11, 501, P_SWELL, "SWELL", "SWELL")                                                                              \
    X(12, 502, P_FREEZE, "CLOUD FREEZE", "FREEZE")                                                                     \
    /* card #264: every other one. DRONE */                                                                            \
    X(21, 101, P_DR_PRESET, "DRONE PRESET", "PRESET")                                                                  \
    X(22, 101, P_TIMBRE, "DRONE TIMBRE", "TIMBRE")                                                                     \
    X(23, 101, P_ESPACE, "DRONE SPACE", "SPACE")                                                                       \
    X(24, 101, P_DR_FULL, "DRONE BODY", "BODY")                                                                        \
    X(25, 102, P_DESACCORD, "DRONE CHOIR DETUNE", "DETUNE")                                                            \
    X(26, 102, P_FILTRE, "DRONE CHOIR FILTER", "FILTER")                                                               \
    X(27, 102, P_CHALEUR, "DRONE WARMTH", "WARMTH")                                                                    \
    X(28, 102, P_CH_SHAPE, "DRONE CHOIR SHAPE", "SHAPE")                                                               \
    X(29, 102, P_CH_INTERVAL, "DRONE CHOIR INTERVAL", "INTERVAL")                                                      \
    X(30, 102, P_CH_RESO, "DRONE CHOIR RESONANCE", "RESONANCE")                                                        \
    X(31, 102, P_CH_TYPE, "DRONE CHOIR TYPE", "TYPE")                                                                  \
    X(32, 102, P_CH_SOFT, "DRONE CHOIR SOFT", "SOFT")                                                                  \
    X(33, 103, P_PARTIELS, "DRONE PARTIALS", "PARTIALS")                                                               \
    X(34, 103, P_PENTE, "DRONE PARTIALS TILT", "TILT")                                                                 \
    X(35, 103, P_IMPAIRS, "DRONE PARTIALS ODD", "ODD")                                                                 \
    X(36, 103, P_ETIREMENT, "DRONE PARTIALS STRETCH", "STRETCH")                                                       \
    X(37, 103, P_PA_EVOLVE, "DRONE PARTIALS EVOLVE", "EVOLVE")                                                         \
    X(38, 103, P_PA_BEAT, "DRONE PARTIALS BEAT", "BEAT")                                                               \
    X(39, 103, P_PA_FORMANT, "DRONE PARTIALS FORMANT", "FORMANT")                                                      \
    X(40, 103, P_PA_PEAK, "DRONE PARTIALS PEAK", "PEAK")                                                               \
    X(41, 104, P_SOUFFLE, "DRONE BREATH", "BREATH")                                                                    \
    X(42, 104, P_RESONANCE, "DRONE BREATH RESONANCE", "RESONANCE")                                                     \
    X(43, 104, P_COULEUR, "DRONE BREATH COLOR", "COLOR")                                                               \
    X(44, 104, P_ECART, "DRONE BREATH SPREAD", "SPREAD")                                                               \
    X(45, 104, P_BR_GRAIN, "DRONE BREATH GRAIN", "GRAIN")                                                              \
    X(46, 104, P_BR_PITCH, "DRONE BREATH PITCH", "PITCH")                                                              \
    X(47, 104, P_BR_TONE, "DRONE BREATH TONE", "TONE")                                                                 \
    X(48, 104, P_BR_AIR, "DRONE BREATH AIR", "AIR")                                                                    \
    X(49, 105, P_ATTAQUE, "DRONE ATTACK", "ATTACK")                                                                    \
    X(50, 105, P_RELACHE, "DRONE RELEASE", "RELEASE")                                                                  \
    X(51, 105, P_PRESSION, "DRONE PRESSURE", "PRESSURE")                                                               \
    X(52, 105, P_VELOCITE, "DRONE VELOCITY", "VELOCITY")                                                               \
    X(53, 106, P_VITESSE, "DRONE MOTION RATE", "RATE")                                                                 \
    X(54, 106, P_MAREE, "DRONE MOTION TIDE", "TIDE")                                                                   \
    X(55, 106, P_PERIODE, "DRONE MOTION PERIOD", "PERIOD")                                                             \
    X(56, 107, P_DQ_ON, "DRONE SEQUENCE", "SEQUENCE")                                                                  \
    X(57, 107, P_DQ_LEN, "DRONE SEQ LENGTH", "SEQ LENGTH")                                                             \
    X(58, 107, P_DQ_RATE, "DRONE SEQ RATE", "RATE")                                                                    \
    X(59, 107, P_DQ_GATE, "DRONE SEQ GATE", "GATE")                                                                    \
    X(60, 107, P_DQ_CHANCE, "DRONE SEQ CHANCE", "CHANCE")                                                              \
    X(61, 107, P_DQ_TRANS, "DRONE SEQ TRANSPOSE", "TRANSPOSE")                                                         \
    FRS_DAW_KEYS(X, DR, "DRONE", 62, 108)                                                                              \
    /* GLINT */                                                                                                        \
    X(66, 201, P_GL_PRESET, "GLINT PRESET", "PRESET")                                                                  \
    X(67, 201, P_GL_LEVEL, "GLINT LEVEL", "LEVEL")                                                                     \
    X(68, 201, P_GL_BRIGHT, "GLINT BRIGHT", "BRIGHT")                                                                  \
    X(69, 201, P_GL_RATIO, "GLINT RATIO", "RATIO")                                                                     \
    X(70, 201, P_GL_OCTAVE, "GLINT OCTAVE", "OCTAVE")                                                                  \
    X(71, 201, P_GL_PING, "GLINT PING", "PING")                                                                        \
    X(72, 201, P_GL_VIBRATO, "GLINT VIBRATO", "VIBRATO")                                                               \
    X(73, 201, P_GL_VIB_AUTO, "GLINT AUTO VIB", "AUTO VIB")                                                            \
    X(74, 202, P_GL_ATTACK, "GLINT ATTACK", "ATTACK")                                                                  \
    X(75, 202, P_GL_DECAY, "GLINT DECAY", "DECAY")                                                                     \
    X(76, 202, P_GL_SUSTAIN, "GLINT SUSTAIN", "SUSTAIN")                                                               \
    X(77, 202, P_GL_RELEASE, "GLINT RELEASE", "RELEASE")                                                               \
    X(78, 203, P_GD_TIME, "GLINT DELAY TIME", "TIME")                                                                  \
    X(79, 203, P_GD_FB, "GLINT DELAY FEEDBACK", "FEEDBACK")                                                            \
    X(80, 203, P_GD_MODE, "GLINT DELAY MODE", "MODE")                                                                  \
    X(81, 203, P_GD_MIX, "GLINT DELAY MIX", "MIX")                                                                     \
    X(82, 203, P_GL_SPACE, "GLINT SPACE", "SPACE")                                                                     \
    X(83, 204, P_SQ_TYPE, "GLINT PLAYS", "PLAYS")                                                                      \
    X(84, 204, P_ARP_MODE, "GLINT ARP MODE", "MODE")                                                                   \
    X(85, 204, P_ARP_RATE, "GLINT RATE", "RATE")                                                                       \
    X(86, 204, P_ARP_RANGE, "GLINT ARP RANGE", "RANGE")                                                                \
    X(87, 204, P_ARP_CHANCE, "GLINT CHANCE", "CHANCE")                                                                 \
    X(88, 205, P_SQ_LEN, "GLINT SEQ LENGTH", "SEQ LENGTH")                                                             \
    X(89, 205, P_SQ_GATE, "GLINT SEQ GATE", "GATE")                                                                    \
    X(90, 205, P_SQ_TRANS, "GLINT SEQ TRANSPOSE", "TRANSPOSE")                                                         \
    FRS_DAW_KEYS(X, GL, "GLINT", 91, 206)                                                                              \
    /* BASS */                                                                                                         \
    X(95, 301, P_BS_MODEL, "BASS MODEL", "MODEL")                                                                      \
    X(96, 301, P_BS_LEVEL, "BASS LEVEL", "LEVEL")                                                                      \
    X(97, 301, P_BS_FILTER, "BASS FILTER", "FILTER")                                                                   \
    X(98, 301, P_BS_RESO, "BASS RESONANCE", "RESONANCE")                                                               \
    X(99, 301, P_BS_OCTAVE, "BASS OCTAVE", "OCTAVE")                                                                  \
    X(100, 301, P_BS_GLIDE, "BASS GLIDE", "GLIDE")                                                                     \
    X(101, 301, P_BS_PULSE, "BASS PULSE", "PULSE")                                                                     \
    X(102, 301, P_BS_SPACE, "BASS SPACE", "SPACE")                                                                     \
    X(103, 302, P_BS_DRIVE, "BASS DRIVE", "DRIVE")                                                                     \
    X(104, 302, P_BS_WEIGHT, "BASS WEIGHT", "WEIGHT")                                                                  \
    X(105, 302, P_BS_PUNCH, "BASS PUNCH", "PUNCH")                                                                     \
    X(106, 302, P_BS_BITE, "BASS BITE", "BITE")                                                                        \
    X(107, 303, P_BS_ATTACK, "BASS ATTACK", "ATTACK")                                                                  \
    X(108, 303, P_BS_DECAY, "BASS DECAY", "DECAY")                                                                     \
    X(109, 303, P_BS_SUSTAIN, "BASS SUSTAIN", "SUSTAIN")                                                               \
    X(110, 303, P_BS_RELEASE, "BASS RELEASE", "RELEASE")                                                               \
    X(111, 304, P_BQ_ON, "BASS PLAYS", "PLAYS")                                                                        \
    X(112, 304, P_BA_MODE, "BASS ARP MODE", "MODE")                                                                    \
    X(113, 304, P_BQ_LEN, "BASS RATE", "RATE")                                                                         \
    X(114, 304, P_BA_RANGE, "BASS ARP RANGE", "RANGE")                                                                 \
    X(115, 304, P_BA_CHANCE, "BASS CHANCE", "CHANCE")                                                                  \
    X(116, 305, P_BQ_STEPS, "BASS SEQ LENGTH", "SEQ LENGTH")                                                           \
    X(117, 305, P_BQ_GATE, "BASS SEQ GATE", "GATE")                                                                    \
    X(118, 305, P_BQ_TRANS, "BASS SEQ TRANSPOSE", "TRANSPOSE")                                                         \
    FRS_DAW_KEYS(X, BS, "BASS", 119, 306)                                                                              \
    /* LEAD */                                                                                                         \
    X(123, 401, P_LD_PRESET, "LEAD PRESET", "PRESET")                                                                  \
    X(124, 401, P_LD_WAVE, "LEAD WAVE", "WAVE")                                                                        \
    X(125, 401, P_LD_CUT, "LEAD FILTER", "FILTER")                                                                     \
    X(126, 401, P_LD_RESO, "LEAD RESONANCE", "RESONANCE")                                                              \
    X(127, 401, P_LD_GLIDE, "LEAD GLIDE", "GLIDE")                                                                     \
    X(128, 401, P_LD_FENV, "LEAD FILTER ENV", "FILTER ENV")                                                            \
    X(129, 401, P_LD_VIB, "LEAD VIBRATO", "VIBRATO")                                                                   \
    X(130, 401, P_LD_OCTAVE, "LEAD OCTAVE", "OCTAVE")                                                                  \
    X(131, 401, P_LD_MODE, "LEAD MODE", "MODE")                                                                        \
    X(132, 401, P_LD_DETUNE, "LEAD DETUNE", "DETUNE")                                                                  \
    X(133, 401, P_LD_BREATH, "LEAD BREATH", "BREATH")                                                                  \
    X(134, 401, P_LD_DRIVE, "LEAD DRIVE", "DRIVE")                                                                     \
    X(135, 402, P_LD_ATTACK, "LEAD ATTACK", "ATTACK")                                                                  \
    X(136, 402, P_LD_DECAY, "LEAD DECAY", "DECAY")                                                                     \
    X(137, 402, P_LD_SUSTAIN, "LEAD SUSTAIN", "SUSTAIN")                                                               \
    X(138, 402, P_LD_RELEASE, "LEAD RELEASE", "RELEASE")                                                               \
    X(139, 403, P_LD_FATTACK, "LEAD F.ATTACK", "F.ATTACK")                                                             \
    X(140, 403, P_LD_FDECAY, "LEAD F.DECAY", "F.DECAY")                                                                \
    X(141, 403, P_LD_FSUSTAIN, "LEAD F.SUSTAIN", "F.SUSTAIN")                                                          \
    X(142, 403, P_LD_FRELEASE, "LEAD F.RELEASE", "F.RELEASE")                                                          \
    X(143, 404, P_LD_DTIME, "LEAD DELAY TIME", "TIME")                                                                 \
    X(144, 404, P_LD_DFB, "LEAD DELAY FEEDBACK", "FEEDBACK")                                                           \
    X(145, 404, P_LD_DMIX, "LEAD DELAY MIX", "MIX")                                                                    \
    X(146, 404, P_LD_SPACE, "LEAD SPACE", "SPACE")                                                                     \
    /* FX */                                                                                                           \
    X(147, 501, P_GX_SPARK, "SPARKLE", "SPARKLE")                                                                      \
    X(148, 501, P_GX_BLUR, "BLUR", "BLUR")                                                                             \
    X(149, 501, P_GX_SINK, "SINK", "SINK")                                                                             \
    X(150, 502, P_TAILLE, "CLOUD SIZE", "SIZE")                                                                        \
    X(151, 502, P_DUREE, "CLOUD DECAY", "DECAY")                                                                       \
    X(152, 502, P_TEINTE, "CLOUD TONE", "TONE")                                                                        \
    X(153, 502, P_DIFFUSION, "CLOUD DIFFUSION", "DIFFUSION")                                                           \
    X(154, 502, P_MODULATION, "CLOUD MODULATION", "MODULATION")                                                        \
    X(155, 502, P_PREDELAI, "CLOUD PRE-DELAY", "PRE-DELAY")                                                            \
    X(156, 502, P_LARGEUR, "CLOUD WIDTH", "WIDTH")                                                                     \
    X(157, 502, P_INTERVALLE, "CLOUD INTERVAL", "INTERVAL")                                                            \
    X(158, 502, P_SH_TONE, "CLOUD BRIGHT", "BRIGHT")                                                                   \
    X(159, 503, P_FL_TYPE, "MASTER FILTER TYPE", "TYPE")                                                               \
    X(160, 503, P_FL_CUT, "MASTER FILTER CUTOFF", "CUTOFF")                                                            \
    X(161, 503, P_FL_TRACKS, "MASTER FILTER TRACKS", "TRACKS")                                                         \
    X(162, 504, P_TP_ON, "LOFI MEDIA", "MEDIA")                                                                        \
    X(163, 504, P_TP_SAT, "LOFI SATURATION", "SATURATION")                                                             \
    X(164, 504, P_TP_WOBBLE, "LOFI WOBBLE", "WOBBLE")                                                                  \
    X(165, 504, P_TP_TRACKS, "LOFI TRACKS", "TRACKS")                                                                  \
    X(166, 504, P_TP_FLUTTER, "LOFI SPEED", "SPEED")                                                                   \
    X(167, 504, P_TP_TONE, "LOFI TONE", "TONE")                                                                        \
    X(168, 504, P_TP_NOISE, "LOFI NOISE", "NOISE")                                                                     \
    X(169, 504, P_TP_DROPOUT, "LOFI DROPOUT", "DROPOUT")                                                               \
    X(170, 505, P_PUMP_RATE, "PUMP RATE", "RATE")                                                                      \
    X(171, 505, P_PUMP_DRONE, "PUMP DRONE", "DRONE")                                                                   \
    X(172, 505, P_PUMP_BASS, "PUMP BASS", "BASS")                                                                      \
    X(173, 505, P_PUMP_GLINT, "PUMP GLINT", "GLINT")                                                                   \
    X(174, 505, P_PUMP_REL, "PUMP RELEASE", "RELEASE")                                                                 \
    X(175, 505, P_PUMP_ATT, "PUMP ATTACK", "ATTACK")                                                                   \
    X(176, 505, P_PUMP_OFF, "PUMP OFFSET", "OFFSET")                                                                   \
    X(177, 506, P_FL_PRE, "ROUTING FILTER", "FILTER")                                                                  \
    X(178, 506, P_TP_PRE, "ROUTING LOFI", "LOFI")                                                                      \
    X(179, 506, P_PUMP_CLOUD, "ROUTING CLOUD PUMP", "CLOUD PUMP")                                                      \
    /* LFO */                                                                                                          \
    FRS_DAW_LFO(X, 1, 180, 601)                                                                                        \
    FRS_DAW_LFO(X, 2, 192, 602)                                                                                        \
    FRS_DAW_LFO(X, 3, 204, 603)                                                                                        \
    /* MIX */                                                                                                          \
    X(216, 701, P_PN_DRONE, "MIXER DRONE PAN", "DRONE PAN")                                                            \
    X(217, 701, P_PN_GLINT, "MIXER GLINT PAN", "GLINT PAN")                                                            \
    X(218, 701, P_PN_BASS, "MIXER BASS PAN", "BASS PAN")                                                               \
    X(219, 701, P_PN_CLOUD, "MIXER CLOUD PAN", "CLOUD PAN")                                                            \
    X(220, 702, P_EQ_PRESET, "MASTER EQ PRESET", "PRESET")                                                             \
    X(221, 702, P_EQ_LOW, "MASTER EQ LOW", "LOW")                                                                      \
    X(222, 702, P_EQ_MID, "MASTER EQ MID", "MID")                                                                      \
    X(223, 702, P_EQ_HIGH, "MASTER EQ HIGH", "HIGH")                                                                   \
    X(224, 702, P_EQ_LOWF, "MASTER EQ LOW FREQ", "LOW FREQ")                                                           \
    X(225, 702, P_EQ_MIDF, "MASTER EQ MID FREQ", "MID FREQ")                                                           \
    X(226, 702, P_EQ_Q, "MASTER EQ Q", "Q")                                                                            \
    X(227, 702, P_EQ_HIGHF, "MASTER EQ HIGH FREQ", "HIGH FREQ")                                                        \
    X(228, 703, P_MS_THRESH, "MASTER THRESHOLD", "THRESHOLD")                                                          \
    X(229, 703, P_MS_RATIO, "MASTER RATIO", "RATIO")                                                                   \
    X(230, 703, P_MS_RELEASE, "MASTER RELEASE", "RELEASE")                                                             \
    X(231, 703, P_MS_GAIN, "MASTER GAIN", "GAIN")                                                                      \
    /* GLOBAL */                                                                                                       \
    X(232, 801, P_ROOT, "HARMONY ROOT", "ROOT")                                                                        \
    X(233, 801, P_SCALE, "HARMONY SCALE", "SCALE")                                                                     \
    X(234, 801, P_CHORD, "HARMONY CHORD", "CHORD")                                                                     \
    X(235, 801, P_VOICING, "HARMONY VOICING", "VOICING")                                                               \
    X(236, 802, P_COUPEBAS, "GLOBAL LOW CUT", "LOW CUT")                                                               \
    X(237, 802, P_ACCORD, "GLOBAL TUNE", "TUNE")                                                                       \
    X(238, 802, P_ARP_SNAP, "GLOBAL ARP SNAP", "ARP SNAP")

#define FRS_DAW_COUNT 229                /* FRS_DAW_PARAMS' entries */
#define FRS_DAW_NEXT 240                 /* the next free ID (239: the VST3's TRACK, card #247) */

/* the settings a host's jump would click (the FM-1's encoder only ever moves them a notch): the plug-in takes them to
 * the host's value over FRS_DAW_SMOOTH_MS (the whole range; a step a block of the engine's), never told back on the
 * way. SINK's low-pass jumps with it; the pans glide a chunk at a time (dsp/frasil.c pan_s). Every other setting the
 * engine glides or ramps itself (its floats before rev, MIXER's levels, GLINT's and the LEAD's) */
#define FRS_DAW_SMOOTH(X) X(P_GX_SINK) X(P_PN_DRONE) X(P_PN_GLINT) X(P_PN_BASS) X(P_PN_CLOUD)
#define FRS_DAW_SMOOTH_MS 40u

/* the engine's settings left out: what isn't the sound or the performance, or is the host's or the plug-in's own */
#define FRS_DAW_LEFT_OUT(X)                                                                                            \
    X(P_TEMPO)                           /* the host's tempo (card #255) */                                            \
    X(P_CLOCK) X(P_TRANSPORT)            /* MIDI's clock and transport: the host's */                                  \
    X(P_CANAL) X(P_CH_GLINT) X(P_CH_BASS)   /* the engine's MIDI channels (the plug-in's own channels instead) */      \
    X(P_KEYS)                            /* KEY MODE: each track's KEYS LATCH since 3.0 */                             \
    X(P_KB)                              /* the track the keys play: the plug-in's page and channels */                \
    X(P_LOAD)                            /* SCENES' LOAD: how a scene is loaded */                                     \
    X(P_MORPH)                           /* SCENES' MORPH: the plug-ins' SCENE takes a scene at once */                \
    X(P_GA_LATCH) X(P_BA_LATCH)          /* ARP II's LATCH: of the moment, the engine's own as notes come (its every   \
                                          * millisecond); each track's KEYS LATCH is the setting */                    \
    X(P_SPEAKER) X(P_ANIM) X(P_SAVER) X(P_METRO) X(P_COUNT_IN)   /* the FM-1's alone: SPK/JACK, SCREEN, RECORD's */    \
    X(P_SQ_STEP) X(P_SQ_NOTE) X(P_SQ_ACC) X(P_SQ_NLEN)   /* a sequence's step written: the steps' editing */           \
    X(P_BQ_STEP) X(P_BQ_NOTE) X(P_BQ_ACC) X(P_BQ_NLEN)                                                                 \
    X(P_DQ_STEP) X(P_DQ_NOTES) X(P_DQ_NLEN)                                                                            \
    X(P_SQ_REC) X(P_BQ_REC) X(P_DQ_REC)  /* RECORD: a take, not a setting */                                           \
    X(P_SQ_CLEAR) X(P_SQ_NEW) X(P_SQ_UNDO) X(P_BQ_CLEAR) X(P_BQ_NEW) X(P_BQ_UNDO) X(P_DQ_CLEAR)   /* actions */       \
    X(P_DQ_UNDO)
