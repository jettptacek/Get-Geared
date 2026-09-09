#include "enemies.h"
#include <string.h>

/* The v1 Act 1 roster, escalating. Each teaches something: raw chip damage,
 * a resistance to play around, heavy armor, evasion. The Boss combines them. */

static gg_combatant base_combatant(const char *name, int life)
{
    gg_combatant c;
    memset(&c, 0, sizeof c);
    c.name = name;
    c.life = c.max_life = life;
    return c;
}

int gg_enemy_count(void) { return 4; }

gg_combatant gg_enemy_make(int index)
{
    gg_combatant c;
    switch (index) {
    case 0: /* Goblin - fast, weak physical chip */
        c = base_combatant("Goblin", 40);
        c.armor = 8;
        c.n_skills = 1;
        c.skills[0] = (gg_skill){ .name="Stab", .type=GG_PHYS, .base_damage=6,
            .cooldown_beats=2, .crit_chance=5, .crit_multi=150 };
        return c;
    case 1: /* Fire Imp - punishes no fire resist; weak to physical */
        c = base_combatant("Fire Imp", 55);
        c.resist[GG_FIRE] = 40;
        c.n_skills = 1;
        c.skills[0] = (gg_skill){ .name="Ember", .type=GG_FIRE, .base_damage=11,
            .cooldown_beats=3, .crit_chance=5, .crit_multi=150 };
        return c;
    case 2: /* Stone Golem - heavy armor, slow heavy hits */
        c = base_combatant("Stone Golem", 95);
        c.armor = 70;
        c.n_skills = 1;
        c.skills[0] = (gg_skill){ .name="Slam", .type=GG_PHYS, .base_damage=16,
            .cooldown_beats=4, .crit_chance=5, .crit_multi=150 };
        return c;
    case 3: /* Frost Wraith - evasive, cold damage */
        c = base_combatant("Frost Wraith", 65);
        c.evasion = 25;
        c.resist[GG_COLD] = 30;
        c.n_skills = 1;
        c.skills[0] = (gg_skill){ .name="Chill", .type=GG_COLD, .base_damage=13,
            .cooldown_beats=3, .crit_chance=8, .crit_multi=150 };
        return c;
    default:
        return base_combatant("Training Dummy", 30);
    }
}

gg_combatant gg_boss_make(void)
{
    gg_combatant c = base_combatant("Gravelord", 170);
    c.armor = 30;
    c.resist[GG_FIRE]  = 30;
    c.resist[GG_COLD]  = 30;
    c.resist[GG_LIGHT] = 30;
    c.n_skills = 2;
    c.skills[0] = (gg_skill){ .name="Crush", .type=GG_PHYS, .base_damage=18,
        .cooldown_beats=3, .crit_chance=10, .crit_multi=160 };
    c.skills[1] = (gg_skill){ .name="Hex", .type=GG_LIGHT, .base_damage=15,
        .cooldown_beats=5, .crit_chance=5, .crit_multi=150 };
    return c;
}
