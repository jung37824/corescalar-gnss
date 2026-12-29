# CoreScalar Zero-Subscription GNSS Navigation Suite

**Languages:** **English** | [한국어 (Korean)](README_KR.md)

**Eliminate Recurring GNSS Correction Fees ($0/mo) and RTK Cellular Modems — Pure ISO C99, Zero-Heap On-Device Positioning (`Nav v1.4.8`), Tightly-Coupled Anti-Jamming ESKF (`v1.1.2`), and Multi-Protocol Dual-Antenna Add-On (`v1.0.0`)**

Developed by **CoreScalar Inc.** *(NVIDIA Inception Program Member)* | Patent Pending

[![Language](https://img.shields.io/badge/Language-ISO%20C99%20(Strict)-blue.svg)](#2-unified-3-engine-architecture--memory-footprint)
[![Dynamic Heap](https://img.shields.io/badge/Dynamic%20Heap-0%20Bytes%20(Audited)-brightgreen.svg)](#2-unified-3-engine-architecture--memory-footprint)
[![Zero-Sub Wins](https://img.shields.io/badge/Zero--Sub%20vs%20Paid-6%2F6%20Tracks%20Won-brightgreen.svg)](#1-zero-subscription-0-vs-paid-corrections--real-world-benchmark)
[![Availability](https://img.shields.io/badge/Urban%20Availability-100.0%25-brightgreen.svg)](#1-zero-subscription-0-vs-paid-corrections--real-world-benchmark)
[![Anti-Jamming](https://img.shields.io/badge/Attack%20C%20C3%20Suppression-100%25%20(60%2F60)-blue.svg)](#32-corescalar-gnssins-eskf-v112--standalone-anti-jamming--anti-spoofing)
[![Animal Tag](https://img.shields.io/badge/L1--Lite%20Animal%20Tag-50.6%20KB%20%7C%200.00%25%20False%20Shock-blue.svg)](#13-ultra-low-power-use-case--animal-tag--livestock-virtual-fence-nav-v148-l1-lite)

> **Public Benchmark, Architecture & ABI Repository:**
> CoreScalar's core algorithms and parsers are proprietary, patent-pending OEM software. **No internal source code (`src/*`) or compiled binaries are hosted here.** This repository publishes verified real-world benchmarks (PPC-Dataset 6 urban tracks, Norway JammerTest 2024 EW suite, real 84.55 MB u-blox ZED-F9P `.ubx` logs, and ultra-low-power animal-tag / virtual-fence benchmarks), 300 DPI charts, OEM zero-subscription hardware guides, public C99 ABI headers, and integration skeletons. Qualified engineering teams may request a **serialized, AES-256 encrypted evaluation binary SDK** at **`k.jung@corescalar.com`** — see [`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md).

---

## Why Zero-Subscription ($0) GNSS Navigation?

Outside of specialized **1–5 cm survey-grade RTK** applications, commercial fleet trackers, micromobility vehicles, wildlife/livestock tags, delivery/patrol robots, and industrial UAVs pay recurring monthly fees for **basic paid correction services (DGNSS or commercial global PPP/SSR)** and **cellular data plans** solely because standard GPS (3–5 m open-sky / 10–30 m urban) is inadequate.

CoreScalar combines **free-to-air satellite augmentation** (**Galileo HAS E6-B**, **QZSS MADOCA-PPP L6E / CLAS L6D**, **SouthPAN**, **regional SBAS/KASS**) with three frozen, zero-heap pure C99 on-device engines:

1. **Zero Recurring Subscription & Optional Zero Cellular BOM:** Achieve **15–30 cm open-sky** and **sub-meter to ~1.5 m urban** accuracy with **$0 correction fees** and no mandatory cellular correction modem.
2. **100% Urban Availability & Overpass Spike Suppression:** Beat paid standalone DGNSS/PPP on **6/6 real urban driving tracks**, eliminating the 5–35% urban dropouts and 40–199 m overpass spikes typical of standalone GNSS receivers.
3. **Deterministic Embedded Footprint & Anti-Jamming Safety:** Runs directly on existing host MCUs (**32.4–431 KB static SRAM** depending on tier: `50.6 KB` L1-Lite standalone up to `~431 KB` 3-Engine Full Suite; **0 B dynamic heap**, **0 B `.data/.bss`**, zero `libstdc++`, max stack `<= 784 B`) with built-in jamming/spoofing defense and dual-antenna `-8` Fail-Safe gating.

---

## 1. Zero-Subscription ($0) vs. Paid Corrections — Real-World Benchmark

Evaluated on the public **PPC-Dataset** (6 real urban-to-open-sky driving tracks across Nagoya and Tokyo, 1 Hz synchronized evaluation) with **zero base station (`base_pos_valid = 0`)** on CoreScalar configurations.

> **Conservative Fairness Protocol:** To avoid overstating performance, the paid PPP baseline (`PAID_PPP_RTKLIB`) received **noiseless** post-processed Final SP3/CLK orbits, whereas CoreScalar `$0` configurations intentionally injected **Galileo HAS / QZSS MADOCA-PPP equivalent correlated SISRE noise** (`sigma_orb = 0.05 m`, `sigma_clk = 0.08 m`, `tau = 300 s`, seed `20261226`).

![Zero-Subscription vs Paid Corrections 6-Track P50 & 2D RMS](docs/charts/fig1_zero_sub_vs_paid_6track_p50_rms.png)

### 1.1 Executive 6-Track Comparison Summary (1 Hz Clean)

| Configuration (6 Tracks, 1 Hz Clean) | Subscription / Cellular | Output Availability | 1 Hz P50 Range (6 Tracks) | 1 Hz 2D RMS Range (6 Tracks) | Max Urban Spike (Tokyo run1 / run2) | Key Result |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **Paid Basic DGNSS** (`RTKLIB DGNSS`, base station) | **Paid** | `98.4–100%` | `1.42–6.23 m` | `6.86–36.88 m` | `593.6 m / 39.8 m` | Typical paid code-differential terminal |
| **Paid Final PPP** (`RTKLIB Final PPP`, noiseless) | **Paid** | `65.0–94.8%` | `1.14–1.96 m` | `2.38–12.38 m` | `152.2 m / 199.5 m` | Typical paid global PPP/SSR standalone |
| **Paid RTK Standalone Ref.** (`2E_IO_NAV`, base) | **Paid** | Fix `5.2–38.5%`* | `0.27–1.13 m` | `3.58–27.61 m` | `—` | Urban dropout ref. *(1–5 cm survey RTK excluded)* |
| **CoreScalar $0 Standard** (`Add-On + Nav Pro`, IMU-less) | **$0** | **`100.0%`** | **`0.53–1.31 m`** *(mean 0.93 m)* | **`1.50–8.73 m`** *(mean 4.60 m)* | `160.0 m / 42.8 m` | **Wins 6/6 tracks vs. Paid DGNSS & Paid PPP** |
| **CoreScalar $0 Resilient** (`3-Engine Suite`, 6-axis IMU) | **$0** | **`100.0%`** | `0.61–12.95 m` *(Tokyo 0.61–1.56 m)* | Tokyo **`1.58–5.12 m`** *(Nagoya 11.5–26.6 m)* | **`9.45 m / 11.87 m`** | **Best Tokyo spike suppression · C3 Jam 60/60 (10/10 per track)** |

*\*Note: `PAID_RTK_STANDALONE_REF` reports `RTK-Fixed %` (`5.19–38.52%`), not total output availability. Full 49-row CSV in [`benchmarks/ppc_6track_paid_vs_zerobase_summary.csv`](benchmarks/ppc_6track_paid_vs_zerobase_summary.csv) and full report in [`benchmarks/paid_vs_zerobase_benchmark_report.md`](benchmarks/paid_vs_zerobase_benchmark_report.md).*

![Zero-Subscription Availability & Urban Spike Suppression](docs/charts/fig2_zero_sub_availability_and_spikes.png)

### 1.2 Two-Track OEM Product Positioning & Honest Disclosures

- **Track A — General Telematics & Mobility (`Add-On + Nav Pro`, ~330 KB rec. / ~257 KB act. SRAM, IMU-less):** Wins **6/6 tracks** against both `PAID_DGNSS` and `PAID_PPP` with **100% availability** and `0.53–1.31 m` 6-track P50 (`0.42–0.44 m` in open-sky segments on `tokyo/run2` under noiseless Precise PPP). Ideal for trackers, shared micromobility, and existing boards without an IMU.
- **Track B — Urban Overpass & Anti-Jamming Resilience (`3-Engine Full Suite`, ~431 KB rec. / ~358 KB act. SRAM, 6-axis IMU):** Cuts `tokyo/run2` worst-case spike from `199.5 m` (Paid PPP) / `42.8 m` (GNSS-only) down to **`11.87 m`** (`tokyo/run1`: `593.6 m / 160.0 m -> 9.45 m`) and suppresses **60/60 (10/10 per track, 100%)** Attack C `C3` jamming epochs across all 6 tracks.
- **Optional Dual-Antenna (`CS_ZERO_2ANT`):** Engineered for **static/low-speed true-North Yaw lock** and **instant `-8` Fail-Safe spoofing rejection**, not universal open-sky absolute error reduction (`tokyo/run3` improved `5.12 -> 4.69 m`, while `nagoya/run2` regressed `26.63 -> 44.66 m`; calibrated IMU boresight required).
- **Transparent Engineering Disclosures:**
  1. **Market Boundary:** Explicitly excludes replacing 1–5 cm open-sky survey/geodetic RTK subscriptions (except in Japan via free QZSS CLAS or regions with verified free public NTRIP).
  2. **Nagoya Urban Canyon 4-Gate Behavior:** On `nagoya/run1–3`, severe urban canyon multipath induced standalone ESKF drift, causing the conservative 15 m 4-gate safety arbiter to cap 1 Hz PPP adoption at `14.54–45.82%` (vs. `61.03–77.50%` in Tokyo), resulting in higher RMS for `3-Engine` than `Add-On + Nav Pro`.
  3. **Initial Convergence (0–5 min):** Free satellite SSR requires ~2–5 min to reach 15–30 cm steady state, but **outputs continuously from t = 0 s**: `0–30 s` (`1.0–2.0 m` broadcast/SBAS) -> `30 s–1 min` (`0.5–1.2 m`, paid DGNSS class) -> `1–2 min` (`0.3–0.6 m`). On `tokyo/run2` Warm Start, `CS_ZERO_NAV_ONLY` reached `0.50 m` in `10 s` and `0.30 m` at `56 s`.
  4. **Pre-EVK Archive Baseline:** Benchmark uses CODE MGEX archive SP3/CLK/OSB + `igs20.atx` PCO + phase wind-up with real-time SISRE noise injection (not live RF E6/L6 broadcasts). See [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md) for next-gen E6/L6 hardware BOMs (`ZED-X20P`, `mosaic-X5/G5`, `UM980/UM982`, `LG290P`) and 8-region free augmentation maps.

### 1.3 Ultra-Low-Power Use Case — Animal Tag & Livestock Virtual Fence (`Nav v1.4.8 L1-Lite`)

For battery-constrained wildlife collars, livestock virtual-fence tags, and intermittent-burst IoT trackers running on L1-only chips and Cortex-M4F MCUs (**`50.62 KB` / `51,840 B` static SRAM**, **`0 B` heap**, zero cellular correction fees), see the dedicated benchmark folder: **[`use-cases/animal-tag/`](use-cases/animal-tag/README.md)** ([한국어](use-cases/animal-tag/README_KR.md)).

| Evaluation Suite (`Nav v1.4.8 L1-Lite`, `50.62 KB` SRAM) | CoreScalar `L1-Lite` Result | Baseline / Reference | Engineering Takeaway |
| :--- | :---: | :---: | :--- |
| **T1. Real RINEX Intermittent Burst Cutoff** *(392 bursts, 6 tracks)* | P50 **`1.67 m`** @ 5 s, `<10 m`: **`91.3%`**, Mean RF **`1.26 s`**, `>20 m` spike `4.3%` | RTKLIB L1 Single: P50 `4.56 m`, `<10 m`: `69.0%`, `>20 m` spike `15.1%` | Quality-gated early RF cutoff cuts RF on-time while suppressing `>20 m` spikes |
| **T2. Livestock Virtual Fence + NLOS Stress** *(1,800 s, +25 m NLOS)* | **CS Burst-PPP:** P50 **`1.20 m`**, P95 **`2.12 m`**, Max **`3.33 m`**, False Shock **`0.00%`** | Single-epoch WLS: `0.67–0.78%` false shock (`1.67%` under NLOS) | Zero false shocks across 1,800 s grazing 3 m inside boundary |
| **T3. Hardware-Modeled Tag Battery Life** *(3.77 s eff. Hot-Start RF, 10-yr cap)* | LiteTrack 330 (1C, 144/d): **`4.74 yr`** · V-Fence (1,800 mAh, 288/d): **`1.11 yr`** | Legacy 20 s (12 / 22 mA): `1.46 / 0.85 yr` · V-Fence: `0.25 / 0.14 yr` | **3.2–8.1× modeled battery extension** (capped at 10-yr Li-SOCl₂ shelf life) |
| **T4/T5. Onboard Batch TX & RF:CPU Energy Audit** | **`-90.0%` TX energy** (`10 B` vs. `120 B` cloud snapshot) · **RF:CPU = `681:1`** | CPU overhead **`0.15%`** of 3.77 s RF (`< 0.5%` gate PASS) | Eliminates raw-snapshot uplink bloat with negligible MCU compute cost |

*\*Transparency Note: RF on-time and accuracy are measured on real RINEX (PPC-Dataset proxy) and synthetic canopy/virtual-fence stress tests; battery life is a datasheet-current-coupled SIL model assuming Warm/Hot Start (cached/predicted ephemeris; true Cold Start requires ~30 s broadcast acquisition) with a practical 10-year Li-SOCl₂ shelf-life cap.*

---

## 2. Unified 3-Engine Architecture & Memory Footprint

All three frozen engines interoperate via **byte-identical `168 B` satellite observation / `48 B` epoch structures** and header-only bridges (`0 B` core edits), verified with `-std=c99 -O3 -fno-fast-math -Wall -Wextra -Werror -pedantic` and `-Wl,--wrap=malloc/calloc/realloc/free`. *(All KB figures below use binary KiB = 1,024 B.)*

| Component / Stack | Version & ABI | Static SRAM (0-Heap, KiB) | `.data` / `.bss` | Max Stack | Exported C99 Symbols | Runtime Latency (x86_64) |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **CoreScalar Nav** *(Pro / L1-Lite)* | `v1.4.8` (`0x010402`) | `256 KB` rec. (`183.3 KB` / `187,648 B` act.) / `64 KB` rec. (`50.6 KB` / `51,840 B` act.) | `0 B / 0 B` | Bounded | `7` | `25.2–137.0 µs/ep` |
| **CoreScalar GNSS/INS ESKF** *(Full 49D / Lite 17D)* | `v1.1.2` (`0x010100`) | `100.91 KB` (`103,328 B`) / `32.41 KB` (`33,192 B`) | `0 B / 0 B` | `784 B` | `13` | `15.4–21.0 µs/ep` (`IMU ~1.9 µs`) |
| **CoreScalar GNSS I/O Add-On** *(UBX/SBF/RTCM3/NMEA)* | `v1.0.0` (`0x010000`) | `73.69 KB` (`75,456 B`) | `0 B / 0 B` | `736 B` | `60` | `6.08–10.28 µs/ep` |
| **Zero-Sub Standard** (`Add-On + Nav Pro`) | 2-Engine (`cs_io_nav_bridge.h`) | **~`330 KB`** rec. *(~`257 KB` act.)* | `0 B / 0 B` | `<= 736 B` | Zero-Copy | `96.0–137.0 µs/ep` |
| **Zero-Sub Resilient** (`3-Engine Full Suite`) | 3-Engine (`cs_io_suite_bridge.h`) | **~`431 KB`** rec. *(~`358 KB` act.)* | `0 B / 0 B` | `<= 784 B` | Zero-Copy | `110.1–208.3 µs/ep` |

---

## 3. Standalone Engine Performance Benchmarks

Each CoreScalar engine can be deployed independently or combined through the zero-copy bridge layer.

### 3.1 CoreScalar Nav v1.4.8 — Standalone GNSS Positioning (`Pro` & `L1-Lite`)

Multi-constellation RTK, PPP, WLS, and Pro-only **bumpless RTK <-> PPP Hybrid handoff** (`CS_NAV_MODE_HYBRID`) with Partial AR and 3-epoch false-fix guards (`0` false fixes across all benchmarks).

#### A. Urban & JammerTest Standalone Verification (`heap = 0`, `NaN = 0`, `False-Fix = 0`)

| Dataset / Scenario | Edition & Mode | Valid Epochs | RTK Fix Rate | False-Fix | 2D RMS | Avg Latency |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| `sample_urban_drive` (Rover + Base) | **Nav Pro** (`GROUND_RTK` / `HYBRID`) | `120 / 120` | **`100.0%`** | **`0`** | **`2.2 mm`** (`0.0022 m`) | `61.2–62.1 µs/ep` |
| `sample_urban_drive` (Rover + Base) | **Nav L1-Lite** (`GROUND_RTK`, `50.6 KB` act.) | `120 / 120` | **`98.3%`** | **`0`** | **`4.45 cm`** (`0.0445 m`) | **`25.15 µs/ep`** |
| `sample_urban_drive` (Rover Only) | **Nav Pro** (`GROUND_PPP`) | `120 / 120` | — | **`0`** | **`20.0 cm`** (`0.2000 m`) | `54.30 µs/ep` |
| `v1.4.8` 35 s Base Outage + NLOS Test | **Nav Pro** (`HYBRID` vs. Pure RTK) | — | Re-Fix `24/24` | **`0`** | **`0.145 m`** *(vs. `0.751 m` RTK)* | Bumpless Handoff |
| `JammerTest 2024 JT0_clean` | **Nav Pro** (`PPP` / `HYBRID`) | `421 / 421` | — | **`0`** | **`0.4165 m`** | `111.2–114.4 µs/ep` |
| `JammerTest 2024 JT1_jamming` | **Nav Pro** (`PPP` / `HYBRID`) | `891 / 1,061` | — | **`0`** | **`0.6546 m`** *(Clean `0.39 m`)* | `95.8–98.8 µs/ep` |

#### B. Zero-Base Precise PPP Standalone vs. RTKLIB demo5 (PPC-Dataset 6 Tracks, MGEX Final)

| Track (Zero Base, No IMU) | CoreScalar BRDC PPP | CoreScalar Precise PPP (`183.3 KB` act.) | RTKLIB demo5 Precise PPP |
| :--- | :---: | :---: | :---: |
| `nagoya/run1` | P50 `2.29 m` / RMS `10.20 m` | **P50 `0.97 m` / RMS `6.57 m`** (Avail `98.7%`) | P50 `1.14 m` / RMS `11.48 m` (Avail `76.9%`) |
| `nagoya/run2` | P50 `1.77 m` / RMS `13.95 m` | **P50 `1.07 m` / RMS `7.38 m`** (Avail `99.8%`) | P50 `1.54 m` / RMS `9.50 m` (Avail `65.0%`) |
| `nagoya/run3` | P50 `2.12 m` / RMS `11.51 m` | **P50 `1.51 m` / RMS `3.25 m`** (Avail `100.0%`) | P50 `1.84 m` / RMS `6.58 m` (Avail `66.5%`) |
| `tokyo/run1` | P50 `1.91 m` / RMS `5.77 m` | **P50 `0.59 m` / RMS `3.39 m`** (Avail `99.7%`) | P50 `1.32 m` / RMS `12.38 m` (Avail `67.0%`) |
| `tokyo/run2` | P50 `1.85 m` / RMS `3.80 m` | **P50 `0.42 m` / RMS `2.00 m`** (Avail `99.7%`) | P50 `1.53 m` / RMS `12.11 m` (Avail `86.0%`) |
| `tokyo/run3` | P50 `1.09 m` / RMS `5.82 m` | **P50 `0.40 m` / RMS `1.19 m`** (Avail `100.0%`) | P50 `1.96 m` / RMS `2.38 m` (Avail `94.8%`) |

*CSV: [`benchmarks/nav_standalone_precise_ppp_6tracks.csv`](benchmarks/nav_standalone_precise_ppp_6tracks.csv)*

---

### 3.2 CoreScalar GNSS/INS ESKF v1.1.2 — Standalone Anti-Jamming & Anti-Spoofing

Matrix-free 100–400 Hz strapdown mechanization + dual-profile Bierman $UDU^T$ / Joseph scalar ESKF (`32.41 KB` Lite 17D / `100.91 KB` Full 49D) + 4-layer integrity guards (receiver `±1 ms` clock-reset absorption, LCDD stealth ramp detector, time-scaled CUSUM, atomic rollback) + **v1.1.2 5-layer kinematic WLS re-acquisition FSM** + 4 platform presets (`LAND`, `UAV_MULTI`, `UAV_FIXED`, `UAV_MINIMAL`).

![Standalone ESKF v1.1.2 JammerTest 2024 & PPC Recovery](docs/charts/fig3_eskf_v112_jammertest_and_ppc.png)

#### A. Norway JammerTest 2024 Electronic Warfare Suite (`24/24` `final_mode = 3` Recovery, `0 B` Heap)

| Scenario | Unprotected `2E_IO_ESKF` *(Attack-Window Peak / End)* | Protected `UAV_MINIMAL` Peak 2D | Standalone `core_bierman` *(Clean / End 2D)* | Kinematic Re-Anchor (`core_bierman`) | `max \|\|Bierman - Joseph\|\|` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `JT0_clean` | `—` | `—` | **`0.84 m` / `0.77 m`** | `0` | `2.11e-09 m` |
| `JT1_direct` (Jamming 0.2 µW -> 50 W) | `5,107.8 m` | **`41.2 m`** *(**124×** vs. `5,107.8 m` 2E; **142×** vs. `5,852.9 m` unprot. standalone; Rec `1.47 m`)* | **`0.85 m` / `1.61 m`** | `0` | `7.70e-07 m` |
| `JT1_tgd1` (Jamming + TGD1) | `—` | `—` | **`1.83 m` / `2.06 m`** | `1 (@ 783.00 s)` | `1.10e-07 m` |
| `JT2_spoof_jump` (`-43 ms` jump) | `101,004.6 m` *(Post-attack End `193,673 m`)* | **`64.8 m`** *(End `3.94 m`)* | **`5.13 m` / `3.93 m`** | `1 (@ 1196.84 s)` | `3.76e-07 m` |
| `JT3_spoof_route` (Coherent route) | `1,256,922.8 m` | **`135.4 m`** *(UAV_MINIMAL)* | **`3.05 m` / `264.38 m`** *(unaided INS)* | **`0` (Blocked)** | `7.50e-09 m` |
| `JT4_meaconing` (1 W replay) | `3,436.8 m` | **`469.8 m`** | **`0.56 m` / `466.73 m`** *(unaided INS)* | **`0` (Blocked)** | `5.10e-07 m` |

*\*Note: `UAV_MINIMAL` column reports protected peak 2D error under the drone preset; `Standalone core_bierman` reports clean-segment and end-of-run 2D error under unaided pure-inertial coasting (where `JT3`/`JT4` remain actively blocked without re-anchoring).*

#### B. PPC-Dataset 6-Track Scenario C Regression (`v1.1.1 -> v1.1.2`)

- **Attack Detection Rate:** C1 (Step) `6/6`, C2 (Stealth Ramp) `6/6`, C3 (Jamming) `6/6` (**100%**).
- **False Re-Anchors During Active Spoofing:** **`0` across all 6 tracks**.
- **Tokyo Urban Canyon Recovery Improvement:** `tokyo/run1` **`-37.5%`** (`508.4 -> 317.5 m`), `tokyo/run2` **`-94.5%`** (`19,280.9 -> 1,052.6 m`), `tokyo/run3` **`-94.4%`** (`27,880.4 -> 1,553.8 m`).
- *CSVs: [`benchmarks/eskf_v112_jammertest_2024_summary.csv`](benchmarks/eskf_v112_jammertest_2024_summary.csv), [`benchmarks/eskf_v112_ppc_6track_regression.csv`](benchmarks/eskf_v112_ppc_6track_regression.csv)*

---

### 3.3 CoreScalar GNSS I/O Add-On v1.0.0 — Standalone Front-End & Dual-Antenna Anti-Spoofing

All-in-one `73.69 KB` (`75,456 B`) pure C99 multi-protocol stream framer (`UBX`, `SBF`, `RTCM 10403.3`, `NMEA $xxHDT`), 5-constellation broadcast ephemeris engine (141 Keplerian + 28 GLONASS RK4), **3-to-2 anti-jam band failover**, half-cycle/LLI carrier masking, and **dual-antenna baseline anti-spoofing controller**.

![Standalone Add-On v1.0.0 Raw .ubx & Unified SRAM Footprint](docs/charts/fig4_addon_v100_raw_ubx_and_footprint.png)

#### A. Real u-blox ZED-F9P Raw `.ubx` Direct Byte-Stream Ingestion (`84.55 MB`, `0 B` Heap, `0` NaNs)

| Raw `.ubx` Log (Zenodo JammerTest) | Size (MB) | UBX Frames | `RXM-RAWX` Epochs | Live `SFRBX` Ephem. | `MON-RF` Alerts | Anti-Jam Band Failovers | Half-Cycle Masks | Avg Speed |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `1.6.4` Jamming | `19.13` | `23,294` | `6,627` | `37` | `1` | **`4,638`** | **`779`** | **`9.55 µs/ep`** |
| `2.1.3 / 2.1.2` Spoof Jump | `42.96` | `60,023` | `18,355` | `45` | `214` | **`28,406`** | **`481`** | **`6.08 µs/ep`** |
| `3.1.1 / 3.1.2` Meaconing | `22.46` | `28,179` | `8,165` | `55` | `17` | **`6,700`** | **`2,145`** | **`10.28 µs/ep`** |
| **Total** | **`84.55`** | **`111,496`** | **`33,147`** | **`137`** | **`232`** | **`39,744`** | **`3,405`** | **`6.08–10.28 µs/ep`** |

#### B. Dual-Antenna Anti-Spoofing Baseline Integrity Gate (`1.00 m ± 0.15 m`)

- **Nominal Baseline `1.00 m` (`90.00 deg`):** `CS_IO_OK (0)` -> emits true-North heading `90.00 deg`.
- **Single-Transmitter Spoofing Collapse (`0.30 m`) / Stretch (`2.40 m`):** Immediately returns **`CS_IO_ERR_REJECTED (-8)`** and invalidates the heading slot (`valid = 0`, strict Fail-Safe — never reuses stale heading).
- **Recovery (`1.02 m`, `0.00 deg`):** Immediate `CS_IO_OK (0)` lock with `heap_calls = 0`.
- *CSV: [`benchmarks/addon_v100_raw_ubx_84mb_summary.csv`](benchmarks/addon_v100_raw_ubx_84mb_summary.csv)*

---

### 3.4 Multi-Engine 4-Combo Integration Summary (`0 B` Core Edits, `0 B` Heap)

*Baseline note: Table below reflects the broadcast/RTK (`BRDC + base`) multi-engine integration regression suite (distinct from the Section 1 zero-base SSR-PPP benchmark).*

| Benchmark Suite (Broadcast / RTK Integration Baseline) | `2E_IO_ESKF` (Add-On + ESKF) | `2E_IO_NAV` (Add-On + Nav) | `2E_ESKF_NAV` (ESKF + Nav) | `3E_SUITE` (Full 3-Engine) |
| :--- | :---: | :---: | :---: | :---: |
| **JammerTest 2024 Latency** | `19.9–29.6 µs/ep` | `69.7–111.2 µs/ep` | `73.3–118.9 µs/ep` | `80.1–132.5 µs/ep` |
| **PPC Tokyo 3-Track Clean 2D RMS** *(BRDC/RTK)* | `2.85–6.32 m` | `3.58–27.61 m` *(run2–run1)* | `2.83–6.29 m` | **`2.82–6.30 m`** |
| **PPC 6-Track Large False-Fix (`>50 cm`)** | — | `0` | `0` | **`0`** |
| **PPC Attack C `C3` RTK/PPP Suppression** | — | — | `0/10` *(no RF bridge)* | **`60/60` (`10/10` on all 6 tracks)** |

---

## 4. Repository Structure

- [`README.md`](README.md) / [`README_KR.md`](README_KR.md) — Unified English & Korean overview (Zero-Subscription lead + Animal-Tag use case + Standalone engine benchmarks)
- [`use-cases/animal-tag/`](use-cases/animal-tag/README.md) — Ultra-low-power animal-tag & livestock virtual-fence benchmark (`Nav v1.4.8 L1-Lite`, `50.6 KB` SRAM), JSON logs, and 300 DPI charts (`fig1`–`fig4`)
- [`include/cs_nav.h`](include/cs_nav.h) — Frozen public C99 ABI header for CoreScalar Nav v1.4.8 *(ESKF, I/O Add-On, and zero-copy bridge headers are provided in the encrypted Evaluation SDK)*
- [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md) / [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md) — Next-gen E6/L6 hardware BOM, 8-region free augmentation guide, existing fleet migration, and 0–5 min convergence behavior
- [`docs/STANDALONE_ENGINES.md`](docs/STANDALONE_ENGINES.md) — Detailed technical specifications & ABI overview for Nav v1.4.8, ESKF v1.1.2, and Add-On v1.0.0
- [`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md) — Encrypted evaluation binary SDK request procedure
- [`docs/charts/`](docs/charts/) — 300 DPI verification charts (`fig1`–`fig4`)
- [`benchmarks/`](benchmarks/) — Verified real-world CSV datasets & detailed Zero-Base benchmark report
- [`examples/zero_sub_suite_quickstart.c`](examples/zero_sub_suite_quickstart.c) — Zero-heap C99 integration skeleton
- [`LICENSE`](LICENSE) & [`SHA256SUMS.txt`](SHA256SUMS.txt) — Proprietary evaluation license and file integrity manifest

---

## 5. Contact, Commercial Licensing & Legal Notice

- **Company:** CoreScalar Inc. *(NVIDIA Inception Program Member)*, Sejong-si, Republic of Korea
- **Technical Evaluation & Licensing Contact:** **`k.jung@corescalar.com`**
- **Website:** [https://corescalar.com](https://corescalar.com)
- **All Rights Reserved / Proprietary Notice:** All documentation, benchmark reports, charts, and public interface headers in this repository are provided strictly for technical evaluation and integration reference only. Commercial use, redistribution, modification, and creation of derivative works are strictly prohibited without prior written authorization from CoreScalar Inc. No open-source license (MIT, Apache-2.0, BSD, GPL, etc.) is granted.
- **Binary-Only & No Reverse Engineering:** Core engine source code is not disclosed. Software engines are provided solely as target-specific binaries under a separate written agreement. Reverse engineering, decompilation, disassembly, and algorithm extraction are strictly prohibited.
- **Patent Pending:** Technologies and architectures described in this repository are the subject of pending patent applications in the Republic of Korea (Patent Pending).

**Copyright © 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.**
