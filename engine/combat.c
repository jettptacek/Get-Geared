#include "combat.h"
#include <stdio.h>
#include <string.h>

const char *gg_type_name(gg_damage_type t)
{
    switch (t) {
    case GG_PHYS:  return "Physical";
    case GG_FIRE:  return "Fire";
    case GG_COLD:  return "Cold";
    case GG_LIGHT: return "Lightning";
    default:       return "?";
    }
}

/* ---- deterministic xorshift32 PRNG ---- */
void gg_rng_seed(gg_rng *r, uint32_t seed)
{
    r->s = seed ? seed : 0xC0FFEEu; /* avoid the zero fixed point */
}

uint32_t gg_rng_next(gg_rng *r)
{
    uint32_t x = r->s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    r->s = x;
    return x;
}

int gg_rng_chance(gg_rng *r, int percent)
{
    if (percent <= 0)   return 0;
    if (percent >= 100) return 1;
    return (int)(gg_rng_next(r) % 100u) < percent;
}

/* ---- internal helpers ---- */

static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/* Offensive pipeline for one fire of a damage skill (pre-mitigation). */
static int compute_hit(const gg_skill *sk, gg_rng *rng, int *was_crit)
{
    long dmg = sk->base_damage;
    int  i;

    dmg = dmg * (100 + sk->increased_pct) / 100;          /* Increased (additive) */
    for (i = 0; i < sk->n_more; ++i)
        dmg = dmg * (100 + sk->more_pct[i]) / 100;        /* More (multiplicative) */

    *was_crit = gg_rng_chance(rng, sk->crit_chance);
    if (*was_crit)
        dmg = dmg * sk->crit_multi / 100;

    return dmg < 0 ? 0 : (int)dmg;
}

/* Apply an incoming hit to a defender. Returns the Life+ES actually lost. */
static int apply_hit(gg_combatant *def, int dmg, gg_damage_type type,
                     gg_rng *rng, char *why, int why_sz)
{
    int reduction, absorbed, before;

    if (def->avoid_charges > 0) {
        def->avoid_charges--;
        snprintf(why, why_sz, "DODGED (banked avoid)");
        return 0;
    }
    if (gg_rng_chance(rng, clampi(def->evasion, 0, GG_MAX_EVASION))) {
        snprintf(why, why_sz, "EVADED");
        return 0;
    }

    if (type == GG_PHYS)
        reduction = def->armor * 100 / (def->armor + GG_ARMOR_K);
    else
        reduction = def->resist[type];
    reduction = clampi(reduction, 0, GG_MAX_MITIGATION);
    dmg = dmg * (100 - reduction) / 100;

    before = def->energy_shield + def->life;

    if (def->energy_shield > 0) {
        absorbed = dmg < def->energy_shield ? dmg : def->energy_shield;
        def->energy_shield -= absorbed;
        dmg -= absorbed;
    }
    def->life -= dmg;

    snprintf(why, why_sz, "%d dmg (%d%% mitig)", before - (def->energy_shield + def->life), reduction);
    return before - (def->energy_shield + def->life);
}

static int dead(const gg_combatant *c) { return c->life <= 0; }

/* One skill's charge tick. Returns 1 if it fired this beat. */
static int tick_skill(gg_skill *sk)
{
    int threshold = sk->cooldown_beats * GG_CHARGE_PER_BEAT;
    int rate      = GG_CHARGE_PER_BEAT * (100 + sk->speed_pct) / 100;
    sk->charge += rate;
    if (sk->charge >= threshold) {
        sk->charge -= threshold;
        return 1;
    }
    return 0;
}

/* Collect this beat's fired skills for one combatant, splitting dodge vs damage. */
static void run_combatant_beat(gg_combatant *self, gg_combatant *foe, gg_rng *rng,
                               gg_log_fn log, void *ctx, int beat)
{
    char line[160], why[64];
    int  i;

    /* First pass: bank dodge avoids so a dodge can cover a same-beat hit. */
    for (i = 0; i < self->n_skills; ++i) {
        gg_skill *sk = &self->skills[i];
        if (tick_skill(sk)) {
            if (sk->is_dodge) {
                self->avoid_charges++;
                if (log) {
                    snprintf(line, sizeof line, "  b%02d  %-10s readies %s (avoids banked: %d)",
                             beat, self->name, sk->name, self->avoid_charges);
                    log(ctx, line);
                }
            } else {
                sk->charge |= 0x40000000; /* mark fired-this-beat; cleared below */
            }
        }
    }
    /* Second pass: resolve damage fires against the foe. */
    for (i = 0; i < self->n_skills; ++i) {
        gg_skill *sk = &self->skills[i];
        if (sk->is_dodge) continue;
        if (sk->charge & 0x40000000) {
            int crit, raw, lost;
            sk->charge &= ~0x40000000;
            raw  = compute_hit(sk, rng, &crit);
            lost = apply_hit(foe, raw, sk->type, rng, why, sizeof why);
            if (log) {
                snprintf(line, sizeof line, "  b%02d  %-10s %s%s -> %-10s %s  [%s %d/%d HP, %d ES]",
                         beat, self->name, sk->name, crit ? " CRIT" : "",
                         foe->name, why, foe->name, foe->life < 0 ? 0 : foe->life,
                         foe->max_life, foe->energy_shield);
                log(ctx, line);
            }
            (void)lost;
        }
    }
}

int gg_resolve_fight(gg_combatant *a, gg_combatant *b, gg_rng *rng,
                     gg_log_fn log, void *log_ctx)
{
    char line[160];
    int  beat;

    for (beat = 1; beat <= GG_MAX_BEATS; ++beat) {
        if (beat > GG_FIGHT_BEATS) {
            /* Sudden Death: escalating true damage to both, ignores all mitigation. */
            int sd = (beat - GG_FIGHT_BEATS) * 5;
            a->energy_shield = b->energy_shield = 0;
            a->life -= sd;
            b->life -= sd;
            if (log) {
                snprintf(line, sizeof line, "  b%02d  SUDDEN DEATH: both take %d true damage", beat, sd);
                log(log_ctx, line);
            }
        } else {
            /* Both sides act on the same beat (simultaneous). */
            run_combatant_beat(a, b, rng, log, log_ctx, beat);
            run_combatant_beat(b, a, rng, log, log_ctx, beat);
        }

        if (dead(a) || dead(b)) {
            if (dead(a) && dead(b)) return 0;
            return dead(b) ? +1 : -1;
        }
    }
    return 0; /* safety: ran out of beats */
}
