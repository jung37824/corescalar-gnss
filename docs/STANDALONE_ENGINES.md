# CoreScalar GNSS Suite — Standalone Engine Specifications & ABI Overview

All three engines share a **byte-identical zero-copy binary contract**:
- `sizeof(sat_obs_t) == 168 B` (`cs_io_sat_obs_t` === `cs_ins_sat_obs_t` === `cs_nav_sat_obs_t`)
- `sizeof(epoch_t) == 48 B` (`cs_io_gnss_epoch_t` === `cs_ins_gnss_epoch_t` === `cs_nav_epoch_input_t`)
- Zero dynamic heap (`0 B`, verified via `nm -u` and `-Wl,--wrap=malloc/calloc/realloc/free`), zero static `.data/.bss` (`0 B`), zero `libstdc++` (`libc` + `libm` only).

## 1. CoreScalar Nav v1.4.8 (Pro / L1-Lite) — Public C99 ABI (`include/cs_nav.h`)

- **Exported Symbols (7):** `cs_nav_get_abi_version`, `cs_nav_default_config`, `cs_nav_workspace_size`, `cs_nav_init`, `cs_nav_reset`, `cs_nav_step_epoch`, `cs_nav_get_diagnostics`
- **Static Workspace (64-byte aligned):**
  - **Pro (Multi-freq RTK / PPP / HYBRID):** 256 KB (`262,144 B`) recommended (`187,648 B` actual requirement)
  - **L1-Lite (Single-freq L1 RTK / WLS):** 64 KB (`65,536 B`) recommended (`~50.6 KB` actual requirement)
- **Modes:** `CS_NAV_MODE_WLS_ONLY (0)`, `CS_NAV_MODE_GROUND_PPP (1)`, `CS_NAV_MODE_GROUND_RTK (2)`, `CS_NAV_MODE_HYBRID (3, Pro-only bumpless RTK<->PPP handoff)`.
- **Robust Guards:** Partial AR (Top-K 12 DD pairs), Teunissen bootstrapped Ps gate, 3-epoch continuity false-fix guard (`ff50 = 0`), IGG-III robust weighting, Doppler-aided 10 s RTK coasting.

## 2. CoreScalar GNSS/INS ESKF v1.1.2 (Full 49D / Lite 17D) — ABI `0x010100`

- **Exported Symbols (13):** 7 Core (`cs_ins_engine_default_config`, `init`, `align`, `step_imu`, `process_gnss`, `apply_coast_constraints`, `get_solution`) + 6 UAV-Base (`apply_platform_preset`, `apply_mag`, `apply_optflow`, `apply_airspeed`, `apply_minimal_aiding`, `set_uav_transition`).
- **Static Context (`cs_ins_ctx_t`):** `32.41 KB` (`33,192 B`, Lite 17D) / `100.91 KB` (`103,328 B`, Full 49D with 32 ambiguity slots); worst-case stack `784 B` (across 105 functions, limit `<= 1,024 B`).
- **4-Layer Integrity & v1.1.2 5-Layer Kinematic WLS Re-Acquisition FSM:**
  1. Signal & common-mode screening + seamless commercial receiver `±1 ms` (`±299,792.458 m`) integer clock-reset absorption + post-outage atomic non-integer clock resync.
  2. Per-satellite INS-Doppler check + clock-invariant Leaky L1 Code-Doppler Divergence (`LCDD`) for stealth ramp spoofing.
  3. Multi-satellite consensus IGG-III + global NIS atomic rollback + rate-scaled Global & 4-axis CUSUM.
  4. v1.1.2 5-Layer Kinematic WLS Re-Acquisition Guard (dual starvation/blackout gate, C/N0 surge reject, independent 4D Code/Doppler WLS self-consistency, `N_rec = 5` multi-epoch kinematic streak, attitude/bias-preserving partial re-anchor — `0` false re-anchors during active spoofing).
- **Platform Presets:** `LAND` (SHOE/ZUPT/ZARU/NHC/odometer/baro/road-grade), `UAV_MULTI`, `UAV_FIXED` (VTOL/Pitot/wind LPF), `UAV_MINIMAL` (barometer-less thrust/drag/soft-altitude fallback).

## 3. CoreScalar GNSS I/O Add-On v1.0.0 — ABI `0x010000`

- **Exported Symbols (60):** Multi-protocol auto-detect framers (`UBX`, `SBF`, `RTCM 10403.3`, `NMEA $xxHDT`), 5-constellation broadcast ephemeris evaluator (`GPS`/`GAL`/`BDS`/`QZSS` 141 Keplerian + `GLONASS` 28 RK4), 3-to-2 anti-jam band failover combiner, half-cycle/LLI masking, dual-antenna heading priority arbitrator.
- **Static Context (`cs_io_adapter_t`):** `73.69 KB` (`75,456 B`) all-in-one (3 channels: Rover/Base/Aux); worst-case stack `736 B` (`144 B` in unified adapter).
- **Dual-Antenna Anti-Spoofing Fail-Safe:** Baseline collapse (`0.30 m`) or stretch (`2.40 m`) outside nominal `± tol` immediately returns `CS_IO_ERR_REJECTED (-8)` and invalidates the heading slot (`valid = 0`, zero stale-heading hold).
- **Header-Only Integration Bridges (`0 B` core edits):**
  - `cs_io_eskf_bridge.h` — Zero-copy `Add-On -> ESKF v1.1.2`
  - `cs_io_nav_bridge.h` — `Add-On -> Nav v1.4.8` (`valid_mask` bits 5–6 mapping + critical-jam `BASE_DD` suppression)
  - `cs_io_suite_bridge.h` — Parallel 3-engine fan-out & 4-gate output arbitration (`Nav` precision <-> `ESKF` resilient INS)
