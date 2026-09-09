/*
 * Get Geared - loot generation (portable C). See ADR-0002 (loot drops).
 *
 * Rolls a random Gear drop: pick a base for the slot, roll a Rarity, then roll
 * affixes from the shared pool (Magic 1-2, Rare 4-6, within 3/3 caps, no
 * duplicate stats). Uniques are authored set-pieces, not randomly generated, so
 * they are excluded here.
 */
#ifndef GETGEARED_LOOT_H
#define GETGEARED_LOOT_H

#include "item.h"
#include "../engine/combat.h"   /* gg_rng */

gg_rarity gg_loot_roll_rarity(gg_rng *rng, int item_level);
gg_item   gg_loot_roll_slot(gg_rng *rng, gg_slot s, int item_level);
gg_item   gg_loot_roll(gg_rng *rng, int item_level);   /* random slot */

#endif /* GETGEARED_LOOT_H */
