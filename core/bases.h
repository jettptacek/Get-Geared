/*
 * Get Geared - the base-item catalog (portable C).
 *
 * The authored list of Gear base types per slot, each with its implicit(s) and
 * Attribute requirement. Defense-typed bases carry the matching requirement
 * (armor->Str, evasion->Dex, energy shield->Int). Loot generation draws bases
 * from here. Pointers returned are stable (static storage).
 */
#ifndef GETGEARED_BASES_H
#define GETGEARED_BASES_H

#include "item.h"
#include "../engine/combat.h"   /* gg_rng */

int            gg_base_count(gg_slot s);
const gg_base *gg_base_at(gg_slot s, int i);
const gg_base *gg_base_random(gg_slot s, gg_rng *rng);

#endif /* GETGEARED_BASES_H */
