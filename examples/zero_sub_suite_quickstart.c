/*
 * examples/zero_sub_suite_quickstart.c
 *
 * Host-loop integration skeleton demonstrating CoreScalar's 0-Heap static
 * memory pattern for:
 *   1) Standalone CoreScalar Nav v1.4.8 Pro (Zero-Subscription SSR-PPP)
 *   2) 3-Engine Zero-Subscription Suite (Add-On + Nav Pro + ESKF v1.1.2)
 *
 * Note: Full ESKF and Add-On headers + encrypted .a/.so binaries are supplied
 * in the NDA Evaluation SDK (see docs/EVALUATION_REQUEST.md).
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../include/cs_nav.h"

/* 64-byte aligned caller-owned static SRAM workspace (0 B dynamic heap) */
#if defined(__GNUC__) || defined(__clang__)
#define CS_ALIGN64 __attribute__((aligned(64)))
#else
#define CS_ALIGN64
#endif

#define CS_NAV_PRO_WS_BYTES (262144u) /* 256 KB recommended (187,648 B actual) */

CS_ALIGN64 static uint8_t g_nav_workspace[CS_NAV_PRO_WS_BYTES];
static cs_nav_ctx_t *g_nav_ctx = NULL;

int zero_sub_nav_init(void) {
    cs_nav_config_t cfg;
    cs_nav_status_t st = cs_nav_default_config(CS_NAV_MODE_GROUND_PPP, &cfg);
    if (st != CS_NAV_OK) {
        return (int)st;
    }

    /* Urban driving horizontal dynamics tuning used in PPC-Dataset 6-track bench */
    cfg.sigma_acc_horiz = 1.5;

    size_t required = cs_nav_workspace_size(&cfg);
    if (required > sizeof(g_nav_workspace)) {
        return (int)CS_NAV_ERR_WORKSPACE_SMALL;
    }

    st = cs_nav_init(g_nav_workspace, sizeof(g_nav_workspace), &cfg, NULL, &g_nav_ctx);
    return (int)st;
}

int zero_sub_nav_step(const cs_nav_epoch_input_t *ssr_corrected_epoch,
                      cs_nav_solution_t *out_sol) {
    /* Zero-subscription mode: base_pos_valid == 0, no cellular RTK stream */
    return (int)cs_nav_step_epoch(g_nav_ctx, ssr_corrected_epoch, out_sol);
}

/*
 * -------------------------------------------------------------------------
 * 3-Engine Resilient Zero-Subscription Pattern (with Evaluation SDK headers)
 * -------------------------------------------------------------------------
 *
 * #include "cs_io_suite_bridge.h"
 *
 * static cs_io_adapter_t g_io_adapter;   //  73.69 KB static SRAM (0 B heap)
 * static cs_ins_ctx_t    g_eskf_ctx;     // 100.91 KB Full / 32.41 KB Lite
 * CS_ALIGN64 static uint8_t g_nav_ws[CS_NAV_PRO_WS_BYTES];
 *
 * // 100 Hz IMU tick -> ESKF mechanization & coasting (do_coast at 10 Hz)
 * //   cs_ins_engine_step_imu(&g_eskf_ctx, &imu_sample, odo_opt, baro_opt, do_coast, &eskf_sol);
 * //
 * // Raw receiver UART bytes (UBX / SBF / RTCM3 / NMEA) -> Add-On framer
 * //   cs_io_adapter_feed_rover(&g_io_adapter, rx_buf, rx_len, ...);
 * //   // Dual-antenna spoofing gate automatically returns -8 (Fail-Safe) on baseline anomaly.
 * //
 * // 4-Gate Zero-Subscription Arbitration (1 Hz synchronized epoch):
 * //   Gate 1: ESKF mode == TC_NOMINAL(3) && alert_flags == 0
 * //   Gate 2: RF diagnostics healthy (jam_state < 3)
 * //   Gate 3: Nav PPP converged (sats_used >= 5, sigma_H <= 0.60 m)
 * //   Gate 4: 3D cross-engine agreement ||r_nav - r_eskf|| <= 15.0 m
 * //   -> ALL 4 PASS : Output Nav SSR-PPP pos/vel + ESKF 3-axis attitude
 * //   -> ANY FAILS  : Instant bumpless fallback to ESKF_INS (100% availability)
 */

int main(void) {
    printf("CoreScalar Zero-Subscription Quickstart Skeleton (ABI 0x%06X)\n",
           (unsigned int)CS_NAV_ABI_VERSION);
    printf("Static Nav Pro workspace size: %u bytes (0 B heap)\n",
           (unsigned int)sizeof(g_nav_workspace));
    printf("Link against libcs_nav_pro.a/.so from the CoreScalar Evaluation SDK.\n");
    return 0;
}
