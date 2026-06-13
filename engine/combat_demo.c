/*
 * Host-side demo / smoke test for the combat engine. Builds with plain gcc
 * on the dev box (no Mac toolchain). Resolves a couple of illustrative
 * Fights and prints a beat-by-beat trace, so we can eyeball that charge
 * accumulation, the damage pipeline, and mitigation behave as designed.
 */
#include "combat.h"
#include <stdio.h>

static void stdout_log(void *ctx, const char *line) { (void)ctx; puts(line); }

static void announce(int r, const gg_combatant *a, const gg_combatant *b)
{
    const gg_combatant *w = r > 0 ? a : (r < 0 ? b : NULL);
    printf("  ---> ");
    if (!w) printf("DRAW (both fell)\n\n");
    else    printf("%s WINS  (%d/%d HP, %d ES left)\n\n",
                   w->name, w->life < 0 ? 0 : w->life, w->max_life, w->energy_shield);
}

int main(void)
{
    gg_rng rng;

    /* ---- Scenario 1: Warrior (Physical, armor + Dodge Roll) vs Fire Drake ---- */
    printf("== Scenario 1: Warrior vs Fire Drake ==\n");
    {
        gg_combatant warrior = {0};
        warrior.name = "Warrior"; warrior.life = warrior.max_life = 130;
        warrior.armor = 90; warrior.evasion = 10;
        warrior.resist[GG_FIRE] = 20;
        warrior.n_skills = 2;
        warrior.skills[0] = (gg_skill){ .name="Cleave", .type=GG_PHYS, .base_damage=16,
            .cooldown_beats=3, .increased_pct=60, .more_pct={35}, .n_more=1,
            .crit_chance=15, .crit_multi=150, .speed_pct=20 };
        warrior.skills[1] = (gg_skill){ .name="DodgeRoll", .is_dodge=1, .cooldown_beats=5 };

        gg_combatant drake = {0};
        drake.name = "FireDrake"; drake.life = drake.max_life = 110;
        drake.armor = 25; drake.resist[GG_FIRE] = 60;
        drake.n_skills = 2;
        drake.skills[0] = (gg_skill){ .name="FlameBreath", .type=GG_FIRE, .base_damage=22,
            .cooldown_beats=4, .crit_chance=5, .crit_multi=150 };
        drake.skills[1] = (gg_skill){ .name="Bite", .type=GG_PHYS, .base_damage=11,
            .cooldown_beats=2, .crit_chance=5, .crit_multi=150 };

        gg_rng_seed(&rng, 1234);
        int r = gg_resolve_fight(&warrior, &drake, &rng, stdout_log, NULL);
        announce(r, &warrior, &drake);
    }

    /* ---- Scenario 2: Witch (Fire spell, Energy Shield) vs the same Drake ----
       Illustrates the design point: her Fire damage is largely wasted on a
       60%-fire-resist enemy. Bring Cold instead. */
    printf("== Scenario 2: Witch (Fire) vs Fire Drake -- wrong element ==\n");
    {
        gg_combatant witch = {0};
        witch.name = "Witch"; witch.life = witch.max_life = 70;
        witch.energy_shield = 60; witch.armor = 10; witch.evasion = 5;
        witch.n_skills = 2;
        witch.skills[0] = (gg_skill){ .name="Firebolt", .type=GG_FIRE, .base_damage=20,
            .cooldown_beats=2, .increased_pct=80, .more_pct={40}, .n_more=1,
            .crit_chance=20, .crit_multi=160, .speed_pct=30 };
        witch.skills[1] = (gg_skill){ .name="DodgeRoll", .is_dodge=1, .cooldown_beats=6 };

        gg_combatant drake = {0};
        drake.name = "FireDrake"; drake.life = drake.max_life = 110;
        drake.armor = 25; drake.resist[GG_FIRE] = 60;
        drake.n_skills = 2;
        drake.skills[0] = (gg_skill){ .name="FlameBreath", .type=GG_FIRE, .base_damage=22,
            .cooldown_beats=4, .crit_chance=5, .crit_multi=150 };
        drake.skills[1] = (gg_skill){ .name="Bite", .type=GG_PHYS, .base_damage=11,
            .cooldown_beats=2, .crit_chance=5, .crit_multi=150 };

        gg_rng_seed(&rng, 1234);
        int r = gg_resolve_fight(&witch, &drake, &rng, stdout_log, NULL);
        announce(r, &witch, &drake);
    }

    return 0;
}
