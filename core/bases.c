#include "bases.h"
#include <stddef.h>

/* v1 base catalog. Defense-typed bases carry the matching Attribute gate:
 * armor->Str, energy shield->Int, evasion->Dex. Jewelry has no requirement. */
static const gg_base BASES[] = {
    /* WEAPON: the damage source; implicit added damage, gated by weapon class. */
    { "Rusted Sword",   GG_SLOT_WEAPON,  {{GG_STAT_ADD_PHYS, 4}}, 1, 12, 0, 0 },
    { "Crude Bow",      GG_SLOT_WEAPON,  {{GG_STAT_ADD_PHYS, 3}}, 1, 0, 12, 0 },
    { "Driftwood Wand", GG_SLOT_WEAPON,  {{GG_STAT_ADD_FIRE, 4}}, 1, 0, 0, 12 },

    /* OFF-HAND */
    { "Plank Shield",   GG_SLOT_OFFHAND, {{GG_STAT_ARMOR, 20}},        1, 10, 0, 0 },
    { "Spirit Shield",  GG_SLOT_OFFHAND, {{GG_STAT_ENERGY_SHIELD, 15}},1, 0, 0, 10 },
    { "Quiver",         GG_SLOT_OFFHAND, {{GG_STAT_EVASION, 12}},      1, 0, 8, 0 },

    /* HELM */
    { "Iron Helm",      GG_SLOT_HELM,    {{GG_STAT_ARMOR, 18}},        1, 10, 0, 0 },
    { "Leather Hood",   GG_SLOT_HELM,    {{GG_STAT_EVASION, 16}},      1, 0, 10, 0 },
    { "Scholar Cap",    GG_SLOT_HELM,    {{GG_STAT_ENERGY_SHIELD, 12}},1, 0, 0, 10 },

    /* CHEST */
    { "Plate Vest",     GG_SLOT_CHEST,   {{GG_STAT_ARMOR, 40}},        1, 20, 0, 0 },
    { "Leather Vest",   GG_SLOT_CHEST,   {{GG_STAT_EVASION, 35}},      1, 0, 20, 0 },
    { "Silk Robe",      GG_SLOT_CHEST,   {{GG_STAT_ENERGY_SHIELD, 30}},1, 0, 0, 20 },

    /* GLOVES */
    { "Iron Gauntlets", GG_SLOT_GLOVES,  {{GG_STAT_ARMOR, 14}},        1, 8, 0, 0 },
    { "Deerskin Gloves",GG_SLOT_GLOVES,  {{GG_STAT_EVASION, 12}},      1, 0, 8, 0 },
    { "Silk Gloves",    GG_SLOT_GLOVES,  {{GG_STAT_ENERGY_SHIELD, 10}},1, 0, 0, 8 },

    /* BOOTS */
    { "Iron Greaves",   GG_SLOT_BOOTS,   {{GG_STAT_ARMOR, 14}},        1, 8, 0, 0 },
    { "Deerskin Boots", GG_SLOT_BOOTS,   {{GG_STAT_EVASION, 12}},      1, 0, 8, 0 },
    { "Silk Slippers",  GG_SLOT_BOOTS,   {{GG_STAT_ENERGY_SHIELD, 10}},1, 0, 0, 8 },

    /* RING (jewelry: no Attribute gate) */
    { "Iron Ring",      GG_SLOT_RING,    {{GG_STAT_ADD_PHYS, 2}},      1, 0, 0, 0 },
    { "Ruby Ring",      GG_SLOT_RING,    {{GG_STAT_RES_FIRE, 12}},     1, 0, 0, 0 },
    { "Sapphire Ring",  GG_SLOT_RING,    {{GG_STAT_RES_COLD, 12}},     1, 0, 0, 0 },

    /* AMULET (jewelry) */
    { "Coral Amulet",   GG_SLOT_AMULET,  {{GG_STAT_LIFE, 15}},         1, 0, 0, 0 },
    { "Jade Amulet",    GG_SLOT_AMULET,  {{GG_STAT_DEX, 8}},           1, 0, 0, 0 },
    { "Lapis Amulet",   GG_SLOT_AMULET,  {{GG_STAT_INT, 8}},           1, 0, 0, 0 },
};
#define BASES_N ((int)(sizeof BASES / sizeof BASES[0]))

int gg_base_count(gg_slot s)
{
    int i, n = 0;
    for (i = 0; i < BASES_N; ++i) if (BASES[i].slot == s) ++n;
    return n;
}

const gg_base *gg_base_at(gg_slot s, int idx)
{
    int i, n = 0;
    for (i = 0; i < BASES_N; ++i)
        if (BASES[i].slot == s && n++ == idx) return &BASES[i];
    return NULL;
}

const gg_base *gg_base_random(gg_slot s, gg_rng *rng)
{
    int n = gg_base_count(s);
    if (n <= 0) return NULL;
    return gg_base_at(s, (int)(gg_rng_next(rng) % (uint32_t)n));
}
