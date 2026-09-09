# Core architecture & autonomous decisions

This documents the headless game-logic core built in `core/` (portable C, no Mac
toolchain) on top of the combat engine in `engine/`. Everything here is
host-testable: `cd core && make test` (75 assertions) and
`cd engine && make test` (7 assertions).

It also flags **every decision I made without you** while you were away — these
are content/balance calls within the locked design (CONTEXT.md + ADRs), not new
design directions. Review and override freely; they're all data, not structure.

## Data flow

```
Gear (Base Item + Affixes)  --gg_equip_stats-->  gg_stats  (the one bridge)
Class base stats           ---------------------^   |
                                                     |  gg_resolve_skill
Skill Gem + Support Gems  ---------------------------+--------> engine gg_skill
                                                                    |
gg_stats (defensive: life/ES/armor/evasion/resist) ----+           |
                                                        v           v
                                              gg_loadout_build --> gg_combatant
                                                                    |
                                                   gg_resolve_fight (engine)
```

- **stats.{h,c}** — `gg_stats` + a `gg_stat_id`-addressed `gg_stats_add`, so
  affixes/implicits/class bases all apply generically. Also the design's
  prefix=power / suffix=qualifier default classification.
- **item.{h,c}** — Gear: Base Item, Rarity (affix caps), Affixes, the paper-doll
  (`gg_equipment`), stat aggregation, and Attribute gating (`gg_can_equip`).
- **gem.{h,c}** — Skill/Support gems and `gg_resolve_skill`: Gear → Increased
  (additive), Supports → More (multiplicative); Gem Type gates on Attributes.
- **loadout.{h,c}** — assembles a combat-ready `gg_combatant`; `..._validate`
  checks every gear req and gem req against aggregated Stats.
- **affixpool.{h,c}** — the authored Affix table + roller (dedup, prefix/suffix,
  item-level gating). Shared by crafting and loot.
- **bases.{h,c}** — the Base Item catalog (3 per slot).
- **crafting.{h,c}** — the slot-targeted currency ladder + Salvage (ADR-0002).
- **loot.{h,c}** — random drops (base → rarity → affixes), Uniques excluded.
- **enemies.{h,c}** — authored Enemy/Boss stat blocks.
- **run.{h,c}** — the roguelike gauntlet state machine (Lives, nodes, Events).

## Decisions I made on my own (review these)

**Stat model.** Offense is split into: a global Increased bucket + per-type
Increased, flat Added per damage type, increased Speed, and crit chance/multi.
This is the minimum that makes the four damage types and the Increased/More
split meaningful. I did **not** add tags like melee/spell/projectile (PoE has
them) — every Increased applies to every skill for now.

**Affix pool (`affixpool.c`).** ~21 affixes, all tier-1, with the value ranges
and flavor names (e.g. "Hale", "of the Bear") I invented. The `item_level` field
exists but nothing gates on it yet — tiers are a later layer.

**Base catalog (`bases.c`).** 3 bases per slot. Defense-typed bases carry the
matching Attribute gate (armor→Str, ES→Int, evasion→Dex). Weapons are the damage
source (implicit Added damage), gated by weapon class (sword→Str, bow→Dex,
wand→Int). Jewelry has no Attribute gate. Numbers are first-pass guesses.

**Crafting specifics.** Transmute adds exactly 1 affix (not 1-2). Chaos rerolls
to a random 4-6 affixes. Salvage yields: Normal→Transmute, Magic→a random Shard,
Rare→Regal (+50% Chaos), Unique→Chaos. All invented; easy to retune.

**Loot rarity weights (`loot.c`).** Rare ≈ 21-30% (scales slightly with item
level), Magic 45%, rest Normal. Magic rolls 1-2 affixes, Rare 4-6. Uniques are
**not** randomly generated (they're authored boss drops, not yet written).

**Enemies (`enemies.c`).** A 4-enemy Act-1 roster (Goblin/Fire Imp/Stone
Golem/Frost Wraith) + Boss "Gravelord", each teaching a mechanic (chip, resist,
armor, evasion). Numbers are untuned.

**Run model (`run.c`).** A **loss costs a Life and you retry the same node**
(Lives = total losses allowed); a win advances and drops loot (auto-salvaged
into Currency for now). Beating the Boss wins. Rewards are not yet
player-choosable, and Events apply boons automatically. `skill_slot_cap` /
`support_cap` are tracked (start 2 → 5 via Events) but not yet enforced against
how many skills/supports a Loadout actually slots — that belongs to the
not-yet-built inventory/equip UI.

## Not built yet (natural next steps)

- Authored Unique items.
- Affix tiers gated by Item Level.
- Persisting a Run (the suspend/resume save) — serialize `gg_run` + `gg_loadout`.
- The Mac UI: wiring `gg_resolve_fight` to a combat screen, and an inventory/
  crafting/equip screen driving this core.
- Player-chosen rewards and the inventory the run drops into.
