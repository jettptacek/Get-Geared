/*
 * Regression tests for the combat engine. Plain C, host gcc, no framework:
 * a tiny assert harness. Two kinds of test:
 *   1. Controlled deterministic checks (no crit/evasion RNG in play) that
 *      pin the damage pipeline and charge cadence to exact numbers.
 *   2. Golden-master checks: the two demo scenarios at a fixed seed must
 *      keep producing the same winner and final HP/ES. Any change to the
 *      pipeline, mitigation, cadence, or PRNG will trip these.
 */
#include "combat.h"
#include <stdio.h>

static int g_fail = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("  ok   %s\n", msg); } \
    else      { printf("  FAIL %s  (%s:%d)\n", msg, __FILE__, __LINE__); g_fail++; } \
} while (0)

/* A passive dummy: lots of Life, no defenses, no skills -> never retaliates. */
static gg_combatant make_dummy(int life)
{
    gg_combatant d = {0};
    d.name = "Dummy"; d.life = d.max_life = life;
    return d;
}

static void test_pipeline_exact(void)
{
    gg_rng rng; gg_rng_seed(&rng, 1);
    printf("[pipeline: base x Increased x More, no crit]\n");

    /* Cleave: 16 base, +60% Increased, x1.35 More, no crit/evasion anywhere.
       Expected per hit: 16 * 1.60 = 25 (int), 25 * 1.35 = 33. */
    gg_combatant atk = {0};
    atk.name = "Atk"; atk.life = atk.max_life = 1000;
    atk.n_skills = 1;
    atk.skills[0] = (gg_skill){ .name="Cleave", .type=GG_PHYS, .base_damage=16,
        .cooldown_beats=2, .increased_pct=60, .more_pct={35}, .n_more=1,
        .crit_chance=0, .crit_multi=150 };

    /* Dummy with exactly one hit's worth of Life -> dies on the first fire. */
    gg_combatant dummy = make_dummy(33);
    int r = gg_resolve_fight(&atk, &dummy, &rng, NULL, NULL);
    CHECK(r == +1,            "attacker wins");
    CHECK(dummy.life == 0,    "33-Life dummy reduced to exactly 0 by one 33-dmg hit");
    CHECK(atk.life == 1000,   "passive dummy never damaged the attacker");
}

static void test_armor_mitigation(void)
{
    gg_rng rng; gg_rng_seed(&rng, 1);
    printf("[mitigation: armor diminishing returns]\n");

    /* 90 armor -> 90/(90+50) = 64% reduction. A 100 phys hit -> 36 dmg. */
    gg_combatant atk = {0};
    atk.name = "Atk"; atk.life = atk.max_life = 1000;
    atk.n_skills = 1;
    atk.skills[0] = (gg_skill){ .name="Hit", .type=GG_PHYS, .base_damage=100,
        .cooldown_beats=2, .crit_multi=150 };

    gg_combatant tank = make_dummy(100);
    tank.armor = 90;
    int r = gg_resolve_fight(&atk, &tank, &rng, NULL, NULL);
    /* 100 Life, 36 per hit -> survives 2 hits (72), dies on the 3rd (108). */
    CHECK(r == +1, "attacker eventually wins through armor");
    CHECK(tank.life <= 0 && tank.life > -40, "tank died on the 3rd mitigated hit, not sooner");
}

static void test_golden_master(void)
{
    gg_rng rng;
    printf("[golden master: demo scenarios are stable at seed 1234]\n");

    /* Scenario 1: Warrior vs Fire Drake -> Warrior wins 67/130. */
    {
        gg_combatant warrior = {0};
        warrior.name = "Warrior"; warrior.life = warrior.max_life = 130;
        warrior.armor = 90; warrior.evasion = 10; warrior.resist[GG_FIRE] = 20;
        warrior.n_skills = 2;
        warrior.skills[0] = (gg_skill){ .name="Cleave", .type=GG_PHYS, .base_damage=16,
            .cooldown_beats=3, .increased_pct=60, .more_pct={35}, .n_more=1,
            .crit_chance=15, .crit_multi=150, .speed_pct=20 };
        warrior.skills[1] = (gg_skill){ .name="DodgeRoll", .is_dodge=1, .cooldown_beats=5 };

        gg_combatant drake = {0};
        drake.name = "FireDrake"; drake.life = drake.max_life = 110;
        drake.armor = 25; drake.resist[GG_FIRE] = 60; drake.n_skills = 2;
        drake.skills[0] = (gg_skill){ .name="FlameBreath", .type=GG_FIRE, .base_damage=22,
            .cooldown_beats=4, .crit_chance=5, .crit_multi=150 };
        drake.skills[1] = (gg_skill){ .name="Bite", .type=GG_PHYS, .base_damage=11,
            .cooldown_beats=2, .crit_chance=5, .crit_multi=150 };

        gg_rng_seed(&rng, 1234);
        int r = gg_resolve_fight(&warrior, &drake, &rng, NULL, NULL);
        CHECK(r == +1 && warrior.life == 67, "Scenario 1: Warrior wins at 67 HP");
    }

    /* Scenario 2: Witch (Fire vs fire-resist) -> Witch wins 59/70. */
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
        drake.armor = 25; drake.resist[GG_FIRE] = 60; drake.n_skills = 2;
        drake.skills[0] = (gg_skill){ .name="FlameBreath", .type=GG_FIRE, .base_damage=22,
            .cooldown_beats=4, .crit_chance=5, .crit_multi=150 };
        drake.skills[1] = (gg_skill){ .name="Bite", .type=GG_PHYS, .base_damage=11,
            .cooldown_beats=2, .crit_chance=5, .crit_multi=150 };

        gg_rng_seed(&rng, 1234);
        int r = gg_resolve_fight(&witch, &drake, &rng, NULL, NULL);
        CHECK(r == +1 && witch.life == 59, "Scenario 2: Witch wins at 59 HP");
    }
}

int main(void)
{
    test_pipeline_exact();
    test_armor_mitigation();
    test_golden_master();
    printf(g_fail ? "\nFAILED (%d)\n" : "\nALL PASS\n", g_fail);
    return g_fail ? 1 : 0;
}
