/*
 * Get Geared - the Loadout: the player's full combat configuration
 * (CONTEXT.md). Equipped Gear + the skill panel (Skill Gems with their linked
 * Support Gems), over a Class starting bias. Assembles into an engine
 * gg_combatant for gg_resolve_fight.
 */
#ifndef GETGEARED_LOADOUT_H
#define GETGEARED_LOADOUT_H

#include "item.h"
#include "gem.h"
#include "../engine/combat.h"

#define GG_MAX_LOADOUT_SKILLS 5   /* skill slots cap (design: start 2 -> 5) */
#define GG_MAX_LINKS          5   /* support sockets per skill cap */

typedef struct {
    const gg_skillgem *gem;
    gg_support         supports[GG_MAX_LINKS];
    int                n_supports;
} gg_skillsetup;

typedef struct {
    const char    *name;        /* character name (usually the Class) */
    gg_stats       class_base;  /* Class starting Stats + Attribute bias */
    gg_equipment   equip;
    gg_skillsetup  skills[GG_MAX_LOADOUT_SKILLS];
    int            n_skills;
} gg_loadout;

/* Aggregated Stats: class base + all equipped Gear. */
void gg_loadout_stats(const gg_loadout *L, gg_stats *out);

/* Assemble a combat-ready combatant (defensive Stats + resolved skills). */
void gg_loadout_build(const gg_loadout *L, gg_combatant *out);

/* Legality check: every equipped item's Attribute requirement is met and every
 * socketed gem is usable, against the fully-aggregated Stats. Returns 1 if
 * legal; on failure returns 0 and writes a reason into err (if non-NULL). */
int gg_loadout_validate(const gg_loadout *L, char *err, int err_sz);

#endif /* GETGEARED_LOADOUT_H */
