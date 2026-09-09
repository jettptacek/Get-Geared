#include "item.h"
#include <string.h>
#include <stdio.h>

const char *gg_slot_name(gg_slot s)
{
    switch (s) {
    case GG_SLOT_WEAPON:  return "Weapon";
    case GG_SLOT_OFFHAND: return "Off-hand";
    case GG_SLOT_HELM:    return "Helm";
    case GG_SLOT_CHEST:   return "Chest";
    case GG_SLOT_GLOVES:  return "Gloves";
    case GG_SLOT_BOOTS:   return "Boots";
    case GG_SLOT_RING:    return "Ring";
    case GG_SLOT_AMULET:  return "Amulet";
    default:              return "?";
    }
}

const char *gg_rarity_name(gg_rarity r)
{
    switch (r) {
    case GG_NORMAL: return "Normal";
    case GG_MAGIC:  return "Magic";
    case GG_RARE:   return "Rare";
    case GG_UNIQUE: return "Unique";
    default:        return "?";
    }
}

int gg_rarity_max_prefix(gg_rarity r)
{
    switch (r) {
    case GG_NORMAL: return 0;
    case GG_MAGIC:  return 1;
    case GG_RARE:   return 3;
    case GG_UNIQUE: return GG_MAX_PREFIX;  /* fixed at authoring time */
    default:        return 0;
    }
}

int gg_rarity_max_suffix(gg_rarity r)
{
    switch (r) {
    case GG_NORMAL: return 0;
    case GG_MAGIC:  return 1;
    case GG_RARE:   return 3;
    case GG_UNIQUE: return GG_MAX_SUFFIX;
    default:        return 0;
    }
}

gg_item gg_item_make(const gg_base *base)
{
    gg_item it;
    memset(&it, 0, sizeof it);
    it.base = base;
    it.rarity = GG_NORMAL;
    snprintf(it.name, sizeof it.name, "%s", base ? base->name : "Item");
    return it;
}

int gg_item_open_prefix(const gg_item *it)
{
    return gg_rarity_max_prefix(it->rarity) - it->n_prefix;
}

int gg_item_open_suffix(const gg_item *it)
{
    return gg_rarity_max_suffix(it->rarity) - it->n_suffix;
}

int gg_item_add_affix(gg_item *it, gg_affix af)
{
    if (af.is_prefix) {
        if (gg_item_open_prefix(it) <= 0) return 0;
        it->prefix[it->n_prefix++] = af;
    } else {
        if (gg_item_open_suffix(it) <= 0) return 0;
        it->suffix[it->n_suffix++] = af;
    }
    return 1;
}

void gg_item_apply(const gg_item *it, gg_stats *out)
{
    int i;
    if (!it || !it->base) return;
    for (i = 0; i < it->base->n_implicit; ++i)
        gg_stats_add(out, it->base->implicit[i].stat, it->base->implicit[i].value);
    for (i = 0; i < it->n_prefix; ++i)
        gg_stats_add(out, it->prefix[i].stat, it->prefix[i].value);
    for (i = 0; i < it->n_suffix; ++i)
        gg_stats_add(out, it->suffix[i].stat, it->suffix[i].value);
}

void gg_item_rename(gg_item *it)
{
    const char *bn  = it->base ? it->base->name : "Item";
    const char *pre = it->n_prefix ? it->prefix[0].tier_name : NULL;
    const char *suf = it->n_suffix ? it->suffix[0].tier_name : NULL;

    if (it->rarity == GG_NORMAL || (!pre && !suf))
        snprintf(it->name, sizeof it->name, "%s", bn);
    else if (pre && suf)
        snprintf(it->name, sizeof it->name, "%s %s %s", pre, bn, suf);
    else if (pre)
        snprintf(it->name, sizeof it->name, "%s %s", pre, bn);
    else
        snprintf(it->name, sizeof it->name, "%s %s", bn, suf);
}

void gg_equip_clear(gg_equipment *e)
{
    memset(e, 0, sizeof *e);
}

void gg_equip_set(gg_equipment *e, const gg_item *it)
{
    gg_slot s;
    if (!it || !it->base) return;
    s = it->base->slot;
    e->items[s] = *it;
    e->occupied[s] = 1;
}

void gg_equip_remove(gg_equipment *e, gg_slot s)
{
    e->occupied[s] = 0;
    memset(&e->items[s], 0, sizeof e->items[s]);
}

void gg_equip_stats(const gg_equipment *e, const gg_stats *class_base, gg_stats *out)
{
    int s;
    if (class_base) *out = *class_base;
    else            gg_stats_zero(out);
    for (s = 0; s < GG_NSLOTS; ++s)
        if (e->occupied[s])
            gg_item_apply(&e->items[s], out);
}

int gg_can_equip(const gg_equipment *e, const gg_stats *class_base, const gg_item *it)
{
    gg_stats total;
    if (!it || !it->base) return 0;
    gg_equip_stats(e, class_base, &total);
    /* If the same slot is occupied, the new item replaces it, so subtract the
     * outgoing item's attribute contribution before checking. */
    if (e->occupied[it->base->slot]) {
        gg_stats with_removed;
        gg_equipment tmp = *e;
        gg_equip_remove(&tmp, it->base->slot);
        gg_equip_stats(&tmp, class_base, &with_removed);
        total = with_removed;
    }
    return total.str   >= it->base->req_str &&
           total.dex   >= it->base->req_dex &&
           total.intel >= it->base->req_int;
}
