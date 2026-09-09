/*
 * Get Geared - the Run: a roguelike gauntlet state machine (portable C).
 * See CONTEXT.md (Run, Encounter, Lives, Event).
 *
 * A Run walks a linear track of nodes. Fights build the player's combatant from
 * their Loadout and resolve against an authored Enemy; a win advances and drops
 * loot (salvaged into Currency here), a loss spends a Life and you retry. Event
 * nodes grant boons (capacity upgrades or Currency). Beating the Boss wins;
 * running out of Lives ends the Run. No UI - this is the headless rules core.
 */
#ifndef GETGEARED_RUN_H
#define GETGEARED_RUN_H

#include "loadout.h"
#include "crafting.h"
#include "../engine/combat.h"

typedef enum { GG_NODE_FIGHT = 0, GG_NODE_BOSS, GG_NODE_EVENT } gg_node_type;
typedef enum { GG_BOON_CURRENCY = 0, GG_BOON_SKILL_SLOT, GG_BOON_SUPPORT_SLOT } gg_boon_kind;

typedef struct {
    gg_node_type type;
    int          enemy_index;   /* FIGHT: index into the enemy roster */
    gg_boon_kind boon;          /* EVENT: which boon */
    int          boon_amount;   /* EVENT: magnitude (e.g. Currency count) */
} gg_node;

typedef struct {
    int            lives;
    int            pos;
    int            n_nodes;
    const gg_node *track;
    gg_loadout    *player;
    gg_stash       stash;
    int            item_level;
    gg_rng         rng;

    int            skill_slot_cap;   /* design: starts 2, grows to 5 via Events */
    int            support_cap;      /* per-skill, starts 2, grows to 5 */

    int            finished;
    int            won;
    int            fights_won, fights_lost, events_taken;
} gg_run;

void gg_run_init(gg_run *r, const gg_node *track, int n_nodes,
                 gg_loadout *player, int lives, int item_level, uint32_t seed);

/* Process the current node. Returns 1 if a step was taken, 0 if the Run is over. */
int  gg_run_step(gg_run *r);

/* Play to completion (safety-bounded). Returns 1 if the Run was won. */
int  gg_run_play(gg_run *r);

#endif /* GETGEARED_RUN_H */
