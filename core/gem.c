#include "gem.h"
#include <limits.h>
#include <string.h>

const char *gg_gem_type_name(gg_gem_type t)
{
    switch (t) {
    case GG_GEM_STR:  return "Str";
    case GG_GEM_DEX:  return "Dex";
    case GG_GEM_INT:  return "Int";
    case GG_GEM_NONE: return "Universal";
    default:          return "?";
    }
}

int gg_attr_for_type(const gg_stats *st, gg_gem_type t)
{
    switch (t) {
    case GG_GEM_STR:  return st->str;
    case GG_GEM_DEX:  return st->dex;
    case GG_GEM_INT:  return st->intel;
    case GG_GEM_NONE: return INT_MAX;   /* universal gems have no requirement */
    default:          return 0;
    }
}

int gg_gem_usable(gg_gem_type t, int req_attr, const gg_stats *st)
{
    return gg_attr_for_type(st, t) >= req_attr;
}

gg_skill gg_resolve_skill(const gg_skillgem *sg,
                          const gg_support *supports, int n_supports,
                          const gg_stats *st)
{
    gg_skill out;
    int i;

    memset(&out, 0, sizeof out);
    out.name = sg->name;
    out.is_dodge = sg->is_dodge;
    out.type = sg->dmg_type;
    out.cooldown_beats = sg->base_cooldown;

    /* Speed applies to everything (including how often Dodge Roll fires). */
    out.speed_pct = st->inc_speed;

    if (sg->is_dodge) {
        /* Dodge Roll deals no damage; only speed supports matter to it. */
        for (i = 0; i < n_supports; ++i)
            out.speed_pct += supports[i].add_speed_pct;
        return out;
    }

    /* base + flat added (from Gear stats and any flat-adding Supports) */
    out.base_damage = sg->base_damage + st->add_flat[sg->dmg_type];

    /* Increased: global + per-type, all additive (from Gear) */
    out.increased_pct = st->inc_damage + st->inc_type[sg->dmg_type];

    /* crit: gem base + Gear stats */
    out.crit_chance = sg->base_crit_chance + st->crit_chance;
    out.crit_multi  = sg->base_crit_multi + st->crit_multi;

    /* Supports: each may add a More multiplier, plus secondary mods. */
    for (i = 0; i < n_supports; ++i) {
        const gg_support *sp = &supports[i];
        if (sp->more_pct != 0 && out.n_more < GG_MAX_MORE)
            out.more_pct[out.n_more++] = sp->more_pct;
        out.speed_pct   += sp->add_speed_pct;
        out.crit_chance += sp->add_crit_chance;
        out.crit_multi  += sp->add_crit_multi;
        out.base_damage += sp->add_flat;
    }

    return out;
}
