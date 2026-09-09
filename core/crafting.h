/*
 * Get Geared - crafting Currency (portable C). See ADR-0002.
 *
 * No gold: Currency is the only economy, dropped by enemies and produced by
 * Salvage. Crafting is slot-targeted (the player picks Prefix vs Suffix; the
 * specific mod rolled is random). v1 ladder:
 *   Transmute  Normal -> Magic (+1 random affix)
 *   Prefix     add a random Prefix   (open prefix slot required)
 *   Suffix     add a random Suffix   (open suffix slot required)
 *   Regal      Magic -> Rare (+1 random affix)
 *   Chaos      reroll all affixes on a Rare
 *   Annul      remove a random affix
 * Uniques cannot be crafted on.
 */
#ifndef GETGEARED_CRAFTING_H
#define GETGEARED_CRAFTING_H

#include "item.h"
#include "affixpool.h"
#include "../engine/combat.h"

typedef enum {
    GG_CUR_TRANSMUTE = 0, GG_CUR_PREFIX, GG_CUR_SUFFIX,
    GG_CUR_REGAL, GG_CUR_CHAOS, GG_CUR_ANNUL, GG_CUR__COUNT
} gg_currency;

const char *gg_currency_name(gg_currency c);

typedef struct { int count[GG_CUR__COUNT]; } gg_stash;

/* Item-transform operations. Each returns 1 on success (item mutated), 0 if the
 * operation is illegal for the item's current state. They do NOT touch a stash. */
int gg_craft_transmute(gg_item *it, gg_rng *rng, int item_level);
int gg_craft_add_prefix(gg_item *it, gg_rng *rng, int item_level);
int gg_craft_add_suffix(gg_item *it, gg_rng *rng, int item_level);
int gg_craft_regal(gg_item *it, gg_rng *rng, int item_level);
int gg_craft_chaos(gg_item *it, gg_rng *rng, int item_level);
int gg_craft_annul(gg_item *it, gg_rng *rng);

/* Apply a currency from the stash: checks count, performs the op, and decrements
 * the stash only on success. Returns 1 on success, 0 otherwise. */
int gg_craft_apply(gg_stash *st, gg_currency c, gg_item *it, gg_rng *rng, int item_level);

/* Salvage an item into Currency (the faucet). Yield scales with rarity. */
void gg_salvage(gg_stash *st, const gg_item *it, gg_rng *rng);

#endif /* GETGEARED_CRAFTING_H */
