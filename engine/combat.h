/*
 * Get Geared - combat engine (portable C, no Toolbox dependencies).
 *
 * Implements the locked design:
 *   - Discrete integer Beats; skills fire via hidden charge accumulation
 *     so %-speed affixes matter without fractional time (see ADR-0001).
 *   - Damage pipeline: (base + flat) x (1 + Increased) x PI(More) -> crit -> mitigation.
 *   - Mitigation: Armor (phys), Resistances (elemental), Energy Shield buffer,
 *     Evasion (RNG avoid) and Dodge Roll (scheduled guaranteed avoid).
 *   - Sudden Death ramp at the end of the beat budget.
 *
 * The engine consumes ALREADY-AGGREGATED stats. Turning Gear + Affixes into
 * these numbers is a separate layer that does not live here.
 */
#ifndef GETGEARED_COMBAT_H
#define GETGEARED_COMBAT_H

#include <stdint.h>

/* ---- tuning constants ---- */
#define GG_CHARGE_PER_BEAT 1000  /* charge gained per beat at 100% speed */
#define GG_FIGHT_BEATS     24    /* beat budget before Sudden Death begins */
#define GG_MAX_BEATS       200   /* hard safety stop */
#define GG_ARMOR_K         50    /* armor diminishing-returns constant */
#define GG_MAX_MITIGATION  75    /* cap on armor/resist % reduction */
#define GG_MAX_EVASION     75    /* cap on evasion % */
#define GG_MAX_SKILLS      6
#define GG_MAX_MORE        5    /* up to 5 Support Gems per skill (design cap) */

typedef enum {
    GG_PHYS = 0, GG_FIRE, GG_COLD, GG_LIGHT, GG_NTYPES
} gg_damage_type;

const char *gg_type_name(gg_damage_type t);

typedef struct {
    const char     *name;
    gg_damage_type  type;
    int             base_damage;
    int             cooldown_beats;        /* beats to fire at 100% speed */
    int             increased_pct;         /* additive bucket (from Gear) */
    int             more_pct[GG_MAX_MORE]; /* multiplicative (from Support Gems) */
    int             n_more;
    int             crit_chance;           /* percent */
    int             crit_multi;            /* percent, e.g. 150 = 1.5x */
    int             speed_pct;             /* +% charge rate */
    int             is_dodge;              /* 1 => defensive: banks a guaranteed avoid */

    int32_t         charge;                /* runtime accumulator */
} gg_skill;

typedef struct {
    const char *name;
    int         life, max_life;
    int         energy_shield;             /* absorbed before Life */
    int         armor;                     /* reduces Physical */
    int         resist[GG_NTYPES];         /* percent; index GG_PHYS unused */
    int         evasion;                   /* percent chance to fully avoid a hit */
    gg_skill    skills[GG_MAX_SKILLS];
    int         n_skills;

    int         avoid_charges;             /* runtime: banked Dodge Roll avoids */
} gg_combatant;

/* Deterministic PRNG so fights are reproducible from a seed. */
typedef struct { uint32_t s; } gg_rng;
void     gg_rng_seed(gg_rng *r, uint32_t seed);
uint32_t gg_rng_next(gg_rng *r);
int      gg_rng_chance(gg_rng *r, int percent);

/* Optional per-line trace callback. */
typedef void (*gg_log_fn)(void *ctx, const char *line);

/* Resolve a full fight between a and b.
 * Returns +1 if a wins, -1 if b wins, 0 if both fall on the same beat.
 * Mutates the combatants' runtime fields. */
int gg_resolve_fight(gg_combatant *a, gg_combatant *b, gg_rng *rng,
                     gg_log_fn log, void *log_ctx);

#endif /* GETGEARED_COMBAT_H */
