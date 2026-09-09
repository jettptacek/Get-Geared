#include "loadout.h"
#include <string.h>
#include <stdio.h>

void gg_loadout_stats(const gg_loadout *L, gg_stats *out)
{
    gg_equip_stats(&L->equip, &L->class_base, out);
}

void gg_loadout_build(const gg_loadout *L, gg_combatant *out)
{
    gg_stats st;
    int i;

    memset(out, 0, sizeof *out);
    gg_loadout_stats(L, &st);

    out->name          = L->name;
    out->life          = out->max_life = st.life;
    out->energy_shield = st.energy_shield;
    out->armor         = st.armor;
    out->evasion       = st.evasion;
    out->resist[GG_FIRE]  = st.resist[GG_FIRE];
    out->resist[GG_COLD]  = st.resist[GG_COLD];
    out->resist[GG_LIGHT] = st.resist[GG_LIGHT];

    for (i = 0; i < L->n_skills && out->n_skills < GG_MAX_SKILLS; ++i) {
        const gg_skillsetup *ss = &L->skills[i];
        if (!ss->gem) continue;
        out->skills[out->n_skills++] =
            gg_resolve_skill(ss->gem, ss->supports, ss->n_supports, &st);
    }
}

int gg_loadout_validate(const gg_loadout *L, char *err, int err_sz)
{
    gg_stats st;
    int s, i;

    gg_loadout_stats(L, &st);

    for (s = 0; s < GG_NSLOTS; ++s) {
        const gg_item *it = &L->equip.items[s];
        if (!L->equip.occupied[s] || !it->base) continue;
        if (st.str   < it->base->req_str ||
            st.dex   < it->base->req_dex ||
            st.intel < it->base->req_int) {
            if (err) snprintf(err, err_sz,
                "%s needs Str%d/Dex%d/Int%d, have Str%d/Dex%d/Int%d",
                it->name, it->base->req_str, it->base->req_dex, it->base->req_int,
                st.str, st.dex, st.intel);
            return 0;
        }
    }

    for (i = 0; i < L->n_skills; ++i) {
        const gg_skillsetup *ss = &L->skills[i];
        int k;
        if (ss->gem && !gg_gem_usable(ss->gem->type, ss->gem->req_attr, &st)) {
            if (err) snprintf(err, err_sz, "skill gem %s needs %d %s",
                ss->gem->name, ss->gem->req_attr, gg_gem_type_name(ss->gem->type));
            return 0;
        }
        for (k = 0; k < ss->n_supports; ++k) {
            const gg_support *sp = &ss->supports[k];
            if (!gg_gem_usable(sp->type, sp->req_attr, &st)) {
                if (err) snprintf(err, err_sz, "support gem %s needs %d %s",
                    sp->name, sp->req_attr, gg_gem_type_name(sp->type));
                return 0;
            }
        }
    }
    return 1;
}
