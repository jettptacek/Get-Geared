#include "loot.h"
#include "bases.h"
#include "affixpool.h"

/* Rarity weights (Unique excluded - those are authored boss drops).
 * Rare share grows slightly with item level. */
gg_rarity gg_loot_roll_rarity(gg_rng *rng, int item_level)
{
    int rare_w = 20 + (item_level > 10 ? 10 : item_level);  /* 21..30 */
    int magic_w = 45;
    int roll = (int)(gg_rng_next(rng) % 100u);
    if (roll < rare_w)            return GG_RARE;
    if (roll < rare_w + magic_w)  return GG_MAGIC;
    return GG_NORMAL;
}

gg_item gg_loot_roll_slot(gg_rng *rng, gg_slot s, int item_level)
{
    const gg_base *base = gg_base_random(s, rng);
    gg_item it = gg_item_make(base);
    int n, i;

    it.rarity = gg_loot_roll_rarity(rng, item_level);
    switch (it.rarity) {
    case GG_MAGIC:  n = 1 + (int)(gg_rng_next(rng) % 2u);          break; /* 1..2 */
    case GG_RARE:   n = 4 + (int)(gg_rng_next(rng) % 3u);          break; /* 4..6 */
    default:        n = 0;                                          break;
    }
    for (i = 0; i < n; ++i)
        if (!gg_affix_add_random(&it, rng, item_level)) break;

    gg_item_rename(&it);
    return it;
}

gg_item gg_loot_roll(gg_rng *rng, int item_level)
{
    gg_slot s = (gg_slot)(gg_rng_next(rng) % (uint32_t)GG_NSLOTS);
    return gg_loot_roll_slot(rng, s, item_level);
}
