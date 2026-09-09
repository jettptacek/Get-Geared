#include "stats.h"
#include <string.h>

void gg_stats_zero(gg_stats *s)
{
    memset(s, 0, sizeof *s);
}

void gg_stats_add(gg_stats *s, gg_stat_id id, int v)
{
    switch (id) {
    case GG_STAT_LIFE:          s->life += v; break;
    case GG_STAT_ENERGY_SHIELD: s->energy_shield += v; break;
    case GG_STAT_ARMOR:         s->armor += v; break;
    case GG_STAT_EVASION:       s->evasion += v; break;
    case GG_STAT_RES_FIRE:      s->resist[GG_FIRE] += v; break;
    case GG_STAT_RES_COLD:      s->resist[GG_COLD] += v; break;
    case GG_STAT_RES_LIGHT:     s->resist[GG_LIGHT] += v; break;
    case GG_STAT_STR:           s->str += v; break;
    case GG_STAT_DEX:           s->dex += v; break;
    case GG_STAT_INT:           s->intel += v; break;
    case GG_STAT_INC_DMG:       s->inc_damage += v; break;
    case GG_STAT_INC_PHYS:      s->inc_type[GG_PHYS] += v; break;
    case GG_STAT_INC_FIRE:      s->inc_type[GG_FIRE] += v; break;
    case GG_STAT_INC_COLD:      s->inc_type[GG_COLD] += v; break;
    case GG_STAT_INC_LIGHT:     s->inc_type[GG_LIGHT] += v; break;
    case GG_STAT_ADD_PHYS:      s->add_flat[GG_PHYS] += v; break;
    case GG_STAT_ADD_FIRE:      s->add_flat[GG_FIRE] += v; break;
    case GG_STAT_ADD_COLD:      s->add_flat[GG_COLD] += v; break;
    case GG_STAT_ADD_LIGHT:     s->add_flat[GG_LIGHT] += v; break;
    case GG_STAT_INC_SPEED:     s->inc_speed += v; break;
    case GG_STAT_CRIT_CHANCE:   s->crit_chance += v; break;
    case GG_STAT_CRIT_MULTI:    s->crit_multi += v; break;
    case GG_STAT__COUNT:        break;
    }
}

int gg_stat_attribute(gg_stat_id id)
{
    return id == GG_STAT_STR || id == GG_STAT_DEX || id == GG_STAT_INT;
}

/* Design default (CONTEXT.md): prefixes are "raw power", suffixes are
 * "qualifiers". An individual affix template can still override this, but the
 * mapping below is the house style and what the loot/crafting tables follow. */
int gg_stat_is_prefix(gg_stat_id id)
{
    switch (id) {
    case GG_STAT_LIFE:
    case GG_STAT_ENERGY_SHIELD:
    case GG_STAT_ARMOR:
    case GG_STAT_EVASION:
    case GG_STAT_INC_DMG:
    case GG_STAT_INC_PHYS:
    case GG_STAT_INC_FIRE:
    case GG_STAT_INC_COLD:
    case GG_STAT_INC_LIGHT:
    case GG_STAT_ADD_PHYS:
    case GG_STAT_ADD_FIRE:
    case GG_STAT_ADD_COLD:
    case GG_STAT_ADD_LIGHT:
        return 1;            /* prefix: raw power */
    default:
        return 0;            /* suffix: resists, attributes, crit, speed */
    }
}

const char *gg_stat_name(gg_stat_id id)
{
    switch (id) {
    case GG_STAT_LIFE:          return "Life";
    case GG_STAT_ENERGY_SHIELD: return "Energy Shield";
    case GG_STAT_ARMOR:         return "Armor";
    case GG_STAT_EVASION:       return "Evasion";
    case GG_STAT_RES_FIRE:      return "Fire Resistance";
    case GG_STAT_RES_COLD:      return "Cold Resistance";
    case GG_STAT_RES_LIGHT:     return "Lightning Resistance";
    case GG_STAT_STR:           return "Strength";
    case GG_STAT_DEX:           return "Dexterity";
    case GG_STAT_INT:           return "Intelligence";
    case GG_STAT_INC_DMG:       return "% increased Damage";
    case GG_STAT_INC_PHYS:      return "% increased Physical Damage";
    case GG_STAT_INC_FIRE:      return "% increased Fire Damage";
    case GG_STAT_INC_COLD:      return "% increased Cold Damage";
    case GG_STAT_INC_LIGHT:     return "% increased Lightning Damage";
    case GG_STAT_ADD_PHYS:      return "added Physical Damage";
    case GG_STAT_ADD_FIRE:      return "added Fire Damage";
    case GG_STAT_ADD_COLD:      return "added Cold Damage";
    case GG_STAT_ADD_LIGHT:     return "added Lightning Damage";
    case GG_STAT_INC_SPEED:     return "% increased Speed";
    case GG_STAT_CRIT_CHANCE:   return "% Critical Chance";
    case GG_STAT_CRIT_MULTI:    return "% Critical Multiplier";
    case GG_STAT__COUNT:        return "?";
    }
    return "?";
}
