/*
 * Get Geared - Skill Gems and Support Gems (portable C).
 *
 * Skills live in a separate panel, not in Gear (CONTEXT.md). A Skill Gem is an
 * active ability; Support Gems linked to it modify it. Resolution combines a
 * Skill Gem + its Supports + the character's aggregated Stats into one engine
 * gg_skill. Per design: Gear grants "Increased" (additive), Supports grant
 * "More" (multiplicative).
 *
 * Gems are typed Str/Dex/Int and require that Attribute to use (the Gem Type
 * gate); Gear is what supplies Attributes, so Gear determines usable Gems.
 */
#ifndef GETGEARED_GEM_H
#define GETGEARED_GEM_H

#include "stats.h"
#include "../engine/combat.h"

typedef enum { GG_GEM_STR = 0, GG_GEM_DEX, GG_GEM_INT, GG_GEM_NONE } gg_gem_type;

const char *gg_gem_type_name(gg_gem_type t);

typedef struct {
    const char     *name;
    gg_gem_type     type;          /* Attribute color / requirement */
    int             req_attr;      /* required amount of that Attribute */
    gg_damage_type  dmg_type;      /* damage flavor it deals */
    int             base_damage;
    int             base_cooldown; /* beats at 100% speed */
    int             base_crit_chance;
    int             base_crit_multi;  /* e.g. 150 */
    int             is_dodge;      /* defensive Dodge Roll: no damage, banks an avoid */
} gg_skillgem;

typedef struct {
    const char *name;
    gg_gem_type type;
    int         req_attr;
    int         more_pct;        /* the support's signature More multiplier (0 = none) */
    int         add_speed_pct;
    int         add_crit_chance;
    int         add_crit_multi;
    int         add_flat;        /* flat added damage of the supported skill's type */
} gg_support;

/* Attribute total available for a gem type (Str/Dex/Int). GG_GEM_NONE -> INT_MAX-ish. */
int gg_attr_for_type(const gg_stats *st, gg_gem_type t);
/* Can a gem of this type/requirement be socketed given the character's Stats? */
int gg_gem_usable(gg_gem_type t, int req_attr, const gg_stats *st);

/* Combine a Skill Gem + its linked Supports + Stats into an engine skill. */
gg_skill gg_resolve_skill(const gg_skillgem *sg,
                          const gg_support *supports, int n_supports,
                          const gg_stats *st);

#endif /* GETGEARED_GEM_H */
