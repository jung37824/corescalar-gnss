# Paid Corrections vs. CoreScalar Zero-Base SSR-PPP: 6-Track Benchmark Report

**Date:** 2026-12-26 | **Dataset:** PPC-Dataset (Nagoya & Tokyo, 6 urban-to-open-sky driving tracks) | **Core Engine Edits:** 0 bytes (`gnss_io_addon v1.0.0`, `cs_ins_eskf v1.1.2`, `corescalar_nav v1.4.8 Pro` frozen)

## 1. Positioning & Scope

This benchmark evaluates replacing **basic paid correction subscriptions** (sub-meter code-differential DGNSS and commercial decimeter-class global PPP) on tracking, fleet, and mobility terminals with free satellite SSR-equivalent positioning using CoreScalar engines.

- **Target Market:** Vehicle tracking, telematics, logistics, robotics, UAV, and urban mobility terminals seeking zero recurring correction-service fees and no mandatory cellular correction modem.
- **Explicit Exclusion:** This benchmark does **not** target replacing 1–5 cm open-sky survey/geodetic RTK subscriptions.

## 2. Two-Track Product Recommendation

- **Track A — General Tracking & Mobility (IMU-less, minimal BOM change): `Add-On + Nav Pro` (`CS_ZERO_NAV_ONLY`)**
  - Wins **6/6 tracks** on both P50 and 2D RMS against `PAID_DGNSS_RTKLIB` and `PAID_PPP_RTKLIB`.
  - Output availability: **100.00%** across all 6 tracks (vs. `PAID_PPP_RTKLIB` 65.04–94.81%).
  - 1 Hz P50: **0.5258–1.3143 m** (6-track mean **0.9327 m**) vs. `PAID_DGNSS` 1.4200–6.2283 m and `PAID_PPP` 1.1395–1.9616 m.
  - 1 Hz 2D RMS: **1.5040–8.7287 m** (6-track mean **4.6016 m**) vs. `PAID_DGNSS` 6.8558–36.8830 m and `PAID_PPP` 2.3782–12.3752 m.
- **Track B — Urban Overpass & Anti-Jamming Resilience (with 6-axis IMU): `3-Engine Suite` (`CS_ZERO_1ANT`)**
  - Best outlier suppression on Tokyo tracks: `tokyo/run1` RMS **2.4098 m** (Max **9.4482 m**, vs. GNSS-only Max 160.03 m) and `tokyo/run2` RMS **1.5846 m** (Max **11.8682 m**, vs. `PAID_PPP` Max 199.49 m and GNSS-only Max 42.78 m).
  - Attack C `C3` spoofing + jamming PPP suppression: **10/10 (100%)** on every track (60/60 for `1ANT`, 60/60 for `2ANT`).
  - Runtime safety: `heap_calls = 0`, `heap_bytes = 0`, `nan_inf = 0` across all 6 tracks.
- **Dual-Antenna Option (`CS_ZERO_2ANT`) Positioning**
  - Positioned for **static/low-speed true-North heading lock and instant spoofing `-8` fail-safe**, **not** for universal absolute position error reduction.
  - On `tokyo/run3`, 1 Hz RMS improved from **5.1206 m (`1ANT`) -> 4.6917 m (`2ANT`)** (Max `19.8593 -> 18.4271 m`). On `nagoya/run2` (severe urban canyon drift), RMS regressed from **26.6284 m -> 44.6632 m** (Max `140.2174 -> 287.9390 m`). Production deployments require calibrated IMU boresight alignment.

## 3. Full 6-Track Clean Comparison (Paid 3 vs. CoreScalar Zero-Base 3)

> **Metric labeling note:** For `PAID_RTK_STANDALONE_REF` (`2E_IO_NAV`, `hybrid_ws187648`), the percentage column strictly reports **`RTK-Fixed %`**, **not** total output availability. All other rows report 1 Hz output availability (%). Open-sky strict subset uses `t >= 300 s` and `sats_in >= 26`.

| Track | Mode | Avail. / RTK-Fixed (%) | 1 Hz P50 (m) | 1 Hz P95 (m) | 1 Hz RMS (m) | 1 Hz Max (m) | Open-sky P50 (m) | Open-sky <30cm (%) | 5 Hz RMS (m) |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `nagoya/run1` | `PAID_DGNSS_RTKLIB` | 98.42% avail | 1.4200 | 20.6993 | 9.9249 | 56.1746 | — | — | — |
| `nagoya/run1` | `PAID_PPP_RTKLIB` | 76.88% avail | 1.1395 | 4.5627 | 11.4753 | 205.9450 | — | — | — |
| `nagoya/run1` | `PAID_RTK_STANDALONE_REF` | 32.67% RTK-Fixed | 0.3435 | 20.9314 | 14.5532 | — | — | — | — |
| `nagoya/run1` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 0.8010 | 7.2283 | 8.2615 | 152.9473 | 0.5544 | 0.00% | — |
| `nagoya/run1` | `CS_ZERO_1ANT` | 100.00% avail | 3.8082 | 39.5914 | 17.7453 | 82.4052 | 20.0498 | 0.00% | 17.9246 |
| `nagoya/run1` | `CS_ZERO_2ANT` | 100.00% avail | 4.2289 | 42.7251 | 18.9814 | 82.8304 | 20.0430 | 0.00% | 19.1176 |
| `nagoya/run2` | `PAID_DGNSS_RTKLIB` | 99.74% avail | 3.4256 | 25.0514 | 10.8090 | 53.1226 | — | — | — |
| `nagoya/run2` | `PAID_PPP_RTKLIB` | 65.04% avail | 1.5369 | 11.1483 | 9.5034 | 148.6131 | — | — | — |
| `nagoya/run2` | `PAID_RTK_STANDALONE_REF` | 8.83% RTK-Fixed | 0.7671 | 21.9348 | 11.6075 | — | — | — | — |
| `nagoya/run2` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 1.1080 | 8.7208 | 4.1034 | 34.1267 | 0.5253 | 5.06% | — |
| `nagoya/run2` | `CS_ZERO_1ANT` | 100.00% avail | 12.9524 | 56.1304 | 26.6284 | 140.2174 | 7.9761 | 0.00% | 26.6402 |
| `nagoya/run2` | `CS_ZERO_2ANT` | 100.00% avail | 15.4464 | 89.5498 | 44.6632 | 287.9390 | 11.5230 | 0.00% | 44.7017 |
| `nagoya/run3` | `PAID_DGNSS_RTKLIB` | 100.00% avail | 6.2283 | 17.1863 | 9.0932 | 21.9180 | — | — | — |
| `nagoya/run3` | `PAID_PPP_RTKLIB` | 66.47% avail | 1.8428 | 19.1871 | 6.5812 | 41.1160 | — | — | — |
| `nagoya/run3` | `PAID_RTK_STANDALONE_REF` | 5.19% RTK-Fixed | 1.1305 | 16.6524 | 5.6373 | — | — | — | — |
| `nagoya/run3` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 1.3143 | 6.1872 | 2.2866 | 8.4417 | 0.8925 | 0.00% | — |
| `nagoya/run3` | `CS_ZERO_1ANT` | 100.00% avail | 2.1730 | 24.8700 | 11.5192 | 41.7085 | 0.9724 | 0.00% | 12.0252 |
| `nagoya/run3` | `CS_ZERO_2ANT` | 100.00% avail | 2.1194 | 24.0291 | 11.4201 | 44.3315 | 0.9724 | 0.00% | 11.9119 |
| `tokyo/run1` | `PAID_DGNSS_RTKLIB` | 99.58% avail | 4.3114 | 32.2165 | 36.8830 | 593.5637 | — | — | — |
| `tokyo/run1` | `PAID_PPP_RTKLIB` | 67.04% avail | 1.3221 | 19.7933 | 12.3752 | 152.1570 | — | — | — |
| `tokyo/run1` | `PAID_RTK_STANDALONE_REF` | 15.12% RTK-Fixed | 1.0124 | 28.3046 | 27.6148 | — | — | — | — |
| `tokyo/run1` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 1.2605 | 8.5605 | 8.7287 | 160.0260 | 0.8410 | 12.37% | — |
| `tokyo/run1` | `CS_ZERO_1ANT` | 100.00% avail | 1.5638 | 4.7380 | 2.4098 | 9.4482 | 0.8639 | 11.30% | 2.8803 |
| `tokyo/run1` | `CS_ZERO_2ANT` | 100.00% avail | 1.5628 | 4.9373 | 2.4589 | 9.6787 | 0.8639 | 11.30% | 2.9326 |
| `tokyo/run2` | `PAID_DGNSS_RTKLIB` | 99.89% avail | 2.4316 | 14.3198 | 6.8558 | 39.7870 | — | — | — |
| `tokyo/run2` | `PAID_PPP_RTKLIB` | 86.02% avail | 1.5272 | 3.3900 | 12.1071 | 199.4894 | — | — | — |
| `tokyo/run2` | `PAID_RTK_STANDALONE_REF` | 32.50% RTK-Fixed | 0.3219 | 5.2868 | 3.5817 | — | — | — | — |
| `tokyo/run2` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 0.5258 | 2.5086 | 2.7251 | 42.7806 | 0.4374 | 25.34% | — |
| `tokyo/run2` | `CS_ZERO_1ANT` | 100.00% avail | 0.6116 | 3.2477 | 1.5846 | 11.8682 | 0.4323 | 25.55% | 2.0172 |
| `tokyo/run2` | `CS_ZERO_2ANT` | 100.00% avail | 0.6038 | 3.2749 | 1.5873 | 12.0481 | 0.4312 | 25.86% | 2.0170 |
| `tokyo/run3` | `PAID_DGNSS_RTKLIB` | 99.90% avail | 1.4894 | 19.0691 | 8.2682 | 45.0953 | — | — | — |
| `tokyo/run3` | `PAID_PPP_RTKLIB` | 94.81% avail | 1.9616 | 3.3990 | 2.3782 | 26.2544 | — | — | — |
| `tokyo/run3` | `PAID_RTK_STANDALONE_REF` | 38.52% RTK-Fixed | 0.2712 | 5.9759 | 10.0894 | — | — | — | — |
| `tokyo/run3` | `CS_ZERO_NAV_ONLY` | 100.00% avail | 0.5863 | 2.1095 | 1.5040 | 18.5488 | 0.5944 | 23.95% | — |
| `tokyo/run3` | `CS_ZERO_1ANT` | 100.00% avail | 0.8613 | 12.3649 | 5.1206 | 19.8593 | 0.9449 | 17.14% | 5.4470 |
| `tokyo/run3` | `CS_ZERO_2ANT` | 100.00% avail | 0.8535 | 11.6918 | 4.6917 | 18.4271 | 0.9239 | 17.68% | 5.0333 |

## 4. Attack C Defense, Runtime Safety, Latency & 1 Hz PPP Adoption

| Track | Variant | 1 Hz PPP Adoption (`src=4`) | Attack C `C3` Suppressed | `heap_calls` | `nan_inf` | Mean `eskf_us` | Mean `nav_us` |
| :--- | :--- | :--- | :--- | ---: | ---: | ---: | ---: |
| `nagoya/run1` | `CS_ZERO_1ANT` | 523 / 1521 (34.39%) | 10 / 10 | 0 | 0 | 15.42 | 101.10 |
| `nagoya/run1` | `CS_ZERO_2ANT` | 523 / 1521 (34.39%) | 10 / 10 | 0 | 0 | 15.74 | 104.67 |
| `nagoya/run2` | `CS_ZERO_1ANT` | 275 / 1891 (14.54%) | 10 / 10 | 0 | 0 | 15.89 | 104.50 |
| `nagoya/run2` | `CS_ZERO_2ANT` | 274 / 1891 (14.49%) | 10 / 10 | 0 | 0 | 15.59 | 103.82 |
| `nagoya/run3` | `CS_ZERO_1ANT` | 477 / 1041 (45.82%) | 10 / 10 | 0 | 0 | 15.60 | 96.03 |
| `nagoya/run3` | `CS_ZERO_2ANT` | 482 / 1041 (46.30%) | 10 / 10 | 0 | 0 | 15.94 | 98.75 |
| `tokyo/run1` | `CS_ZERO_1ANT` | 1546 / 2388 (64.74%) | 10 / 10 | 0 | 0 | 17.29 | 98.55 |
| `tokyo/run1` | `CS_ZERO_2ANT` | 1545 / 2388 (64.70%) | 10 / 10 | 0 | 0 | 16.82 | 96.39 |
| `tokyo/run2` | `CS_ZERO_1ANT` | 1419 / 1831 (77.50%) | 10 / 10 | 0 | 0 | 18.77 | 124.37 |
| `tokyo/run2` | `CS_ZERO_2ANT` | 1418 / 1831 (77.44%) | 10 / 10 | 0 | 0 | 19.32 | 127.05 |
| `tokyo/run3` | `CS_ZERO_1ANT` | 1868 / 3061 (61.03%) | 10 / 10 | 0 | 0 | 21.00 | 136.95 |
| `tokyo/run3` | `CS_ZERO_2ANT` | 1871 / 3061 (61.12%) | 10 / 10 | 0 | 0 | 20.64 | 137.67 |

## 5. Mandatory Fairness & Transparency Disclosures

1. **Conservative Noise Bias Favoring `PAID_PPP_RTKLIB`:** `PAID_PPP_RTKLIB` uses **noiseless** Final SP3/CLK products, whereas CoreScalar zero-base (`CS_ZERO_*`) injects HAS/MADOCA-equivalent correlated Gauss-Markov SISRE noise (`sigma_orb = 0.05 m`, `sigma_clk = 0.08 m`, `tau = 300 s`, seed `20261226`).
2. **Archive Replay, Pre-EVK Baseline:** Results are computed from CODE MGEX archive SP3/CLK/OSB (`.BIA`) replay plus `igs20.atx` satellite PCO and phase wind-up — not live Galileo HAS or QZSS MADOCA-PPP RF broadcasts.
3. **Nagoya Urban Canyon `1ANT`/`2ANT` Regression:** On `nagoya/run1–3`, severe urban canyon multipath induced standalone ESKF drift, triggering the 4-gate 15 m 3D disagreement check and limiting Clean 1 Hz PPP adoption to 34.39% (`run1`), 14.54% (`run2`), and 45.82% (`run3`) vs. 61.03–77.50% on Tokyo tracks.
4. **Quasi-Real Dual-Antenna Injection (`CS_ZERO_2ANT`):** Because PPC-Dataset provides single-antenna GNSS only, `CS_ZERO_2ANT` injects `reference.csv` true-North heading plus `sigma = 0.25 deg` Gaussian noise at 1 Hz.
5. **Market Boundary:** Explicitly excludes replacing 1–5 cm open-sky survey/geodetic RTK subscriptions.
