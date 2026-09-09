/*
 * Get Geared - the Affix pool (portable C).
 *
 * The authored table of possible Affixes and a roller that picks one. Shared by
 * crafting (add/reroll affixes) and loot generation (roll a fresh item). Rolls
 * respect the Prefix/Suffix split and avoid duplicating a stat already on the
 * item. item_level gates which tiers can appear (all tier-1 in v1).
 */
#ifndef GETGEARED_AFFIXPOOL_H
#define GETGEARED_AFFIXPOOL_H

#include "item.h"
#include "../engine/combat.h"   /* gg_rng */

typedef struct {
    gg_stat_id  stat;
    int         is_prefix;
    int         min_value, max_value;
    int         item_level;     /* minimum item level to roll this affix */
    const char *tier_name;
} gg_affix_tmpl;

/* The default global pool (NULL-terminated count via gg_affixpool_count). */
const gg_affix_tmpl *gg_affixpool(void);
int                  gg_affixpool_count(void);

/* Roll one affix of the requested class (want_prefix 0/1) that is legal for the
 * given item_level and not already present on `it`. Returns 1 and fills `out` on
 * success, 0 if no eligible template exists. */
int gg_affix_roll(gg_rng *rng, int want_prefix, const gg_item *it,
                  int item_level, gg_affix *out);

/* True if `it` already carries an affix with this stat. */
int gg_item_has_stat(const gg_item *it, gg_stat_id stat);

/* Roll and attach one affix, preferring an open slot type (50/50 when both are
 * open). Returns 1 on success, 0 if the item is full or the pool is exhausted.
 * Shared by crafting and loot. */
int gg_affix_add_random(gg_item *it, gg_rng *rng, int item_level);

#endif /* GETGEARED_AFFIXPOOL_H */
