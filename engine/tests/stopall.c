/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Styves Goupil */
/* STOP ALL (card #255, frs_stop_all: the plug-ins'), on the engine as the plug-ins build it (FRS_LEAD, FRS_MIDI_OUT), at
 * 48 kHz in a host's blocks of 512, its tempo and transport given (SONG POSITION on), NORTH RIVER through LOFI's medium
 * on every track after the cloud, NOISE 64:
 *   off (frs_init's): the host's stop as before it (the drones sound on, VINYL's surface with them);
 *   on, VINYL: the host's stop stops every track (frs_view's playing none), FREEZE let go; the record slowing to a stand
 *   (the effects' speed falling block by block to 0, its pitch down: the lows' crossings fewer than the same stop's
 *   without the record, no click), every sample 0 from 0.8 s;
 *   the host's start: the tracks again, sounding; TAPE and AM: every sample 0 from 0.5 s, no click;
 *   a track the player stopped stays stopped through the host's stop and start; every track stopped by the transport
 *   while the host plays: the same stand and silence, a track played again turns it again;
 *   the tracks still stopped: a GLINT struck turns it again (its glint heard), and once it has rung out the medium stops
 *   again, silent; a LEAD's note never turns it (the LEAD is not on it).
 *   engine/tests/run.sh, or: stopall */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../frasil_engine.h"

#define FS 48000u
#define SEC (10u * FS)
static float L[SEC], R[SEC];
static int fails;
static double beat;
static void check(int ok, const char *what)
{
    printf("%s %s\n", ok ? "  ok" : "FAIL", what);
    fails += !ok;
}

/* n frames into L, R from `at`, the host playing or not at 120 BPM; the effects' speed after each block into sp */
static float sp[SEC / 512u + 1u];
static void run(uint32_t at, uint32_t n, int playing)
{
    uint32_t d = 0, b = 0;
    float fx[FRS_LIVE_FX];
    while (d < n) {
        uint32_t k = n - d < 512u ? n - d : 512u;
        frs_host_tempo(120.0, beat, playing);
        frs_render(L + at + d, R + at + d, k);
        frs_live_fx(fx);
        sp[b++] = fx[1];
        if (playing)
            beat += (double)k / FS * 2.0;
        d += k;
    }
}
static double rms(uint32_t at, uint32_t n)
{
    double e = 0.0;
    uint32_t i;
    for (i = at; i < at + n; i++)
        e += (double)L[i] * L[i] + (double)R[i] * R[i];
    return sqrt(e / (2.0 * n));
}
static float most(uint32_t at, uint32_t n, int step)   /* the largest sample, or step from one to the next */
{
    float m = 0.0f;
    uint32_t i;
    for (i = at + 1u; i < at + n; i++) {
        float a = step ? fabsf(L[i] - L[i - 1u]) : fabsf(L[i]), b = step ? fabsf(R[i] - R[i - 1u]) : fabsf(R[i]);
        m = a > m ? a : m;
        m = b > m ? b : m;
    }
    return m;
}
static uint32_t crossings(uint32_t at, uint32_t n)   /* (its lows' zero crossings: its pitch) */
{
    float x = 0.0f, p = 0.0f;
    uint32_t i, c = 0;
    for (i = at - 400u; i < at + n; i++) {
        x += 0.05f * (L[i] - x);
        c += i >= at && (x > 0.0f) != (p > 0.0f);
        p = x;
    }
    return c;
}
static uint32_t playing(void)
{
    frs_view_t v;
    frs_view(&v);
    return v.playing;
}
static void open_on(uint32_t medium, int on)   /* NORTH RIVER on the medium, the host playing 3 s */
{
    uint8_t sc[FRS_SCENE_BYTES];
    frs_close();
    frs_init((float)FS);
    frs_host_song(1);
    frs_keys_touch(1);
    if (on)
        frs_stop_all(1);
    frs_scene_factory(0, sc);
    frs_scene_take(sc);
    frs_param_set(P_TP_ON, medium);
    frs_param_set(P_TP_NOISE, 64);
    frs_param_set(P_TP_TRACKS, 0);       /* (every track) */
    frs_param_set(P_TP_PRE, 0);          /* (after the cloud: its return on it too) */
    beat = 0.0;
    run(0, 3u * FS, 1);
}

int main(void)
{
    char t[300];
    uint32_t k;

    /* off: as before it */
    open_on(FRS_MEDIA_VINYL, 0);
    run(0, 3u * FS, 0);
    snprintf(t, sizeof t, "off: the host's stop as before it, the drones sounding on (playing %u), the record with them "
             "(%.1f dB 2 .. 3 s on)", playing(), 20.0 * log10(rms(2u * FS, FS) + 1e-12));
    check(playing() & 1u && rms(2u * FS, FS) > 1e-3, t);

    /* on, VINYL: the host's stop, the stand (its pitch: the lows' crossings 0.45 .. 0.7 s on, against the same stop
     * with LOFI OFF, the tails' own, rising as they ring out) */
    {
        float before, step, after;
        uint32_t c_off, c_vn, fall = 1, b;
        open_on(FRS_MEDIA_OFF, 1);
        frs_param_set(P_FREEZE, 1);
        run(0, FS / 2u, 1);
        run(0, FS, 0);
        c_off = crossings(FS * 45u / 100u, FS / 4u);
        open_on(FRS_MEDIA_VINYL, 1);
        frs_param_set(P_FREEZE, 1);
        run(0, FS / 2u, 1);
        before = most(FS / 4u, FS / 4u, 1);
        run(0, 4u * FS, 0);
        for (b = 1; b < 70u; b++)        /* (0.75 s: the blocks of the stand) */
            fall &= sp[b] <= sp[b - 1u] + 1e-6f;
        c_vn = crossings(FS * 45u / 100u, FS / 4u);
        step = most(0, FS, 1);
        after = most(FS * 8u / 10u, FS * 32u / 10u, 0);
        snprintf(t, sizeof t, "VINYL, the host's stop: every track stopped (%u), FREEZE let go (%u); the record's speed "
                 "falling block by block (%.2f, %.2f at 0.4 s, %.2f at 0.75 s), its pitch down (the lows' crossings "
                 "0.45 .. 0.7 s %u, without it %u); steps %.4f (the music's %.4f); from 0.8 s its largest sample %g",
                 playing(), frs_param_get(P_FREEZE), sp[1], sp[37], sp[71], c_vn, c_off, step, before, after);
        check(playing() == 0u && frs_param_get(P_FREEZE) == 0u && fall && sp[1] > 0.9f && sp[37] < 0.6f &&
                  sp[71] == 0.0f && c_vn < 0.6 * c_off && step < 1.5f * before && after == 0.0f, t);
        run(0, 2u * FS, 1);
        snprintf(t, sizeof t, "  the host's start: the tracks again (%u), sounding (%.1f dB), the record at speed (%.2f)",
                 playing(), 20.0 * log10(rms(FS, FS) + 1e-12), sp[180]);
        check(playing() == 7u && rms(FS, FS) > 1e-2 && sp[180] > 0.95f, t);
    }

    /* TAPE, AM: faded out */
    for (k = 0; k < 2u; k++) {
        float before, step, after;
        open_on(k ? FRS_MEDIA_AM : FRS_MEDIA_TAPE, 1);
        before = most(2u * FS, FS, 1);
        run(0, 2u * FS, 0);
        step = most(0, FS / 2u, 1);
        after = most(FS / 2u + 512u, FS + FS / 2u - 512u, 0);
        snprintf(t, sizeof t, "%s, the host's stop: faded out, steps %.4f (the music's %.4f), from 0.5 s its largest sample "
                 "%g", k ? "AM" : "TAPE", step, before, after);
        check(playing() == 0u && step < 1.5f * before && after == 0.0f, t);
    }

    /* a track the player stopped: stays stopped through the host's stop and start */
    open_on(FRS_MEDIA_VINYL, 1);
    frs_track_play(1, 0);
    run(0, FS / 2u, 1);
    run(0, FS, 0);
    run(0, FS, 1);
    snprintf(t, sizeof t, "GLINT stopped by the player, the host stopped then started: the drones and the bass again, "
             "GLINT still stopped (playing %u)", playing());
    check(playing() == 5u, t);

    /* every track stopped by the transport, the host playing: the stand, silence; played again, turning */
    {
        float after;
        open_on(FRS_MEDIA_VINYL, 1);
        frs_play_all(0);
        run(0, 2u * FS, 1);
        after = most(FS * 8u / 10u, FS * 12u / 10u, 0);
        snprintf(t, sizeof t, "every track stopped by the transport, the host playing: the record at a stand (%.2f), from "
                 "0.8 s its largest sample %g", sp[150], after);
        check(sp[150] == 0.0f && after == 0.0f, t);
        frs_play_all(1);
        run(0, 2u * FS, 1);
        snprintf(t, sizeof t, "  played again: turning (%.2f), sounding (%.1f dB)", sp[180],
                 20.0 * log10(rms(FS, FS) + 1e-12));
        check(sp[180] > 0.95f && rms(FS, FS) > 1e-2, t);
    }

    /* the tracks still stopped: a GLINT struck turns it, and it stops again once it has rung out; the LEAD never */
    {
        uint32_t b, quiet = 0, still;
        float held_sp, held, lead_sp;
        open_on(FRS_MEDIA_VINYL, 1);
        frs_play_all(0);
        run(0, 2u * FS, 0);
        frs_hold(1, 84, 1, FRS_CHORD_HARMONY);   /* (a HOLD on GLINT stopped: its glint alone, the track stopped) */
        run(0, FS / 4u, 0);
        held_sp = sp[20];
        held = (float)rms(0, FS / 4u);
        still = playing();
        frs_hold(1, 84, 0, FRS_CHORD_HARMONY);
        run(0, SEC, 0);                  /* (its tail through the cloud on the record: some 12 s here) */
        run(0, SEC, 0);
        for (b = SEC / 512u - 1u; b > 0 && sp[b] == 0.0f; b--)
            quiet++;
        snprintf(t, sizeof t, "the tracks stopped, a GLINT struck: turning (%.2f), heard (%.1f dB), the track still "
                 "stopped (%u); rung out (its tail on the record), stopped again within 20 s (the last %.1f s at a "
                 "stand, its largest sample %g)", held_sp, 20.0 * log10(held + 1e-12), still,
                 (double)quiet * 512.0 / FS, most(SEC - 2u * FS, 2u * FS, 0));
        check(held_sp > 0.95f && held > 1e-3 && still == 0u && quiet * 512u > 2u * FS &&
                  most(SEC - 2u * FS, 2u * FS, 0) == 0.0f, t);
        frs_param_set(P_KB, 3);          /* (the LEAD's keys) */
        frs_key_down(0, 72, 100, 0);
        run(0, FS / 2u, 0);
        lead_sp = sp[40];
        frs_key_up(0);
        run(FS / 2u, FS / 2u, 0);
        snprintf(t, sizeof t, "  a LEAD's note: heard (%.1f dB), the medium still at a stand (%.2f)",
                 20.0 * log10(rms(0, FS / 2u) + 1e-12), lead_sp);
        check(rms(0, FS / 2u) > 1e-3 && lead_sp == 0.0f, t);
    }

    printf("stopall: %s\n", fails ? "FAILED" : "ok");
    return fails ? 1 : 0;
}
