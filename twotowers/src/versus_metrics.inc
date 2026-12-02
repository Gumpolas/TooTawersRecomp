/* P1 telemetry, enabled by the mode's existing log switch. */
static struct {
    uint32_t next, hits_dealt, hits_taken, deaths;
    uint32_t still_check;
    int stationary_enemy;
    int stationary_idle_enemy;
    int enabled, down;
} vs_metrics;

static void vs_metrics_reset(void)
{
    memset(&vs_metrics, 0, sizeof vs_metrics);
    vs_metrics.enabled = (sv_on() && getenv("TT_VS_SVLOG")) || (cq_on() && getenv("TT_VS_CQLOG"));
}

static void vs_metrics_hit(uint32_t victim, uint32_t source, int32_t hp_before)
{
    uint32_t owner;
    if (!vs_metrics.enabled || vs_state != 0 || !vs_have ||
        !coop_va_ok(victim, 0x500u) || hp_before <= (int32_t)MEM32(victim + 0x2FCu)) return;
    if (victim == coop_first_char && source && source != coop_first_char) {
        ++vs_metrics.hits_taken;
        return;
    }
    if (victim == coop_first_char || victim == coop_p2) return;
    owner = coop_va_ok(source, 0x120u) ? MEM32(source + 0x11Cu) : 0;
    if (getenv("TT_VS_CQMEMLOG") && tt_vs_cq_party()) {
        int slot;
        for (slot = 2; slot < 4; ++slot) {
            uint32_t companion = vs_twin_of(slot);
            if (companion && (source == companion || owner == companion))
                tt_dbg("[M50] companion_hit t %u slot %d victim %08X damage %d\n", coop_now(), slot,
                    victim, hp_before - (int32_t)MEM32(victim + 0x2FCu));
        }
    }
    if (source == coop_first_char || owner == coop_first_char) ++vs_metrics.hits_dealt;
}

static void vs_metrics_frame(uint32_t now)
{
    float nearest = 1e9f, here[3];
    int i, down;
    uint32_t player = coop_first_char;
    if (!vs_metrics.enabled || vs_state != 0 || !vs_have ||
        (cq_on() && (!cq29_enabled || cq29_winner))) return;
    if (!coop_va_ok(player, 0x500u)) return;
    down = coop_down[0] || vs_fell[0] || (int32_t)MEM32(player + 0x2FCu) <= 0;
    if (down && !vs_metrics.down) ++vs_metrics.deaths;
    vs_metrics.down = down;
    if (sv26_on() && (!vs_metrics.still_check || now - vs_metrics.still_check >= 250u)) {
        sv26_enemy26 *s;
        vs_metrics.still_check = now;
        vs_metrics.stationary_enemy = 0;
        vs_metrics.stationary_idle_enemy = 0;
        for (s = sv26_enemies26; s; s = s->next) {
            float p[3], dx, dy, dz;
            if (!sv26_active(s->e)) { s->still_since = 0; continue; }
            sv26_xyz26(s->e, p);
            if (sv26_distance(p, 0) >= 30.0f) { s->still_since = 0; continue; }
            dx = p[0] - s->still_at[0]; dy = p[1] - s->still_at[1]; dz = p[2] - s->still_at[2];
            if (!s->still_since || dx * dx + dy * dy + dz * dz >= 1.0f) {
                s->still_since = now;
                memcpy(s->still_at, p, sizeof p);
            } else if (now - s->still_since > 5000u) {
                uint32_t brain = MEM32(s->e + 0x494u);
                vs_metrics.stationary_enemy = 1;
                if (coop_va_ok(brain, 0x240u) && MEM32(brain + 0x58u) <= 2u && !MEM8(s->e + 0x466u))
                    vs_metrics.stationary_idle_enemy = 1;
            }
        }
    }
    if (vs_metrics.next && (int32_t)(now - vs_metrics.next) < 0) return;
    vs_metrics.next = now + 1000u;
    sv26_xyz26(player, here);
    for (i = 0; i < coop_nchars; ++i) {
        uint32_t enemy = coop_chars[i];
        float p[3], dx, dy, dz, d;
        if (cq_on() ? !cq_soldier(enemy, cq_player_villain()) :
            (!sv_standing(enemy) || MEM32(enemy + 0x114u) != 3u)) continue;
        if (enemy == player || enemy == coop_p2) continue;
        sv26_xyz26(enemy, p);
        dx = p[0] - here[0]; dy = p[1] - here[1]; dz = p[2] - here[2];
        d = dx * dx + dy * dy + dz * dz;
        if (d < nearest) nearest = d;
    }
    tt_dbg("[M49] t %u d_near %.2f golpes_dados %u golpes_recibidos %u muertes %u quieto %d quieto_inactivo %d\n",
        now, nearest < 1e9f ? sqrtf(nearest) : -1.0f,
        vs_metrics.hits_dealt, vs_metrics.hits_taken, vs_metrics.deaths, vs_metrics.stationary_enemy, vs_metrics.stationary_idle_enemy);
    if (getenv("TT_VS_CQMEMLOG")) {
        extern uint32_t xbox_ContiguousAllocatedBytes(void);
        extern uint32_t xbox_ContiguousFreeBytes(void);
        tt_dbg("[M49] memory t %u contig_high_water %u contig_free_blocks %u\n", now,
            xbox_ContiguousAllocatedBytes(), xbox_ContiguousFreeBytes());
        if (tt_vs_cq_party()) {
            int slot;
            for (slot = 2; slot < 4; ++slot) {
                uint32_t actor = vs_twin_of(slot);
                if (!coop_va_ok(actor, 0x500u)) continue;
                tt_dbg("[M50] companion t %u slot %d e %08X hp %d state %u at %.2f %.2f %.2f brain %08X\n",
                    now, slot, actor, (int32_t)MEM32(actor + 0x2FCu), MEM32(actor + 0x408u),
                    MEMF(actor + 0xF0u), MEMF(actor + 0xF4u), MEMF(actor + 0xF8u), MEM32(actor + 0x494u));
            }
        }
    }
}
