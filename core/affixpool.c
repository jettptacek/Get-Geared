#include "affixpool.h"

/* v1 affix pool. Prefix = raw power, Suffix = qualifier (CONTEXT.md).
 * All tier-1 (item_level 1) for now; the item_level field is here so tiers can
 * be layered in later without touching callers. */
static const gg_affix_tmpl POOL[] = {
    /* --- prefixes: power --- */
    { GG_STAT_LIFE,          1, 10, 30, 1, "Hale" },
    { GG_STAT_ENERGY_SHIELD, 1,  8, 25, 1, "Warded" },
    { GG_STAT_ARMOR,         1, 15, 50, 1, "Plated" },
    { GG_STAT_EVASION,       1, 15, 50, 1, "Nimble" },
    { GG_STAT_ADD_PHYS,      1,  3,  8, 1, "Sharp" },
    { GG_STAT_ADD_FIRE,      1,  4, 10, 1, "Burning" },
    { GG_STAT_ADD_COLD,      1,  4, 10, 1, "Frigid" },
    { GG_STAT_ADD_LIGHT,     1,  1, 14, 1, "Charged" },
    { GG_STAT_INC_PHYS,      1, 10, 25, 1, "Honed" },
    { GG_STAT_INC_FIRE,      1, 10, 25, 1, "Smoldering" },
    { GG_STAT_INC_COLD,      1, 10, 25, 1, "Glacial" },
    { GG_STAT_INC_LIGHT,     1, 10, 25, 1, "Crackling" },
    /* --- suffixes: qualifier --- */
    { GG_STAT_RES_FIRE,      0, 10, 30, 1, "of the Salamander" },
    { GG_STAT_RES_COLD,      0, 10, 30, 1, "of the Yeti" },
    { GG_STAT_RES_LIGHT,     0, 10, 30, 1, "of Grounding" },
    { GG_STAT_STR,           0,  5, 15, 1, "of the Bear" },
    { GG_STAT_DEX,           0,  5, 15, 1, "of the Fox" },
    { GG_STAT_INT,           0,  5, 15, 1, "of the Owl" },
    { GG_STAT_CRIT_CHANCE,   0,  5, 15, 1, "of Precision" },
    { GG_STAT_CRIT_MULTI,    0, 10, 25, 1, "of Devastation" },
    { GG_STAT_INC_SPEED,     0,  5, 15, 1, "of Haste" },
};
#define POOL_N ((int)(sizeof POOL / sizeof POOL[0]))

const gg_affix_tmpl *gg_affixpool(void) { return POOL; }
int gg_affixpool_count(void)            { return POOL_N; }

int gg_item_has_stat(const gg_item *it, gg_stat_id stat)
{
    int i;
    for (i = 0; i < it->n_prefix; ++i) if (it->prefix[i].stat == stat) return 1;
    for (i = 0; i < it->n_suffix; ++i) if (it->suffix[i].stat == stat) return 1;
    return 0;
}

int gg_affix_roll(gg_rng *rng, int want_prefix, const gg_item *it,
                  int item_level, gg_affix *out)
{
    int idx[POOL_N], n = 0, i, pick, span;

    for (i = 0; i < POOL_N; ++i) {
        if (POOL[i].is_prefix != !!want_prefix) continue;
        if (POOL[i].item_level > item_level)    continue;
        if (it && gg_item_has_stat(it, POOL[i].stat)) continue;  /* no duplicate stat */
        idx[n++] = i;
    }
    if (n == 0) return 0;

    pick = idx[gg_rng_next(rng) % (uint32_t)n];
    span = POOL[pick].max_value - POOL[pick].min_value + 1;
    out->stat      = POOL[pick].stat;
    out->is_prefix = POOL[pick].is_prefix;
    out->value     = POOL[pick].min_value + (int)(gg_rng_next(rng) % (uint32_t)span);
    out->tier_name = POOL[pick].tier_name;
    return 1;
}

int gg_affix_add_random(gg_item *it, gg_rng *rng, int item_level)
{
    int op = gg_item_open_prefix(it), os = gg_item_open_suffix(it);
    int want_prefix;
    gg_affix af;

    if (op <= 0 && os <= 0) return 0;
    if (op > 0 && os > 0)   want_prefix = (int)(gg_rng_next(rng) & 1u);
    else                    want_prefix = (op > 0);

    if (!gg_affix_roll(rng, want_prefix, it, item_level, &af)) {
        want_prefix = !want_prefix;                 /* pool exhausted; try other class */
        if (!gg_affix_roll(rng, want_prefix, it, item_level, &af)) return 0;
    }
    return gg_item_add_affix(it, af);
}
