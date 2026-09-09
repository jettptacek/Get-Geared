# Get Geared

A single-player, PvE auto-battler for the Macintosh SE (System 6.0.8). You build a Diablo/PoE-style character by gearing up between encounters; combat resolves automatically on a timeline. Targets the classic 68000 Toolbox via the Retro68 cross-compiler; 1-bit 512×342 display.

## Language

**Beat**:
The atomic unit of combat time. A whole integer tick. Cooldowns are measured in beats, and a Fight is a fixed-length run of beats. There is no fractional time.
_Avoid_: tick, frame, turn, second.

**Fight**:
One automatic combat between the player's Loadout and a single enemy, resolved over a fixed number of Beats. Both sides act simultaneously each Beat. Ends when one side reaches 0 life, or at Sudden Death.
_Avoid_: battle, round, match.

**Sudden Death**:
The escalation that triggers at the end of a Fight's beat budget to force a resolution when neither side has died (analogous to the Bazaar's "sandstorm").
_Avoid_: overtime, timeout.

**Loadout**:
The player's full combat configuration: equipped Gear (the paper-doll) plus the Skill Gems and Support Gems in the skill panel. What a Fight is fought with.
_Avoid_: build, setup, deck.

**Gear**:
An item equipped into one of the paper-doll's fixed equipment slots. Gear is a pure **stat** source — it carries affixes and contributes to the character's aggregated Stats. Gear does not fire on the timeline.
_Avoid_: equipment (as a synonym), item (too broad — Gems are also items).

**Stat**:
An aggregated character value derived from all equipped Gear (e.g. life, attack/spell damage, a resistance, crit chance, cooldown rate). Skill Gems read Stats to compute what they do. The single bridge between Gear and Skills.
_Avoid_: attribute, property.

**Base Item**:
The un-affixed template a piece of Gear is built on (e.g. "Plate Vest", "Driftwood Wand"). Defines the slot, the Implicit(s), and the Attribute requirement. Crafting and loot add Affixes on top of a Base Item.
_Avoid_: base type (ok informally), template.

**Implicit**:
A Stat the Base Item always grants regardless of rarity or Affixes (e.g. a Plate Vest's base Armor). Not a Prefix or Suffix, and not removed by crafting.
_Avoid_: innate, base stat (ambiguous).

**Item Level**:
The power tier at which a drop or craft rolls — gates which Affix tiers can appear. Higher Item Level → access to stronger Affixes. (All tier-1 in v1.)
_Avoid_: character level (there is none — see [[build-environment]]), ilvl in prose.

**Skill Gem**:
An active ability placed in the skill panel (not in Gear, PoE2-style). Fires on its own cooldown each Beat, computing its effect from the character's Stats. The only thing that drives the player's side of the timeline.
_Avoid_: ability, spell, active (as a noun).

**Support Gem**:
A modifier linked to a Skill Gem that alters how that skill behaves (more damage, faster cooldown, added element, etc.). Has no effect on its own.
_Avoid_: rune, mod, augment.

**Class**:
The identity chosen at the start of a run (Warrior, Witch, Ranger). Sets the player's one starting offensive Skill Gem and a small starting Stat bias. It is **not** a content gate — the Skill Gem and Support Gem pools are shared across all classes.
_Avoid_: archetype, hero, character (the character is the player; the class is what they picked).

**Damage Type**:
One of four flavors all damage carries: **Physical, Fire, Cold, Lightning**. Each elemental type is mitigated by its matching **Resistance**; Physical is mitigated by **Armor**.
_Avoid_: element (when you mean the set incl. Physical), school.

**Resistance**:
A defensive Stat that reduces incoming damage of one elemental Damage Type (Fire/Cold/Lightning). Physical has no resistance — it is reduced by **Armor** instead.
_Avoid_: defense, mitigation (those are the general effect, not this stat).

**Increased**:
An *additive* damage multiplier. All "Increased" sources sum into a single bucket applied once: `× (1 + Σ increased%)`. **Gear** affixes grant Increased — many small mods that stack.
_Avoid_: boosted, bonus (imprecise — Increased is a specific bucket).

**More**:
A *multiplicative* damage multiplier, each applied separately: `× Π(more%)`. **Support Gems** grant More — few, rare, powerful. The reason a linked Skill Gem explodes.
_Avoid_: extra, amplified (imprecise — More is a specific bucket distinct from Increased).

**Armor**:
The Warrior's defensive Stat. Reduces incoming **Physical** damage by a diminishing-returns fraction `armor / (armor + K)`, capped. Does nothing against elemental.
_Avoid_: defense, protection.

**Evasion**:
The Ranger's defensive Stat. A capped **% chance to fully avoid** an incoming hit (all-or-nothing, RNG). Distinct from the Dodge Roll skill, which is a *scheduled, guaranteed* avoid.
_Avoid_: dodge (reserve "dodge" for the Dodge Roll skill), miss chance.

**Energy Shield**:
The Witch's defensive Stat. A buffer pool that absorbs damage **before** Life. Refills between Fights; does **not** recharge mid-Fight (v1).
_Avoid_: shield, barrier, ward.

**Attribute**:
One of three primary character values: **Strength, Dexterity, Intelligence**. Attributes are **pure keys** — they grant no passive bonus. Their only role is **gating** what you can use: armor Gear / Str-typed Gems require Strength, evasion Gear / Dex-typed Gems require Dexterity, energy-shield Gear / Int-typed Gems require Intelligence. Each Class starts biased toward its own Attribute (Warrior→Str, Ranger→Dex, Witch→Int). Because Gear is the source of Attributes, **your Gear determines which Gems you can socket.**
_Avoid_: stat (Attributes are a specific kind of Stat — the gating triangle), main stat.

**Gem Type**:
The Attribute color of a Skill Gem or Support Gem — **Str (red), Dex (green), Int (blue)**. A gem can only be socketed if the character meets its Gem Type's Attribute requirement.
_Avoid_: gem color (informal), element (that's Damage Type, unrelated).

**Run**:
A single playthrough from Class selection to victory or defeat. Roguelike: on defeat you start fresh. Structured as a linear gauntlet of escalating Encounters grouped into Acts, each Act capped by a Boss. Defeating the final Boss wins the Run.
_Avoid_: game, session, playthrough.

**Encounter**:
One node in a Run's gauntlet — a Fight against a specific enemy (or a Boss). Between Encounters the player gears up.
_Avoid_: level, stage, room.

**Rarity**:
The tier of a piece of Gear, governing how many affixes it can hold: **Normal** (white, no affixes — base stats only), **Magic** (blue, up to 1 Prefix + 1 Suffix), **Rare** (yellow, up to 3 Prefixes + 3 Suffixes), **Unique** (orange, fixed hand-authored mods; cannot be crafted on). On the 1-bit display, rarity is shown via border/dither, not color.
_Avoid_: quality (quality is a separate concept if added later), grade, tier (ambiguous).

**Affix**:
A single rollable modifier on a piece of Gear, either a **Prefix** or a **Suffix**. Grants Stats or Attributes.
_Avoid_: mod (informal/acceptable in speech, but "Affix" is canonical), enchantment, property.

**Prefix**:
An Affix slot for "raw power" mods — added/increased damage, Life, Armor, Energy Shield.
_Avoid_: using interchangeably with Suffix.

**Suffix**:
An Affix slot for "qualifier" mods — Resistances, Attributes, crit, speed.
_Avoid_: using interchangeably with Prefix.

**Currency**:
A consumable crafting resource that drops from enemies — the game's only economy (there is no gold). Currencies are **slot-targeted**: each does a specific deterministic action (upgrade rarity, add a random Prefix, add a random Suffix, reroll, remove). The *which-slot* is the player's choice; the *which-mod* is still random.
_Avoid_: gold, money, orb (orb is fine informally, "Currency" is canonical).

**Salvage**:
Breaking down unwanted Gear into a small amount of Currency. The steady currency faucet that gives junk drops a purpose.
_Avoid_: disenchant, scrap, sell (there is no selling — no shop).

**Enemy**:
A hand-authored stat block fought in an Encounter: Life, Armor, three Resistances, and a small list of scripted skills (damage, Damage Type, cooldown) that fire on the same beat timeline as the player. Enemies are **not** built from Gear/Gems — but they use the **same** combat and mitigation math, so Fights are symmetric. A **Boss** is an Enemy with larger numbers and a signature mechanic.
_Avoid_: monster (acceptable in flavor text; "Enemy" is canonical), mob.

**Event**:
A non-combat node in the Run's linear track offering a pick-1-of-N choice of boons — sometimes with a cost or risk. The home of permanent capacity upgrades (+1 skill slot, +1 support socket), alongside currency caches and free crafting.
_Avoid_: encounter (Events are not Fights), room, choice.

## Example dialogue

> **Designer:** The Witch died on the Act boss. Did the Run end?
> **Dev:** No — she lost the Fight, so she spent a **Life**, but she had two left. The Run only ends at zero Lives. Her in-Fight **Life** pool hit zero, that's all.
>
> **Designer:** Why'd she fold so fast? She had tons of Energy Shield.
> **Dev:** The boss was pure Lightning and she had no Lightning **Resistance**. ES soaks the first chunk but it's still just buffer — it doesn't reduce the hit. Resistance would've.
>
> **Designer:** Can we hand her more damage? Slap "increased fire damage" affixes on her gear.
> **Dev:** Those are **Increased** — they all pile into one additive bucket, so the 6th one barely moves the needle. If you want a real spike, give her a **More** multiplier, and that only comes from a **Support Gem** linked to the skill.
>
> **Designer:** Then socket a fire support into her Firebolt.
> **Dev:** Can't yet — it's an Int **Gem** but she's short on **Intelligence**. Attributes are pure keys; she needs Int **Gear** equipped before that gem will go in. Her Gear is what unlocks her Gems.
>
> **Designer:** Ugh. Fine — Transmute a white amulet and craft Int onto it?
> **Dev:** Right call. **Transmute** to Magic, then a **Suffix Shard** for the Int roll. If we're out of Currency, **Salvage** the junk Rares from that last Encounter.

**Lives**:
A run-level resource (starts ~3). Losing a Fight spends one Life; at zero Lives the Run ends. Distinct from **Life**, which is the per-Fight hit-point pool — Lives are how many Fights you can lose, Life is how much damage you survive within one.
_Avoid_: using "Life"/"lives" interchangeably; hearts, continues.
