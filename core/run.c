#include "run.h"
#include "enemies.h"
#include "loot.h"
#include <string.h>

#define GG_RUN_MAX_STEPS 2000   /* safety: a Run can never out-loop this */

void gg_run_init(gg_run *r, const gg_node *track, int n_nodes,
                 gg_loadout *player, int lives, int item_level, uint32_t seed)
{
    memset(r, 0, sizeof *r);
    r->track          = track;
    r->n_nodes        = n_nodes;
    r->player         = player;
    r->lives          = lives;
    r->item_level     = item_level;
    r->skill_slot_cap = 2;   /* design starting caps */
    r->support_cap    = 2;
    gg_rng_seed(&r->rng, seed);
}

/* A win drops loot; we salvage it straight into Currency so the stash grows. */
static void grant_reward(gg_run *r)
{
    gg_item drop = gg_loot_roll(&r->rng, r->item_level);
    gg_salvage(&r->stash, &drop, &r->rng);
}

static void apply_event(gg_run *r, const gg_node *node)
{
    switch (node->boon) {
    case GG_BOON_CURRENCY:
        r->stash.count[GG_CUR_TRANSMUTE] += node->boon_amount;
        break;
    case GG_BOON_SKILL_SLOT:
        if (r->skill_slot_cap < 5) r->skill_slot_cap++;
        break;
    case GG_BOON_SUPPORT_SLOT:
        if (r->support_cap < 5) r->support_cap++;
        break;
    }
    r->events_taken++;
}

int gg_run_step(gg_run *r)
{
    const gg_node *node;
    if (r->finished || r->pos >= r->n_nodes) { r->finished = 1; return 0; }

    node = &r->track[r->pos];

    if (node->type == GG_NODE_EVENT) {
        apply_event(r, node);
        r->pos++;
        if (r->pos >= r->n_nodes) r->finished = 1;
        return 1;
    }

    /* FIGHT or BOSS */
    {
        gg_combatant player, enemy;
        int result;

        gg_loadout_build(r->player, &player);
        enemy = (node->type == GG_NODE_BOSS) ? gg_boss_make()
                                             : gg_enemy_make(node->enemy_index);

        result = gg_resolve_fight(&player, &enemy, &r->rng, NULL, NULL);

        if (result > 0) {                 /* player won */
            r->fights_won++;
            if (node->type == GG_NODE_BOSS) { r->won = 1; r->finished = 1; return 1; }
            grant_reward(r);
            r->pos++;
            if (r->pos >= r->n_nodes) r->finished = 1;   /* track exhausted w/o boss */
        } else {                          /* loss (or draw) costs a Life; retry node */
            r->fights_lost++;
            if (--r->lives <= 0) r->finished = 1;
        }
        return 1;
    }
}

int gg_run_play(gg_run *r)
{
    int steps = 0;
    while (!r->finished && steps++ < GG_RUN_MAX_STEPS)
        gg_run_step(r);
    r->finished = 1;
    return r->won;
}
