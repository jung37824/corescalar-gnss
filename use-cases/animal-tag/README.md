# CoreScalar Nav v1.4.8 L1-Lite — Wildlife Animal Tag & Livestock Virtual Fence OEM Benchmark

**[English](README.md) | [한국어 (Korean)](README_KR.md)** | [← Back to Suite Overview](../../README.md)

**Ultra-Low-Power, Zero-Heap (`50.62 KB` Static SRAM), Single-Frequency L1 On-Device Positioning for Intermittent-Burst Wildlife Collars & Livestock Virtual-Fence Tags**

Developed by **CoreScalar Inc.** *(NVIDIA Inception Program Member)* | Patent Pending

> **Transparency Notice:**
> RF On-Time and accuracy are based on real RINEX (`PPC-Dataset` urban-to-canopy proxy) and synthetic canopy / virtual-fence stress tests; battery life is a datasheet-current-coupled SIL model (Hardware-Modeled Energy). **Warm/Hot Start assumption:** cached/predicted ephemeris is assumed available on-device (a true Cold Start requires ~30 s physical broadcast ephemeris acquisition). **Li-SOCl₂ practical shelf-life cap: 10 yr.**

---

## Executive Highlights

- **Early RF Cutoff on Real RINEX (`392` bursts):** `CS Burst-PPP` achieves **`1.26 s`** mean solve RF on-time (`0.5%` retry), **`1.67 m`** P50 at 5 s, **`91.3%`** `<10 m` hit rate, and cuts `>20 m` cutoff spikes from `15.1%` (RTKLIB L1 Single) down to **`4.3%`**.
- **Zero False Shocks in Virtual-Fence Stress (`1,800 s`):** `CS Burst-PPP` maintains **`0.00%` false shock rate** (`>5 m` boundary breach, `Max 3.33 m`, `P95 2.12 m`) even under periodic `10 s` `+25 m` NLOS multipath injection.
- **3.2–8.1× Modeled Battery Extension:** Combining `3.77 s` effective Hot-Start RF on-time with onboard 10-fix batching (**`-90.0%` uplink TX energy** vs. raw cloud snapshot) extends modeled battery life up to the **10-year Li-SOCl₂ shelf-life cap** on 1C/1D wildlife collars and **4.5–8.1×** on high-rate livestock virtual-fence tags (`288 fixes/day`).
- **Embedded MCU Ready (`50.62 KB` SRAM, `0 B` Heap):** Pure ISO C99 (`ABI 0x010402`, 7 exported symbols, zero `libstdc++`), with **RF:CPU energy ratio `681:1`** (Cortex-M4F compute overhead **`0.15%`** of 3.77 s RF energy).

---

## 1. T1 — Real RINEX Intermittent Burst Early RF Cutoff (`PPC-Dataset`, 6 Tracks, 392 Bursts)

![T1 Real RINEX Intermittent Burst Early RF Cutoff](charts/fig1_t1_burst_cutoff.png)

| Solver | P50 @ 5s (m) | P95 @ 5s (m) | `<10 m` @ 5s | Mean RF On-Time (s) | Retry Rate | `>20 m` Spike at Cutoff |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| **CS Burst-PPP** | **1.67** | **17.34** | **91.3%** | **1.26** | **0.5%** | **4.3%** |
| **CS WLS (Full)** | **1.65** | **15.09** | **92.7%** | **1.36** | **0.8%** | **4.3%** |
| CS WLS no-IGG3 | 1.83 | 21.77 | 84.8% | 5.76 | 16.6% | 6.2% |
| RTKLIB L1 Single | 4.56 | 43.34 | 69.0% | 1.00* | 0.0% | 15.1% |

*\*RTKLIB `.xyz` output omits PDOP/RMS, so only a `sats_used >= 5` proxy is evaluated (no quality gate); this yields `1.00 s` cutoff time but suffers `15.1%` `>20 m` spikes and `45.3 m` cutoff P95 error (`43.34 m` at fixed `t = 5 s`).*

---

## 2. T2 — Forest Canopy & Livestock Virtual Fence Synthetic Stress

![T2 Forest Canopy & Virtual Fence Synthetic Stress](charts/fig2_t2_canopy_vfence.png)

### S2-A. Forest Canopy (`200 × 10 s` bursts, 6–7 sats + 2 simultaneous NLOS)

| Solver | `t=5s` P50 (m) | `t=5s` P95 (m) | `t=5s` `<10 m` | `t=5s` `>20 m` Spike |
| :--- | ---: | ---: | ---: | ---: |
| **CS Burst-PPP** | **2.53** | **8.98** | **95.5%** | **1.0%** |
| **CS WLS (Full)** | **2.40** | **8.86** | **96.0%** | **1.0%** |
| CS WLS no-IGG3 | 3.62 | 10.20 | 93.5% | 1.5% |

### S2-B. Livestock Virtual Fence (`1,800 s` grazing 3 m inside boundary + periodic `10 s` `+25 m` NLOS)

| Solver | P50 (m) | P95 (m) | Max (m) | False Shock Rate (`>5 m`) | NLOS False Shock |
| :--- | ---: | ---: | ---: | ---: | ---: |
| **CS Burst-PPP** | **1.20** | **2.12** | **3.33** | **0.00%** | **0.00%** |
| CS WLS (Full) | 1.80 | 3.77 | 6.82 | 0.78% | 1.67% |
| CS WLS no-IGG3 | 1.80 | 3.77 | 5.79 | 0.67% | 1.67% |

> **OEM Recommendation:** For livestock virtual fencing, **`CS Burst-PPP`** is recommended (`0.00%` false shock rate, `Max 3.33 m`), whereas single-epoch WLS (`0.67–0.78%`) retains transient low-C/N0 multipath spikes.

---

## 3. T3 — Hardware-Modeled Battery Life (Li-SOCl₂ 80% Usable, +2.5 s Hot-Start Lock-In, 10-yr Cap)

![T3 Hardware-Modeled Tag Battery Life](charts/fig3_t3_battery_life.png)

- **Model Inputs:** CoreScalar effective RF On-Time **`3.766 s`** (`2.5 s` Hot-Start hardware lock-in + `1.26 s` solve × `1.0051` retry = `1.2664 s`) vs. Legacy fixed `20.0 s`; Cortex-M4F `2 epochs × 6.633 ms @ 5 mA = 0.06633 mAs/fix`; Sleep `15 µA`; VHF `0.25 mA`; **10-year Li-SOCl₂ practical shelf-life cap**.

| Tag Class | Usable mAh | Fixes/day | mAh/day (CS 12 mA) | CS 12 mA Life | Legacy 20s 12 mA | Legacy 20s 22 mA | Max Fixes/day (3 yr, CS 12 mA) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ATS W500 Class (1× AA) | 2,000 | 3 | 2.3977 | **2.28 yr** | 2.14 yr | 2.01 yr | N/A (VHF cap)* |
| Lotek LiteTrack 330 (1C, 24/d) | 6,000 | 24 | 1.2947 | **>10 yr** *(calc. 12.69 yr)* | 6.34 yr | 4.19 yr | **254** |
| Lotek LiteTrack 330 (1C, 144/d) | 6,000 | 144 | 3.4683 | **4.74 yr** | 1.46 yr | 0.85 yr | **254** |
| G5M-D / VERTEX Class (1D, 72/d) | 13,600 | 72 | 2.6641 | **>10 yr** *(calc. 13.98 yr)* | 5.68 yr | 3.53 yr | **610** |
| Livestock V-Fence (1,800 mAh, 288/d) | 1,800 | 288 | 4.4566 | **1.11 yr** | 0.25 yr | 0.14 yr | **90** |

*\*Note: Battery lives above 10 years are capped at `10 yr` reflecting practical Li-SOCl₂ shelf-life limits (theoretical charge-budget values in parentheses). ATS W500 max daily fixes for a 3-year target is `N/A (VHF cap)` because VHF 8 h/d + sleep base drain alone limits max life to `2.32 yr`.*

---

## 4. T4 & T5 — Onboard Batch TX & Resource / Energy Security Audit

![T4 Onboard vs Cloud TX & T5 Resource Audit](charts/fig4_t4_t5_tx_audit.png)

### T4. Onboard Compute vs. Cloud Snapshot TX (`1C 6,000 mAh`, 24 fixes/day, 4 s RF)

| Architecture | Payload/fix | TX/day | TX mAs/day | Total mAh/day | Battery Life |
| :--- | ---: | ---: | ---: | ---: | ---: |
| Raw Cloud Snapshot | 120 B | 24.0 | 4,800.0 | 2.0129 | 8.16 yr |
| **CoreScalar Onboard 10-Fix Batch** | **10 B** | **2.4** | **480.0** | **0.8138** | **>10 yr** *(calc. 20.19 yr)* |

- **Result:** **`90.0%` TX energy reduction**, **`2.47×`** theoretical charge-budget multiplier (capped at 10-year Li-SOCl₂ shelf life).

### T5. Resource, Security & RF:CPU Energy Ratio Audit

- **ABI Version:** `0x010402`
- **Static SRAM Workspace:** **`51,840 B` (`50.62 KB`)** — fixed, zero runtime growth
- **Dynamic Heap:** **`0 B`** (`0` undefined heap imports)
- **Exported Public Symbols (`7`):** `cs_nav_default_config`, `cs_nav_get_abi_version`, `cs_nav_get_diagnostics`, `cs_nav_init`, `cs_nav_reset`, `cs_nav_step_epoch`, `cs_nav_workspace_size`
- **Shared Dependencies:** `libm.so.6`, `libc.so.6` (`libstdc++` linked: **False**)
- **RF:CPU Energy Ratio:** **`681:1`** (CPU overhead **`0.15%`** of 3.77 s RF; `0.44%` of 1.26 s solve window — **PASS `< 0.5%` gate**)

---

## 5. Verification Data & Evaluation Contact

- **Machine-Readable Benchmark JSON:** [`data/animal_tag_benchmark_v148_l1.json`](data/animal_tag_benchmark_v148_l1.json)
- **Charts (300 DPI):** `charts/fig1_t1_burst_cutoff.png`, `charts/fig2_t2_canopy_vfence.png`, `charts/fig3_t3_battery_life.png`, `charts/fig4_t4_t5_tx_audit.png`
- **PoC / Encrypted Evaluation Binary Request:** **`k.jung@corescalar.com`** — see [`../../docs/EVALUATION_REQUEST.md`](../../docs/EVALUATION_REQUEST.md)

**Copyright © 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.**
