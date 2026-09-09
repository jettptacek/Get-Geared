#include "crafting.h"

const char *gg_currency_name(gg_currency c)
{
    switch (c) {
    case GG_CUR_TRANSMUTE: return "Transmute";
    case GG_CUR_PREFIX:    return "Prefix Shard";
    case GG_CUR_SUFFIX:    return "Suffix Shard";
    case GG_CUR_REGAL:     return "Regal";
    case GG_CUR_CHAOS:     return "Chaos";
    case GG_CUR_ANNUL:     return "Annul";
    default:               return "?";
    }
}

int gg_craft_transmute(gg_item *it, gg_rng *rng, int item_level)
{
    if (it->rarity != GG_NORMAL) return 0;
    it->rarity = GG_MAGIC;
    return gg_affix_add_random(it, rng, item_level);
}

int gg_craft_add_prefix(gg_item *it, gg_rng *rng, int item_level)
{
    gg_affix af;
    if (it->rarity != GG_MAGIC && it->rarity != GG_RARE) return 0;
    if (gg_item_open_prefix(it) <= 0) return 0;
    if (!gg_affix_roll(rng, 1, it, item_level, &af)) return 0;
    return gg_item_add_affix(it, af);
}

int gg_craft_add_suffix(gg_item *it, gg_rng *rng, int item_level)
{
    gg_affix af;
    if (it->rarity != GG_MAGIC && it->rarity != GG_RARE) return 0;
    if (gg_item_open_suffix(it) <= 0) return 0;
    if (!gg_affix_roll(rng, 0, it, item_level, &af)) return 0;
    return gg_item_add_affix(it, af);
}

int gg_craft_regal(gg_item *it, gg_rng *rng, int item_level)
{
    if (it->rarity != GG_MAGIC) return 0;
    it->rarity = GG_RARE;
    return gg_affix_add_random(it, rng, item_level);
}

int gg_craft_chaos(gg_item *it, gg_rng *rng, int item_level)
{
    int target, added = 0;
    if (it->rarity != GG_RARE) return 0;
    it->n_prefix = 0;
    it->n_suffix = 0;
    target = 4 + (int)(gg_rng_next(rng) % 3u);   /* reroll to 4..6 affixes */
    while (added < target) {
        if (!gg_affix_add_random(it, rng, item_level)) break;
        ++added;
    }
    return added > 0;
}

int gg_craft_annul(gg_item *it, gg_rng *rng)
{
    int total = it->n_prefix + it->n_suffix, pick, i;
    if (total <= 0) return 0;
    pick = (int)(gg_rng_next(rng) % (uint32_t)total);
    if (pick < it->n_prefix) {
        for (i = pick; i < it->n_prefix - 1; ++i) it->prefix[i] = it->prefix[i + 1];
        it->n_prefix--;
    } else {
        pick -= it->n_prefix;
        for (i = pick; i < it->n_suffix - 1; ++i) it->suffix[i] = it->suffix[i + 1];
        it->n_suffix--;
    }
    return 1;
}

int gg_craft_apply(gg_stash *st, gg_currency c, gg_item *it, gg_rng *rng, int item_level)
{
    int ok = 0;
    if (c < 0 || c >= GG_CUR__COUNT || st->count[c] <= 0) return 0;
    switch (c) {
    case GG_CUR_TRANSMUTE: ok = gg_craft_transmute(it, rng, item_level); break;
    case GG_CUR_PREFIX:    ok = gg_craft_add_prefix(it, rng, item_level); break;
    case GG_CUR_SUFFIX:    ok = gg_craft_add_suffix(it, rng, item_level); break;
    case GG_CUR_REGAL:     ok = gg_craft_regal(it, rng, item_level); break;
    case GG_CUR_CHAOS:     ok = gg_craft_chaos(it, rng, item_level); break;
    case GG_CUR_ANNUL:     ok = gg_craft_annul(it, rng); break;
    default: break;
    }
    if (ok) st->count[c]--;
    return ok;
}

void gg_salvage(gg_stash *st, const gg_item *it, gg_rng *rng)
{
    switch (it->rarity) {
    case GG_NORMAL:
        st->count[GG_CUR_TRANSMUTE]++;
        break;
    case GG_MAGIC:
        st->count[(gg_rng_next(rng) & 1u) ? GG_CUR_PREFIX : GG_CUR_SUFFIX]++;
        break;
    case GG_RARE:
        st->count[GG_CUR_REGAL]++;
        if (gg_rng_next(rng) & 1u) st->count[GG_CUR_CHAOS]++;
        break;
    case GG_UNIQUE:
        st->count[GG_CUR_CHAOS]++;
        break;
    default: break;
    }
}
