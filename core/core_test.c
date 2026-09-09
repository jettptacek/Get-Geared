/*
 * Get Geared - core game-logic test suite (portable C, host gcc).
 * Grows as core modules land. Covers: stats aggregation, item/affix/rarity,
 * attribute gating, gem resolution (Increased vs More), and an end-to-end
 * Loadout -> gg_combatant -> fight.
 */
#include "stats.h"
#include "item.h"
#include "gem.h"
#include "loadout.h"
#include "affixpool.h"
#include "crafting.h"
#include "bases.h"
#include "loot.h"
#include "enemies.h"
#include "run.h"
#include "../engine/combat.h"
#include <stdio.h>
#include <string.h>

static int g_fail = 0;
#define CHECK(cond, msg) do { \
    if (cond) printf("  ok   %s\n", msg); \
    else { printf("  FAIL %s  (%s:%d)\n", msg, __FILE__, __LINE__); g_fail++; } \
} while (0)

/* ---- shared content for tests ---- */

static const gg_base BASE_PLATE = {
    "Plate Chest", GG_SLOT_CHEST,
    {{GG_STAT_ARMOR, 40}}, 1,
    20, 0, 0           /* requires Str 20 */
};
static const gg_base BASE_ROBE = {
    "Silk Robe", GG_SLOT_CHEST,
    {{GG_STAT_ENERGY_SHIELD, 30}}, 1,
    0, 0, 20           /* requires Int 20 */
};

static const gg_skillgem GEM_SLAM = {
    "Slam", GG_GEM_STR, 14, GG_PHYS, 16, 3, 0, 150, 0
};
static const gg_skillgem GEM_DODGE = {
    "Dodge Roll", GG_GEM_NONE, 0, GG_PHYS, 0, 5, 0, 0, 1
};

static void test_stats(void)
{
    gg_stats s;
    printf("[stats: aggregation + prefix/suffix classification]\n");
    gg_stats_zero(&s);
    gg_stats_add(&s, GG_STAT_LIFE, 50);
    gg_stats_add(&s, GG_STAT_LIFE, 20);
    gg_stats_add(&s, GG_STAT_RES_FIRE, 30);
    gg_stats_add(&s, GG_STAT_INC_FIRE, 25);
    CHECK(s.life == 70,               "two +Life mods sum to 70");
    CHECK(s.resist[GG_FIRE] == 30,    "fire resist routed to resist[FIRE]");
    CHECK(s.inc_type[GG_FIRE] == 25,  "increased fire routed to inc_type[FIRE]");
    CHECK(gg_stat_is_prefix(GG_STAT_LIFE),       "Life is a prefix (power)");
    CHECK(!gg_stat_is_prefix(GG_STAT_RES_FIRE),  "Resistance is a suffix (qualifier)");
    CHECK(!gg_stat_is_prefix(GG_STAT_STR),       "Attribute is a suffix");
    CHECK(gg_stat_attribute(GG_STAT_DEX),        "Dex flagged as an attribute");
}

static void test_item(void)
{
    gg_item it;
    gg_stats s;
    printf("[item: rarity caps, affixes, implicit application]\n");

    it = gg_item_make(&BASE_PLATE);
    CHECK(it.rarity == GG_NORMAL,         "fresh item is Normal");
    CHECK(gg_item_open_prefix(&it) == 0,  "Normal has 0 prefix slots");

    /* Magic: 1 prefix + 1 suffix. */
    it.rarity = GG_MAGIC;
    CHECK(gg_item_add_affix(&it, (gg_affix){GG_STAT_ADD_PHYS, 5, 1, NULL}),
                                          "add 1st prefix to Magic ok");
    CHECK(!gg_item_add_affix(&it, (gg_affix){GG_STAT_INC_PHYS, 10, 1, NULL}),
                                          "2nd prefix rejected (Magic cap 1)");
    CHECK(gg_item_add_affix(&it, (gg_affix){GG_STAT_RES_FIRE, 20, 0, NULL}),
                                          "add 1 suffix to Magic ok");

    gg_stats_zero(&s);
    gg_item_apply(&it, &s);
    CHECK(s.armor == 40,              "implicit armor applied");
    CHECK(s.add_flat[GG_PHYS] == 5,   "prefix added-phys applied");
    CHECK(s.resist[GG_FIRE] == 20,    "suffix fire-res applied");

    it.rarity = GG_RARE;
    CHECK(gg_rarity_max_prefix(GG_RARE) == 3 && gg_rarity_max_suffix(GG_RARE) == 3,
                                      "Rare caps are 3 prefix / 3 suffix");
}

static void test_gating(void)
{
    gg_equipment e;
    gg_stats warrior_base, witch_base;
    gg_item plate;
    printf("[gating: Attributes key Gear and Gems]\n");

    gg_stats_zero(&warrior_base); warrior_base.str = 30;
    gg_stats_zero(&witch_base);   witch_base.intel = 30;

    plate = gg_item_make(&BASE_PLATE);   /* req Str 20 */
    gg_equip_clear(&e);
    CHECK(gg_can_equip(&e, &warrior_base, &plate),  "Warrior (Str30) can equip Str20 plate");
    CHECK(!gg_can_equip(&e, &witch_base, &plate),   "Witch (Str0) cannot equip Str20 plate");

    /* gem usability vs attributes */
    CHECK(gg_gem_usable(GG_GEM_STR, 14, &warrior_base),  "Warrior can socket Str14 Slam gem");
    CHECK(!gg_gem_usable(GG_GEM_STR, 14, &witch_base),   "Witch cannot socket Str14 Slam gem");
    CHECK(gg_gem_usable(GG_GEM_NONE, 0, &witch_base),    "Universal gem (Dodge) always usable");
}

static void test_gem_resolution(void)
{
    gg_stats s;
    gg_support brutality, fast;
    gg_skill sk;
    printf("[gem: resolve Increased (gear) vs More (supports)]\n");

    gg_stats_zero(&s);
    s.add_flat[GG_PHYS] = 5;     /* gear adds +5 phys */
    s.inc_damage = 30;           /* gear: +30% increased damage */
    s.inc_type[GG_PHYS] = 20;    /* gear: +20% increased phys */
    s.crit_chance = 10;          /* gear crit */
    s.inc_speed = 25;            /* gear speed */

    brutality = (gg_support){"Brutality", GG_GEM_STR, 0, 35, 0, 0, 0, 0};
    fast      = (gg_support){"Faster Attacks", GG_GEM_DEX, 0, 0, 15, 5, 0, 0};
    {
        gg_support sup[2]; sup[0] = brutality; sup[1] = fast;
        sk = gg_resolve_skill(&GEM_SLAM, sup, 2, &s);
    }
    CHECK(sk.base_damage == 21,        "base 16 + 5 added phys = 21");
    CHECK(sk.increased_pct == 50,      "Increased = 30 global + 20 phys = 50 (additive)");
    CHECK(sk.n_more == 1 && sk.more_pct[0] == 35, "one More multiplier from Brutality");
    CHECK(sk.speed_pct == 40,          "speed = 25 gear + 15 support = 40");
    CHECK(sk.crit_chance == 15,        "crit = 0 gem + 10 gear + 5 support = 15");
    CHECK(sk.crit_multi == 150,        "crit multi base 150 carried through");

    /* Per-hit pre-mitigation, truncating each step (as the engine does):
       21 -> x1.50 = 31 -> x1.35 = 41. */
    {
        long d = 21; d = d * (100 + sk.increased_pct) / 100; d = d * (100 + 35) / 100;
        CHECK(d == 41, "pipeline math (stepwise int trunc): 21 -> 31 -> 41");
    }

    /* Dodge Roll resolves to a defensive, damage-less skill. */
    sk = gg_resolve_skill(&GEM_DODGE, NULL, 0, &s);
    CHECK(sk.is_dodge && sk.base_damage == 0, "Dodge Roll: defensive, no damage");
    CHECK(sk.speed_pct == 25,                 "Dodge inherits gear speed");
}

static void test_loadout_end_to_end(void)
{
    gg_loadout L;
    gg_combatant player, dummy;
    gg_rng rng;
    char err[128];
    int r;
    printf("[loadout: build a Warrior and fight a dummy]\n");

    memset(&L, 0, sizeof L);
    L.name = "Warrior";
    gg_stats_zero(&L.class_base);
    L.class_base.life = 90;
    L.class_base.str  = 30;

    /* Equip a Magic Plate: +5 added phys (prefix), +20 fire res (suffix). */
    {
        gg_item plate = gg_item_make(&BASE_PLATE);
        plate.rarity = GG_MAGIC;
        gg_item_add_affix(&plate, (gg_affix){GG_STAT_ADD_PHYS, 5, 1, NULL});
        gg_item_add_affix(&plate, (gg_affix){GG_STAT_RES_FIRE, 20, 0, NULL});
        gg_equip_set(&L.equip, &plate);
    }

    /* Skills: Slam + a Brutality support, plus Dodge Roll. */
    L.n_skills = 2;
    L.skills[0].gem = &GEM_SLAM;
    L.skills[0].n_supports = 1;
    L.skills[0].supports[0] = (gg_support){"Brutality", GG_GEM_STR, 0, 35, 0, 0, 0, 0};
    L.skills[1].gem = &GEM_DODGE;

    CHECK(gg_loadout_validate(&L, err, sizeof err), "Warrior loadout is legal");

    gg_loadout_build(&L, &player);
    CHECK(player.max_life == 90,            "max life = class base 90");
    CHECK(player.armor == 40,               "armor from plate implicit");
    CHECK(player.resist[GG_FIRE] == 20,     "fire res from plate suffix");
    CHECK(player.n_skills == 2,             "two skills assembled");
    CHECK(player.skills[0].base_damage == 21 && player.skills[0].more_pct[0] == 35,
                                            "Slam resolved with gear+support");

    /* Slam hits for 21*1.35=28 phys (no Increased here). Dummy has 60 life. */
    dummy = (gg_combatant){0};
    dummy.name = "Dummy"; dummy.life = dummy.max_life = 60;
    gg_rng_seed(&rng, 7);
    r = gg_resolve_fight(&player, &dummy, &rng, NULL, NULL);
    CHECK(r == +1, "Warrior defeats the dummy");

    /* Now prove gating bites: swap to a Robe (needs Int 20) the Warrior lacks. */
    {
        gg_loadout bad = L;
        gg_item robe = gg_item_make(&BASE_ROBE);
        gg_equip_clear(&bad.equip);
        gg_equip_set(&bad.equip, &robe);
        CHECK(!gg_loadout_validate(&bad, err, sizeof err),
              "Warrior cannot wear an Int-gated Robe");
    }
}

static int affix_total(const gg_item *it) { return it->n_prefix + it->n_suffix; }

static int has_duplicate_stat(const gg_item *it)
{
    gg_affix all[GG_MAX_PREFIX + GG_MAX_SUFFIX];
    int n = 0, i, j;
    for (i = 0; i < it->n_prefix; ++i) all[n++] = it->prefix[i];
    for (i = 0; i < it->n_suffix; ++i) all[n++] = it->suffix[i];
    for (i = 0; i < n; ++i)
        for (j = i + 1; j < n; ++j)
            if (all[i].stat == all[j].stat) return 1;
    return 0;
}

static void test_crafting(void)
{
    gg_rng rng;
    gg_item it;
    gg_stash st;
    printf("[crafting: slot-targeted currency ladder]\n");

    /* Transmute: Normal -> Magic with exactly one affix. */
    gg_rng_seed(&rng, 99);
    it = gg_item_make(&BASE_PLATE);
    CHECK(gg_craft_transmute(&it, &rng, 1), "Transmute a Normal succeeds");
    CHECK(it.rarity == GG_MAGIC && affix_total(&it) == 1, "-> Magic with 1 affix");
    CHECK(!gg_craft_transmute(&it, &rng, 1), "Transmute on non-Normal rejected");

    /* Prefix slots cap at 1 for Magic. */
    it = gg_item_make(&BASE_PLATE); it.rarity = GG_MAGIC;
    CHECK(gg_craft_add_prefix(&it, &rng, 1), "add Prefix to empty Magic ok");
    CHECK(!gg_craft_add_prefix(&it, &rng, 1), "2nd Prefix rejected (Magic cap)");
    CHECK(gg_craft_add_suffix(&it, &rng, 1), "add Suffix still ok");

    /* Regal: Magic -> Rare, +1 affix. */
    {
        int before = affix_total(&it);
        CHECK(gg_craft_regal(&it, &rng, 1), "Regal a Magic succeeds");
        CHECK(it.rarity == GG_RARE && affix_total(&it) == before + 1, "-> Rare, +1 affix");
    }

    /* Chaos: reroll a Rare to 4..6 affixes, within caps, no duplicate stats. */
    CHECK(gg_craft_chaos(&it, &rng, 1), "Chaos a Rare succeeds");
    CHECK(affix_total(&it) >= 4 && affix_total(&it) <= 6, "Chaos yields 4..6 affixes");
    CHECK(it.n_prefix <= 3 && it.n_suffix <= 3, "Chaos respects 3/3 caps");
    CHECK(!has_duplicate_stat(&it), "Chaos never duplicates a stat");

    /* Annul: removes exactly one affix. */
    {
        int before = affix_total(&it);
        CHECK(gg_craft_annul(&it, &rng), "Annul succeeds on an affixed item");
        CHECK(affix_total(&it) == before - 1, "Annul removes one affix");
    }

    /* Stash gating + Salvage faucet. */
    memset(&st, 0, sizeof st);
    {
        gg_item normal = gg_item_make(&BASE_PLATE);
        CHECK(!gg_craft_apply(&st, GG_CUR_TRANSMUTE, &normal, &rng, 1),
              "craft_apply fails with empty stash");
        st.count[GG_CUR_TRANSMUTE] = 1;
        CHECK(gg_craft_apply(&st, GG_CUR_TRANSMUTE, &normal, &rng, 1),
              "craft_apply works with 1 Transmute");
        CHECK(st.count[GG_CUR_TRANSMUTE] == 0, "Transmute consumed from stash");
    }
    {
        gg_item rare = gg_item_make(&BASE_PLATE); rare.rarity = GG_RARE;
        int before = st.count[GG_CUR_REGAL];
        gg_salvage(&st, &rare, &rng);
        CHECK(st.count[GG_CUR_REGAL] == before + 1, "Salvaging a Rare yields a Regal");
    }
}

static void test_loot(void)
{
    gg_rng rng;
    int s, n, i, bad_caps = 0, bad_class = 0, bad_slot = 0, dups = 0, empty_name = 0;
    int seen[GG_UNIQUE + 1] = {0};
    printf("[loot: generated drops obey all item invariants]\n");

    gg_rng_seed(&rng, 2024);
    for (s = 0; s < GG_NSLOTS; ++s) {
        for (n = 0; n < 300; ++n) {
            gg_item it = gg_loot_roll_slot(&rng, (gg_slot)s, 5);
            seen[it.rarity]++;
            if (!it.base || it.base->slot != (gg_slot)s) bad_slot++;
            if (it.n_prefix > gg_rarity_max_prefix(it.rarity) ||
                it.n_suffix > gg_rarity_max_suffix(it.rarity)) bad_caps++;
            for (i = 0; i < it.n_prefix; ++i) if (!it.prefix[i].is_prefix) bad_class++;
            for (i = 0; i < it.n_suffix; ++i) if (it.suffix[i].is_prefix)  bad_class++;
            if (has_duplicate_stat(&it)) dups++;
            if (it.name[0] == '\0') empty_name++;
        }
    }
    CHECK(bad_slot == 0,   "every drop's base matches the requested slot");
    CHECK(bad_caps == 0,   "no drop exceeds its rarity's affix caps");
    CHECK(bad_class == 0,  "prefixes are prefixes and suffixes are suffixes");
    CHECK(dups == 0,       "no drop has a duplicated stat");
    CHECK(empty_name == 0, "every drop has a composed name");

    /* Distribution sanity: all three generatable rarities appear; no Uniques. */
    CHECK(seen[GG_NORMAL] > 0 && seen[GG_MAGIC] > 0 && seen[GG_RARE] > 0,
          "Normal/Magic/Rare all appear over many rolls");
    CHECK(seen[GG_UNIQUE] == 0, "loot never randomly generates Uniques");
}

static void test_enemies(void)
{
    gg_combatant g, imp, boss;
    printf("[enemies: authored stat blocks are fresh and sane]\n");
    CHECK(gg_enemy_count() == 4, "roster has 4 Act-1 enemies");
    g = gg_enemy_make(0);
    CHECK(g.life == g.max_life && g.life > 0, "enemy spawns at full life");
    imp = gg_enemy_make(1);
    CHECK(imp.resist[GG_FIRE] == 40, "Fire Imp resists fire");
    boss = gg_boss_make();
    CHECK(boss.life == 170 && boss.n_skills == 2, "Boss has 170 life and 2 skills");
}

/* A 7-node Act 1 track: 4 fights, 2 events, then the boss. */
static const gg_node ACT1[] = {
    { GG_NODE_FIGHT, 0, 0, 0 },
    { GG_NODE_FIGHT, 1, 0, 0 },
    { GG_NODE_EVENT, 0, GG_BOON_CURRENCY, 3 },
    { GG_NODE_FIGHT, 2, 0, 0 },
    { GG_NODE_FIGHT, 3, 0, 0 },
    { GG_NODE_EVENT, 0, GG_BOON_SKILL_SLOT, 0 },
    { GG_NODE_BOSS,  0, 0, 0 },
};
#define ACT1_N ((int)(sizeof ACT1 / sizeof ACT1[0]))

static const gg_skillgem GEM_CLEAVE = { "Cleave", GG_GEM_STR, 0, GG_PHYS, 16, 3, 0, 150, 0 };

static void test_run(void)
{
    printf("[run: gauntlet state machine, win and lose paths]\n");

    /* --- Win path: a juiced Warrior clears the Act. --- */
    {
        gg_loadout L;
        gg_run r;
        memset(&L, 0, sizeof L);
        L.name = "Warrior";
        gg_stats_zero(&L.class_base);
        L.class_base.life = 160;
        L.class_base.armor = 60;
        L.class_base.str = L.class_base.dex = L.class_base.intel = 80;
        L.class_base.add_flat[GG_PHYS] = 10;
        L.class_base.inc_damage = 120;
        L.class_base.inc_type[GG_PHYS] = 60;
        L.class_base.crit_chance = 40;
        L.class_base.crit_multi = 100;
        L.n_skills = 1;
        L.skills[0].gem = &GEM_CLEAVE;
        L.skills[0].n_supports = 2;
        L.skills[0].supports[0] = (gg_support){"More A", GG_GEM_STR, 0, 50, 0, 0, 0, 0};
        L.skills[0].supports[1] = (gg_support){"More B", GG_GEM_STR, 0, 50, 0, 0, 0, 0};

        gg_run_init(&r, ACT1, ACT1_N, &L, 5, 5, 4242);
        gg_run_play(&r);

        CHECK(r.finished, "win run reaches a terminal state");
        CHECK(r.won, "strong Warrior beats the Act boss");
        CHECK(r.lives == 5 - r.fights_lost, "Lives = start - losses (invariant)");
        CHECK(r.events_taken == 2, "both Event nodes were taken");
        CHECK(r.skill_slot_cap == 3, "skill-slot Event raised the cap 2 -> 3");
        CHECK(r.stash.count[GG_CUR_TRANSMUTE] >= 3, "currency Event + drops filled the stash");
    }

    /* --- Lose path: a frail Warrior with one Life cannot clear it. --- */
    {
        gg_loadout L;
        gg_run r;
        memset(&L, 0, sizeof L);
        L.name = "Frail";
        gg_stats_zero(&L.class_base);
        L.class_base.life = 15;
        L.class_base.str = 40;
        L.n_skills = 1;
        L.skills[0].gem = &GEM_CLEAVE;

        gg_run_init(&r, ACT1, ACT1_N, &L, 1, 1, 4242);
        gg_run_play(&r);

        CHECK(r.finished && !r.won, "frail Warrior loses the Run");
        CHECK(r.lives == 0, "Run ended because Lives hit 0");
    }
}

int main(void)
{
    test_stats();
    test_item();
    test_gating();
    test_gem_resolution();
    test_loadout_end_to_end();
    test_crafting();
    test_loot();
    test_enemies();
    test_run();
    printf(g_fail ? "\nFAILED (%d)\n" : "\nALL PASS\n", g_fail);
    return g_fail ? 1 : 0;
}
