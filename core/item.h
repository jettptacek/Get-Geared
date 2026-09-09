/*
 * Get Geared - Gear, Affixes, Rarity, and the paper-doll (portable C).
 *
 * Gear is a pure Stat source (CONTEXT.md): a base type providing implicits +
 * an Attribute requirement, plus rolled Affixes (Prefixes/Suffixes). Equipping
 * all Gear sums into one gg_stats. Rarity caps affix counts:
 *   Normal 0/0, Magic 1/1, Rare 3/3, Unique fixed (uncraftable).
 */
#ifndef GETGEARED_ITEM_H
#define GETGEARED_ITEM_H

#include "stats.h"

typedef enum {
    GG_SLOT_WEAPON = 0, GG_SLOT_OFFHAND, GG_SLOT_HELM, GG_SLOT_CHEST,
    GG_SLOT_GLOVES, GG_SLOT_BOOTS, GG_SLOT_RING, GG_SLOT_AMULET,
    GG_NSLOTS
} gg_slot;

typedef enum {
    GG_NORMAL = 0, GG_MAGIC, GG_RARE, GG_UNIQUE
} gg_rarity;

#define GG_MAX_IMPLICIT 2
#define GG_MAX_PREFIX   3
#define GG_MAX_SUFFIX   3

/* A single stat delta: shared by implicits and affixes. */
typedef struct { gg_stat_id stat; int value; } gg_mod;

typedef struct {
    gg_stat_id  stat;
    int         value;
    int         is_prefix;       /* stored so Uniques can defy the default mapping */
    const char *tier_name;       /* optional label, e.g. "of the Bear"; may be NULL */
} gg_affix;

typedef struct {
    const char *name;
    gg_slot     slot;
    gg_mod      implicit[GG_MAX_IMPLICIT];
    int         n_implicit;
    int         req_str, req_dex, req_int;   /* Attribute gate to equip */
} gg_base;

typedef struct {
    char            name[48];
    const gg_base  *base;
    gg_rarity       rarity;
    gg_affix        prefix[GG_MAX_PREFIX];
    int             n_prefix;
    gg_affix        suffix[GG_MAX_SUFFIX];
    int             n_suffix;
} gg_item;

/* The equipped paper-doll. Items are stored by value; occupied[] flags slots. */
typedef struct {
    gg_item items[GG_NSLOTS];
    int     occupied[GG_NSLOTS];
} gg_equipment;

const char *gg_slot_name(gg_slot s);
const char *gg_rarity_name(gg_rarity r);
int  gg_rarity_max_prefix(gg_rarity r);
int  gg_rarity_max_suffix(gg_rarity r);

/* Make a Normal item from a base. */
gg_item gg_item_make(const gg_base *base);
/* Add an affix; returns 1 on success, 0 if the relevant slot type is full. */
int  gg_item_add_affix(gg_item *it, gg_affix af);
/* How many open prefix / suffix slots remain for the item's rarity. */
int  gg_item_open_prefix(const gg_item *it);
int  gg_item_open_suffix(const gg_item *it);
/* Fold this item's implicits + affixes into a stats accumulator. */
void gg_item_apply(const gg_item *it, gg_stats *out);

/* Recompose the display name from base + rarity + first affix tier names,
 * e.g. "Hale Plate Chest of the Bear". Safe with NULL tier names. */
void gg_item_rename(gg_item *it);

/* ---- paper-doll ---- */
void gg_equip_clear(gg_equipment *e);
void gg_equip_set(gg_equipment *e, const gg_item *it);   /* copies into its base->slot */
void gg_equip_remove(gg_equipment *e, gg_slot s);
/* Aggregate: start from class_base, add every equipped item. */
void gg_equip_stats(const gg_equipment *e, const gg_stats *class_base, gg_stats *out);

/* ---- Attribute gating ----
 * Can this item be equipped given the character's class base + everything
 * currently equipped? (Lenient: checks current totals against the item's req,
 * not counting the item itself.) */
int gg_can_equip(const gg_equipment *e, const gg_stats *class_base, const gg_item *it);

#endif /* GETGEARED_ITEM_H */
