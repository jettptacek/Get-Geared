/*
 * Get Geared - aggregated character Stats (portable C).
 *
 * Stats are the single bridge between Gear and Skills (see CONTEXT.md): all
 * equipped Gear sums into one gg_stats, and Skill resolution reads from it.
 * Affixes, class bases, and implicits all express themselves as deltas to the
 * fields here, addressed by gg_stat_id so they can be applied generically.
 */
#ifndef GETGEARED_STATS_H
#define GETGEARED_STATS_H

#include "../engine/combat.h"  /* GG_NTYPES, gg_damage_type */

/* Every modifiable stat. Affixes name one of these plus a value. */
typedef enum {
    /* defensive */
    GG_STAT_LIFE = 0,
    GG_STAT_ENERGY_SHIELD,
    GG_STAT_ARMOR,
    GG_STAT_EVASION,
    GG_STAT_RES_FIRE,
    GG_STAT_RES_COLD,
    GG_STAT_RES_LIGHT,
    /* attributes (also gate Gear and Gems) */
    GG_STAT_STR,
    GG_STAT_DEX,
    GG_STAT_INT,
    /* offensive: additive Increased buckets */
    GG_STAT_INC_DMG,        /* increased damage, all types */
    GG_STAT_INC_PHYS,
    GG_STAT_INC_FIRE,
    GG_STAT_INC_COLD,
    GG_STAT_INC_LIGHT,
    /* offensive: flat added damage per type */
    GG_STAT_ADD_PHYS,
    GG_STAT_ADD_FIRE,
    GG_STAT_ADD_COLD,
    GG_STAT_ADD_LIGHT,
    /* offensive: misc */
    GG_STAT_INC_SPEED,      /* increased attack/cast speed % */
    GG_STAT_CRIT_CHANCE,    /* added crit chance, percentage points */
    GG_STAT_CRIT_MULTI,     /* added crit multiplier, percentage points */
    GG_STAT__COUNT
} gg_stat_id;

typedef struct {
    int life;
    int energy_shield;
    int armor;
    int evasion;
    int resist[GG_NTYPES];        /* percent; index GG_PHYS unused */
    int str, dex, intel;          /* 'int' is a C keyword -> intel */

    int inc_damage;               /* global increased % */
    int inc_type[GG_NTYPES];      /* per-type increased % */
    int add_flat[GG_NTYPES];      /* flat added damage per type */
    int inc_speed;                /* increased speed % */
    int crit_chance;              /* added percentage points */
    int crit_multi;               /* added percentage points */
} gg_stats;

void        gg_stats_zero(gg_stats *s);
void        gg_stats_add(gg_stats *s, gg_stat_id id, int value);
int         gg_stat_attribute(gg_stat_id id);   /* 1 if Str/Dex/Int */
int         gg_stat_is_prefix(gg_stat_id id);   /* design default: power=prefix, qualifier=suffix */
const char *gg_stat_name(gg_stat_id id);

#endif /* GETGEARED_STATS_H */
