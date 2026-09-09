/*
 * Get Geared - authored Enemy stat blocks (portable C). See CONTEXT.md (Enemy).
 *
 * Enemies are hand-authored gg_combatants (not built from Gear/Gems) that use
 * the same combat math as the player. Builders return a FRESH combatant each
 * call (runtime fields zeroed), so the same enemy can be fought repeatedly.
 */
#ifndef GETGEARED_ENEMIES_H
#define GETGEARED_ENEMIES_H

#include "../engine/combat.h"

int          gg_enemy_count(void);
gg_combatant gg_enemy_make(int index);   /* 0..count-1, escalating difficulty */
gg_combatant gg_boss_make(void);         /* the Act boss */

#endif /* GETGEARED_ENEMIES_H */
