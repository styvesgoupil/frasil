/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Styves Goupil */
/* MACROS (card #317, Styves 2026-12-01: "deux pages de macros", the keys "des boutons pour faire des actions", "pas dans
 * la scène ... juste au niveau global sur le FM-1"). LFO's last two pages, MACROS and MACROS II: K1 .. K4 turn macros 1
 * .. 4, then 5 .. 8; from any other page, OCT- held and K1 .. K4, OCT+ held and K1 .. K4 (card #329). A macro rests in
 * the middle, each setting at its own value there; turned right it pushes them up, left down (card #329, Styves: « macro
 * pourrait être à 50 % par défaut et push up + down »), each by its AMOUNT (-100 .. +100 %: at +100 % one side's whole
 * travel moves the setting across its whole range; below zero, the other way). Its TARGETs are LFO
 * TARGETs (LFO_TGT's numbers: the settings that move smoothly), put on it as on an LFO: LFO held and the setting's knob
 * turned goes OFF, LFO 1, 2, 3, MACRO 1 .. 8, OFF (lfo_route); SEL held and the knob, its AMOUNT (lfo_amount, the LFO's
 * first if it has one). A macro writes its settings as a knob turned would (param_set: LIVE, the streams, the other
 * engines the same, nothing new in the engine): from where each one is when the macro starts moving it, so a setting
 * turned or loaded meanwhile goes on from its own value; back to the middle at every scene loaded (its sound as
 * stored). GLO held and a CC, a macro turned last: the CC moves that macro (its place, 0 .. 127, 64 the middle).
 * The keys: LFO held and a key, on any page: the key takes what was turned last (a setting, or a macro) at the value it
 * has now; the same again: the key let go. On MACROS and MACROS II the keys play nothing: a key taps its setting to its
 * value, and again back where it was (an ON/OFF setting at the key's value already: the other); only the keys that
 * have something light, bright while their setting is at the key's value. Elsewhere the keys play as ever.
 * The device's, the same for every scene: OBJ_MACRO ("FRMC"), in the USB backup (app.h); nothing in a scene, a shard,
 * the schema. Part of the unity build (app.c includes it, before lfo_route) */
#define MC_T 4u                          /* a macro's TARGETs */
#define MC_TOP 127                       /* a macro's travel, 0 .. 127 (shown -100 .. +100 %) */
#define MC_MID 64                        /* ... its rest, the middle (0 %): each setting at its own value (card #329) */
#define MC_G (MC_MID * (MC_TOP - MC_MID))   /* a side's whole travel, mc_g's units (64 steps down, 63 up: both whole) */
#define MC_AMT 100                       /* an AMOUNT's ends, -100 .. +100 % */
#define MC_AMT_NEW 50                    /* a new TARGET's (half the setting's range over a side's travel) */
#define MC_AMT_STEP 5                    /* SEL held: a detent */
#define MC_MAGIC 0x434D5246u             /* "FRMC" */
#define MC_KNONE 0xFFFFu                 /* a key with nothing */
#define MC_KMAC 0x8000u                  /* a key's macro n: MC_KMAC + n (its value the macro's place) */
#define MCC_TOP 119u                     /* MIDI CC's numbers, 0 .. 119 (card #333: 120 .. 127 are the channel's own
                                          * messages, All Notes Off ...) */
#define MCC_DEF 20u                      /* ... K1's at first, K2 .. K4 the next three */
typedef struct {
    uint32_t magic;
    uint16_t nparam, nsound;             /* the settings' numbering its keys were kept in (NPARAM, NSOUND) */
    uint8_t tgt[MC_N][MC_T];             /* each macro's TARGETs: LFO_TGT's numbers (1 ..), 0 none */
    int8_t amt[MC_N][MC_T];              /* their AMOUNTs, -100 .. +100 % */
    uint8_t cc[MC_N];                    /* the CC that moves it (MIDI learn; 0 none) */
    uint16_t kp[NKEYS];                  /* each key's: a setting (P_*), MC_KMAC + n a macro, MC_KNONE nothing */
    uint8_t kv[NKEYS];                   /* ... and the value it goes to */
    uint8_t cc_out[4];                   /* MIDI CC's knobs' CC numbers (card #333: app.c mcc_*, the device's as the
                                          * macros are): bit 7 set, 0 .. MCC_TOP; 0, the default (20 + k). A record
                                          * before it ends at kv (MC_OLD bytes): read with the defaults */
} mc_rec_t;
#define MC_OLD ((offsetof(mc_rec_t, cc_out) + 3u) & ~3u)   /* (the record before card #333: 164 bytes) */
_Static_assert(sizeof(mc_rec_t) <= PLAT_STORE_MAX && NKEYS <= 32u && MC_N * MC_T <= 32u && MC_OLD < sizeof(mc_rec_t),
               "the macros in one object; a key, a TARGET a bit; MIDI CC's numbers past the record before them");
static struct {
    mc_rec_t r;                          /* as kept (OBJ_MACRO) */
    uint8_t pos[MC_N];                   /* each macro's place, 0 .. MC_TOP (MC_MID at every scene loaded) */
    uint8_t base[MC_N][MC_T];            /* each TARGET's anchor: its setting's value when the macro took it, */
    uint8_t from[MC_N][MC_T];            /* and the macro's place then (the RAM is short: what it wrote is worked out,
                                          * mc_at, not kept) */
    uint32_t anch;                       /* bit MC_T n + j: TARGET j of macro n anchored */
    uint8_t kback[NKEYS];                /* each key's way back: its setting's value (a macro's place) before it */
    uint32_t kback_ok;                   /* bit k: taken */
    uint32_t turned_at;                  /* a macro turned (plat_ms | 1; 0 none), macro turned (MIDI learn, a key's) */
    uint8_t turned;
    uint8_t dirty;                       /* the record changed: kept once nothing sounds (prefs_save) */
    uint8_t key;                         /* the key tapped last on a MACROS page + 1 (the screen names it), 0 none */
    uint32_t key_at;
    uint8_t amt_n, amt_j;                /* an AMOUNT turned (SEL held): its macro and TARGET, at amt_at */
    uint32_t amt_at;
    uint8_t cc_v[4];                     /* MIDI CC's four values, 0 .. 127, as sent (card #333: app.c mcc_turn), beside
                                          * their numbers (r.cc_out); not kept, the middle at power-on (mcc_init). Here
                                          * the block's own padding takes them: 0 bytes more on the FM-1 and SMK-37 */
} mc;

static int mc_page(void) { return fm.page == PG_MACRO || fm.page == PG_MACRO2; }

static char *mc_end(char *t)             /* (a text's end, to write on) */
{
    while (*t)
        t++;
    return t;
}

static void mc_pct(char *t, int32_t v, int sign)   /* v % written on at t's end, +sign: "+45%" */
{
    t = mc_end(t);
    if (sign && v > 0)
        *t++ = '+';
    int_text(v, t);
    text_cat(t, "%");
}

static int mc_p(uint32_t t)              /* an LFO TARGET's setting, -1 none */
{
    return t && t < NLFO_TGT && LFO_TGT[t] < NPARAM ? (int)LFO_TGT[t] : -1;
}

static uint32_t mc_count(uint32_t n)     /* macro n's TARGETs */
{
    uint32_t j, c = 0;
    for (j = 0; j < MC_T; j++)
        c += mc_p(mc.r.tgt[n][j]) >= 0;
    return c;
}

/* a key's setting: what a scene keeps (the sound, TEMPO, the sequences' lengths and rates ...: frs_param_kind's
 * SCENE) and FREEZE; never a step, an action, a device's setting, a slot */
static int mc_key_ok(uint32_t p) { return p < NPARAM && (param_kind(p) == PK_SCENE || p == P_FREEZE); }

static void mc_fresh(void)
{
    uint32_t k;
    memset(&mc.r, 0, sizeof mc.r);
    mc.r.magic = MC_MAGIC;
    for (k = 0; k < NKEYS; k++)
        mc.r.kp[k] = MC_KNONE;
}

static void mc_scene(void)               /* a scene loaded: every macro in the middle, nothing anchored, the keys' ways back
                                          * gone */
{
    memset(mc.pos, MC_MID, sizeof mc.pos);
    mc.anch = 0;
    mc.kback_ok = 0;
}

static void mc_load(void)                /* at power-on and after a restore */
{
    uint32_t n, j, k;
    int len = plat_store_load(OBJ_MACRO, &mc.r, sizeof mc.r);
    if ((len != (int)sizeof mc.r && len != (int)MC_OLD) || mc.r.magic != MC_MAGIC)
        mc_fresh();
    else if (len == (int)MC_OLD)         /* (a record before MIDI CC's numbers, card #333: theirs the defaults) */
        memset(mc.r.cc_out, 0, sizeof mc.r.cc_out);
    for (k = 0; k < 4u; k++)             /* (a number past MCC_TOP: the default) */
        if ((mc.r.cc_out[k] & 0x80u) && (mc.r.cc_out[k] & 127u) > MCC_TOP)
            mc.r.cc_out[k] = 0;
    for (n = 0; n < MC_N; n++)
        for (j = 0; j < MC_T; j++) {
            if (mc.r.tgt[n][j] >= NLFO_TGT)   /* (a newer FRASIL's TARGET: none here) */
                mc.r.tgt[n][j] = 0;
            mc.r.amt[n][j] = (int8_t)clamp(mc.r.amt[n][j], -MC_AMT, MC_AMT);
        }
    for (k = 0; k < NKEYS; k++) {
        uint32_t p = mc.r.kp[k];
        if (p == MC_KNONE || (p & MC_KMAC))
            continue;
        if (mc.r.nsound != NSOUND && p >= mc.r.nsound)   /* (a scene's setting added since: the numbers after NSOUND
                                                          * moved with it, firmware.md) */
            p = p + NSOUND - mc.r.nsound;
        mc.r.kp[k] = (uint16_t)(mc_key_ok(p) ? p : MC_KNONE);
    }
    for (k = 0; k < NKEYS; k++)
        if (mc.r.kp[k] != MC_KNONE && (mc.r.kp[k] & MC_KMAC) && (mc.r.kp[k] & ~MC_KMAC) >= MC_N)
            mc.r.kp[k] = MC_KNONE;
    mc.r.nparam = NPARAM;
    mc.r.nsound = NSOUND;
    mc.dirty = 0;
    mc_scene();
}

static void mc_save(void)                /* the record, if it changed (prefs_save: once nothing sounds) */
{
    if (!mc.dirty || fm.store_hold)
        return;
    if (plat_store_save(OBJ_MACRO, &mc.r, sizeof mc.r) == 0)
        mc.dirty = 0;
}

/* a backup about to be made (app_backup_flush): the record kept even with nothing in it, so the backup has it and its
 * restore puts back the macros as they were, none too (one without it, an earlier FRASIL's: mc_restored) */
static void mc_backup(void)
{
    int len = fm.store_hold ? 0 : plat_store_load(OBJ_MACRO, raw, sizeof raw);
    if (!fm.store_hold && len != (int)sizeof mc.r && len != (int)MC_OLD)   /* (one before MIDI CC's numbers, card
                                                                            * #333: in the backup as it is) */
        mc.dirty = 1;
    mc_save();
}

static void mc_changed(void)
{
    mc.dirty = 1;
    prefs_later();
}

static void mc_name(uint32_t n, char *t) /* "MACRO 3" */
{
    t[0] = 0;
    text_cat(t, "MACRO ");
    int_text((int32_t)(n + 1u), t + 6);
}

static void mc_key_name(uint32_t k, char *t)   /* "KEY 5": the keys counted from the left, 1 .. 27 */
{
    t[0] = 0;
    text_cat(t, "KEY ");
    int_text((int32_t)(k + 1u), t + 4);
}

/* place `at` from the middle, -MC_G .. +MC_G: each side whole (64 steps down, 63 up), so a side's whole travel is the
 * AMOUNT's whole, either way */
static int32_t mc_g(int32_t at)
{
    return at >= MC_MID ? (at - MC_MID) * MC_MID : (at - MC_MID) * (MC_TOP - MC_MID);
}

static int32_t mc_shown(uint32_t at)     /* a place as the screen writes it, -100 .. +100 (%), 0 the middle */
{
    int32_t g = mc_g((int32_t)at) * 100;
    return g >= 0 ? (g + MC_G / 2) / MC_G : -((-g + MC_G / 2) / MC_G);
}

/* macro n to its place `to`: each TARGET from its anchor, AMOUNT x the travel moved x the setting's range */
static int32_t mc_at(uint32_t n, uint32_t j, int p, int32_t at)   /* TARGET j (setting p) with macro n at `at`, from its
                                                                   * anchor */
{
    int32_t q = (int32_t)mc.r.amt[n][j] * (mc_g(at) - mc_g((int32_t)mc.from[n][j])) * (int32_t)PD[p].max;
    int32_t v = (int32_t)mc.base[n][j] + (q >= 0 ? (q + MC_AMT * MC_G / 2) / (MC_AMT * MC_G)
                                                 : -((-q + MC_AMT * MC_G / 2) / (MC_AMT * MC_G)));
    return clamp(v, 0, (int32_t)PD[p].max);
}

static void mc_move(uint32_t n, int32_t to)
{
    uint32_t j, was = mc.pos[n];
    int p;
    to = clamp(to, 0, MC_TOP);
    if ((uint32_t)to == was)
        return;
    for (j = 0; j < MC_T; j++) {
        uint32_t bit = 1u << (MC_T * n + j);
        if ((p = mc_p(mc.r.tgt[n][j])) < 0)
            continue;
        if (!(mc.anch & bit) || st.v[p] != (uint32_t)mc_at(n, j, p, (int32_t)was)) {   /* (turned, loaded or moved by
                                                     * another since, its AMOUNT changed: that one from where it is, the
                                                     * others' ways back as they were) */
            mc.base[n][j] = st.v[p];
            mc.from[n][j] = (uint8_t)was;
            mc.anch |= bit;
        }
        param_set(p, mc_at(n, j, p, to));
    }
    mc.pos[n] = (uint8_t)to;
}

static void mc_turn(uint32_t n, int32_t d)   /* its knob on MACROS or MACROS II (an empty one stays in the middle) */
{
    char m[12];
    if (!mc_count(n)) {
        mc_name(n, m);
        app_say(m, "EMPTY");
        return;
    }
    mc_move(n, (int32_t)mc.pos[n] + d);
    mc.turned = (uint8_t)n;
    mc.turned_at = plat_ms() | 1u;
}

/* OCT- or OCT+ held, K1 .. K4 (card #329): macro n from any page, the same step; the header says where it is, but on
 * the page that shows it (MACROS 1 .. 4, MACROS II 5 .. 8) */
static void mc_short(uint32_t n, int32_t d)
{
    char m[12], v[8];
    mc_turn(n, d);
    if (!mc_count(n) || (mc_page() && (fm.page == PG_MACRO2) == (n >= 4u)))
        return;
    mc_name(n, m);
    v[0] = 0;
    mc_pct(v, mc_shown(mc.pos[n]), 1);
    app_say(m, v);
}

/* where LFO TARGET t is on the macros: MC_T n + j, MC_N MC_T none */
static uint32_t mc_where(uint32_t t)
{
    uint32_t i;
    for (i = 0; i < MC_N * MC_T; i++)
        if (mc.r.tgt[i / MC_T][i % MC_T] == t)
            return i;
    return MC_N * MC_T;
}

static void mc_off(uint32_t t)           /* LFO TARGET t off every macro */
{
    uint32_t i;
    for (i = 0; i < MC_N * MC_T; i++)
        if (mc.r.tgt[i / MC_T][i % MC_T] == t) {
            mc.r.tgt[i / MC_T][i % MC_T] = 0;
            mc.anch &= ~(1u << i);
            mc_changed();
        }
}

static int mc_on(uint32_t n, uint32_t t) /* LFO TARGET t onto macro n, its first free TARGET, AMOUNT +50 %: 0 full */
{
    uint32_t j;
    for (j = 0; j < MC_T && mc_p(mc.r.tgt[n][j]) >= 0; j++)
        ;
    if (j == MC_T)
        return 0;
    mc.r.tgt[n][j] = (uint8_t)t;
    mc.r.amt[n][j] = MC_AMT_NEW;
    mc.anch &= ~(1u << (MC_T * n + j));  /* (from where it is, at the next turn) */
    mc_changed();
    return 1;
}

/* SEL held, the knob of a setting on a macro (on no LFO): its AMOUNT, a detent 5 %; 0 on none */
static int mc_amount(uint32_t p, int32_t d)
{
    uint32_t t, i, n, j;
    char m[20], v[8];
    for (t = 1; p < NPARAM && t < NLFO_TGT && LFO_TGT[t] != p; t++)
        ;
    if (p >= NPARAM || t >= NLFO_TGT || (i = mc_where(t)) >= MC_N * MC_T)
        return 0;
    n = i / MC_T;
    j = i % MC_T;
    mc.r.amt[n][j] = (int8_t)clamp((int32_t)mc.r.amt[n][j] + (d > 0 ? MC_AMT_STEP : -MC_AMT_STEP), -MC_AMT, MC_AMT);
    mc.anch &= ~(1u << i);               /* (that one from where it is, at the next turn) */
    mc_changed();
    mc.amt_n = (uint8_t)n;
    mc.amt_j = (uint8_t)j;
    mc.amt_at = plat_ms() | 1u;
    mc_name(n, m);
    text_cat(m, " AMOUNT");
    v[0] = 0;
    mc_pct(v, mc.r.amt[n][j], 1);
    app_say(m, v);
    return 1;
}

/* LFO held and key k: a key with nothing takes what was turned last (a macro, if after any setting; a setting a key can
 * take), at its value now; a key with something, let go (LFO and it again: what was turned last) */
static void mc_key_assign(uint32_t k)
{
    uint32_t kp = MC_KNONE, kv = 0;
    char a[48], b[16], v[24];
    int macro = mc.turned_at && (!fm.touched_at || (int32_t)(mc.turned_at - fm.touched_at) > 0);
    mc_key_name(k, b);
    if (mc.r.kp[k] != MC_KNONE) {
        mc.r.kp[k] = MC_KNONE;
        mc.kback_ok &= ~(1u << k);
        mc_changed();
        app_say(b, "> NONE");
        return;
    }
    if (macro) {
        kp = MC_KMAC + mc.turned;
        kv = mc.pos[mc.turned];
    } else if (fm.touched_at && mc_key_ok(fm.touched)) {
        kp = fm.touched;
        kv = st.v[fm.touched];
    } else if (fm.touched_at && fm.touched < NPARAM) {
        app_say(pd_name(fm.touched), "NOT FOR A KEY");
        return;
    } else {
        app_say(b, "TURN ONE FIRST");
        return;
    }
    mc.r.kp[k] = (uint16_t)kp;
    mc.r.kv[k] = (uint8_t)kv;
    mc.kback_ok &= ~(1u << k);
    mc_changed();
    if (kp & MC_KMAC) {
        mc_name(kp - MC_KMAC, a);
        text_cat(a, " ");
        mc_pct(a, mc_shown(kv), 1);
    } else {
        a[0] = 0;
        text_cat(a, pd_name(kp));
        text_cat(a, " ");
        value_text((int)kp, (uint8_t)kv, v);
        text_cat(a, v);
    }
    v[0] = 0;
    text_cat(v, "> ");
    text_cat(v, b);
    app_say(a, v);
}

static int mc_key_at(uint32_t k)         /* key k's setting (or macro) at its value */
{
    uint32_t p = mc.r.kp[k];
    if (p == MC_KNONE)
        return 0;
    return p & MC_KMAC ? mc.pos[p - MC_KMAC] == mc.r.kv[k] : st.v[p] == mc.r.kv[k];
}

/* key k on MACROS or MACROS II: to its value, and again back (an ON/OFF setting at its value already: the other) */
static void mc_key_down(uint32_t k)
{
    uint32_t p = mc.r.kp[k], at, now, to;
    mc.key = (uint8_t)(k + 1u);
    mc.key_at = plat_ms() | 1u;
    if (p == MC_KNONE)
        return;
    at = mc_key_at(k);
    now = p & MC_KMAC ? mc.pos[p - MC_KMAC] : st.v[p];
    if (!at) {
        mc.kback[k] = (uint8_t)now;
        mc.kback_ok |= 1u << k;
        to = mc.r.kv[k];
    } else if (mc.kback_ok >> k & 1u) {
        to = mc.kback[k];
        mc.kback_ok &= ~(1u << k);
    } else if (!(p & MC_KMAC) && PD[p].max == 1u) {
        to = !now;
    } else {
        return;                          /* (there already, no way back: nothing) */
    }
    if (p & MC_KMAC) {                   /* (what it did, in the header) */
        char m[12], v[8];
        mc_move(p - MC_KMAC, (int32_t)to);
        mc_name(p - MC_KMAC, m);
        v[0] = 0;
        mc_pct(v, mc_shown(mc.pos[p - MC_KMAC]), 1);
        app_say(m, v);
    } else {
        char v[24];
        param_set((int)p, (int32_t)to);
        value_text((int)p, st.v[p], v);
        app_say(pd_name(p), v);
    }
}

/* the keys' lights on MACROS: those that have something, bright while at their value */
static void mc_lights(uint32_t *bright, uint32_t *dim)
{
    uint32_t k;
    *bright = *dim = 0;
    for (k = 0; k < NKEYS; k++)
        if (mc.r.kp[k] != MC_KNONE)
            *(mc_key_at(k) ? bright : dim) |= 1u << k;
}

/* GLO held and a CC, a macro turned after any setting: that CC moves it from now on (0 .. 127, its place). CC 0 is
 * "none" (mc_cc, the learned CCs): refused, nothing let go, a setting's learning neither (1: cc_learn stops); eng_cc
 * never asks it (card #328) */
static int mc_learn(uint32_t cc)
{
    uint32_t n;
    char t[12], m[12];
    if (!cc)
        return 1;
    if (!mc.turned_at || (fm.touched_at && (int32_t)(mc.turned_at - fm.touched_at) <= 0))
        return 0;
    for (n = 0; n < MC_N; n++)           /* (one macro a CC) */
        if (mc.r.cc[n] == cc)
            mc.r.cc[n] = 0;
    for (n = 0; n < NLEARN; n++)         /* (and no setting: a CC learned again is that one's alone, as everywhere) */
        if (set.learn_cc[n] == cc) {
            set.learn_cc[n] = 0;
            prefs_later();
        }
    mc.r.cc[mc.turned] = (uint8_t)cc;
    mc_changed();
    t[0] = 0;
    text_cat(t, "CC ");
    int_text((int32_t)cc, t + 3);
    mc_name(mc.turned, m);
    app_say(t, m);
    return 1;
}

static void mc_cc_drop(uint32_t cc)      /* a setting learns CC cc (cc_learn): no macro keeps it */
{
    uint32_t n;
    for (n = 0; cc && n < MC_N; n++)
        if (mc.r.cc[n] == cc) {
            mc.r.cc[n] = 0;
            mc_changed();
        }
}

static int mc_cc(uint32_t cc, uint32_t v)   /* a CC: the macros that have it to its value; 1 one did */
{
    uint32_t n;
    int took = 0;
    for (n = 0; cc && n < MC_N; n++)
        if (mc.r.cc[n] == cc) {
            mc_move(n, (int32_t)v);
            took = 1;
        }
    return took;
}

/* a restore from a backup without OBJ_MACRO (an earlier FRASIL's: base/device/backup.c made it absent): the macros, which
 * it says nothing about, written back from RAM, as the player's presets are (app_backup_restored); MIDI CC's numbers with
 * them (card #333). One with a record before those numbers (MC_OLD bytes): its own, kept */
static void mc_restored(void)
{
    uint32_t n, k, any = 0;
    int len;
    for (n = 0; n < MC_N; n++)
        any |= mc_count(n) | mc.r.cc[n];
    for (k = 0; k < NKEYS; k++)
        any |= mc.r.kp[k] != MC_KNONE;
    for (k = 0; k < 4u; k++)             /* (MIDI CC's numbers the same, card #333) */
        any |= mc.r.cc_out[k];
    len = plat_store_load(OBJ_MACRO, raw, sizeof raw);
    if (any && len != (int)sizeof mc.r && len != (int)MC_OLD)   /* (a backup's of before card #333: its macros, the
                                                                 * numbers their defaults) */
        plat_store_save(OBJ_MACRO, &mc.r, sizeof mc.r);
}
