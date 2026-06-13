# Combat time is discrete Beats, but skills fire via fractional charge accumulation

A Fight resolves over a fixed run of whole-integer **Beats** (no fractional time) — chosen so the 8 MHz 68000 only redraws the timeline once per beat and the engine stays deterministic integer math, testable as portable C off the Mac.

However, whole-beat cooldowns would make every speed affix a coarse whole-beat jump, killing the fine-grained "+N% attack speed" itemization that the Diablo/PoE loot loop depends on. So each Skill Gem instead accumulates **charge** each Beat (rate scaled by speed Stats) and *fires on the Beat where its charge crosses threshold*. Firing is still discrete and beat-aligned; the fractional charge is hidden internal bookkeeping.

This keeps the display/perf model discrete while letting hundreds of small percentage affixes meaningfully shift when skills fire.
