# CoreScalar Zero-Subscription ($0) OEM Hardware & Regional Migration Guide

**Languages:** **English** | [한국어 (Korean)](ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md)

This guide helps terminal OEMs design next-generation **$0-subscription GNSS terminals** and migrate existing production fleets away from recurring paid DGNSS / commercial PPP correction fees.

## 1. Next-Generation Recommended Hardware Specification

| Component | Mandatory / Recommended Specification | Design & BOM Notes |
| :--- | :--- | :--- |
| **GNSS Module** | L1 + L2/L5 + **E6 / L6** (and B2b for China/APAC) supporting Galileo HAS E6-B, QZSS L6E/L6D, SouthPAN L5, SBAS; Raw PR/CP/Doppler/C/N0 at 1–5 Hz + RF diagnostics | Legacy L1/L2-only modules (e.g., ZED-F9P) cannot decode E6/L6 satellite SSR. Examples: **u-blox ZED-X20P**, **Septentrio mosaic-X5 / mosaic-G5 P3·P3H**, **Unicore UM980/UM982**, **Quectel LG290P**. |
| **GNSS RF Antenna** | All-band active antenna covering **L1 / L2 / L5 / E6·L6** (25–35 dB gain, axial ratio <= 3 dB); optional 0.5–2.0 m matched dual-antenna baseline | Legacy L1/L2 antennas filter out E6/L6 (1278.75 MHz) and must be upgraded for satellite SSR. |
| **6-Axis MEMS IMU** | >= 100 Hz accel + gyro via SPI, rigidly coupled to GNSS antenna (lever arm measured within 1 cm, boresight aligned) | Optional for Tier 1 telematics (`Add-On + Nav Pro`); mandatory for Tier 2 urban spike suppression & anti-jamming (`3-Engine Suite`). |
| **Host MCU / SoC** | 32/64-bit MCU (Cortex-M7/M33/R5, FP64 FPU recommended) or Linux SoC; **106–437 KB static SRAM** (**0 B heap**, max stack <= 784 B) | Pure ISO C99, zero `libstdc++`, OS-agnostic. Embeds directly on existing controller MCUs. |
| **Cellular Modem** | **Removable** for pure satellite zero-sub designs (eliminates modem BOM, SIM, and monthly data fees) | Retain only for hybrid designs tapping free public NTRIP or telematics connectivity. |

## 2. Regional & Country-by-Country Free Augmentation Landscape

| Region / Country | Free Satellite SBAS (0 Cellular) | Free Satellite SSR / PPP (0 Cellular) | Free Public / Open NTRIP (Cellular) | Recommended Strategy |
| :--- | :--- | :--- | :--- | :--- |
| **North America** *(US, CA, MX)* | **WAAS** (~1.0–1.5 m) | **Galileo HAS (E6-B)** (15–30 cm) | Fragmented by State DOT (free in NY/FL/OH/WA/MN; paid or absent elsewhere) | **Galileo HAS** for uniform coverage; **WAAS** for low-cost L1 |
| **Europe** *(EU, UK, CH, NO)* | **EGNOS** (~1.0–1.5 m) | **Galileo HAS (E6-B)** (core density, 15–30 cm) | Country-dependent (open SAPOS states, FLEPOS, Centipede-RTK; UK/AT/SE mostly paid) | **Galileo HAS** pan-European baseline + optional open NTRIP |
| **Japan** | **MSAS** | **QZSS CLAS (L6D)** (**cm-level**, 0 cellular!) + **MADOCA-PPP (L6E)** | Commercial GEONET resale; not needed thanks to free L6 | **QZSS CLAS (L6D)** or **MADOCA-PPP (L6E)** |
| **Australia & NZ** | **SouthPAN** (L1 + DFMC L5) | **SouthPAN PVS** + **MADOCA-PPP (L6E)** + **Galileo HAS** | AUSCORS / LINZ PositioNZ (wide baselines outside metro hubs) | **SouthPAN + MADOCA-PPP** seamless zero-cellular coverage |
| **South Korea** | **KASS** (~1.0–1.6 m) | **QZSS MADOCA-PPP (L6E)** + **Galileo HAS (E6-B)** | **NGII** nationwide free public NTRIP RTK/VRS | NGII NTRIP on cellular fleets; **MADOCA/HAS/KASS** for zero-cellular |
| **China & East / SE Asia** | BDSBAS (phased) | **QZSS MADOCA-PPP (L6E)** + **BeiDou PPP-B2b** | Hong Kong SatRef only; commercial/restricted elsewhere | **MADOCA-PPP (L6E)** across APAC; **PPP-B2b** for China SKUs |
| **India & South Asia** | **GAGAN** | **Galileo HAS (E6-B)** + **MADOCA-PPP (L6E)** | Commercial/licensed | **GAGAN** (L1) or **HAS / MADOCA-PPP** (E6/L6) |
| **LATAM, MENA, Africa, Maritime** | None operational | **Galileo HAS (E6-B)** across populated land masses | Brazil IBGE RBMC-IP (wide baseline); minimal/none elsewhere | **Galileo HAS**, free internet SSR (IGS-RTS/CNES), or standalone dual-freq PPP + ESKF |

## 3. Existing Production Fleet Migration Matrix

| Existing Terminal Class | Hardware Change | Immediate $0-Subscription Option | Expected Accuracy |
| :--- | :--- | :--- | :--- |
| **Type A — Low-Cost L1** | **Zero GNSS BOM change** | Free regional **SBAS** + `Add-On + ESKF Lite` (~106 KB) | **1.0–1.6 m**, urban stability & anti-jamming |
| **Type B — L1/L2 RTK + Cellular** *(e.g., ZED-F9P)* | **Zero hardware change** | 1) Standalone broadcast dual-freq `Add-On + Nav + ESKF`; or 2) Free internet SSR (`IGS-RTS/CNES`) / free local NTRIP via existing modem | 1) 0.9–2.1 m P50 open-sky; 2) **$0 correction fee immediately**, drop modem in E6/L6 revision |
| **Type C — All-Band E6/L6** | **Zero hardware addition** | Direct satellite **HAS / MADOCA / SouthPAN / PPP-B2b** + CoreScalar | **15–30 cm** open-sky, **100%** urban availability |
| **Type D — Dual-Antenna** | **Zero hardware addition** | Type B/C + `Add-On` heading arbitration & **`-8` Fail-Safe** | Zero sub + static/low-speed true-North Yaw + spoofing rejection |

## 4. Initial Convergence Behavior (0–5 Minutes, Cold Start vs. Warm Start)

> Free satellite SSR takes ~2–5 minutes to reach final 15–30 cm steady state, **not** as a positioning blackout: outputs start immediately from power-on and tighten smoothly.

| Elapsed Time (Cold Start) | Operating State | Open-Sky Accuracy | Urban (IMU Coupled) | Operational Readiness |
| :--- | :--- | :---: | :---: | :--- |
| **0 – 30 s** | Dual-freq broadcast code/Doppler (or SBAS) | **1.0 – 2.0 m** *(1.0–1.5 m SBAS)* | 2.0 – 4.5 m | Immediate continuous output |
| **30 s – 1 min** | First satellite SSR frame received; PPP Float | **0.5 – 1.2 m** | 1.0 – 2.5 m | Basic paid DGNSS class reached |
| **1 – 2 min** | Carrier-phase ambiguity stabilizing | **0.3 – 0.6 m** | 0.6 – 1.8 m | Sub-meter (<1 m) lane/sidewalk class |
| **2 – 5 min+** | Converged satellite SSR-PPP | **0.15 – 0.30 m** | 0.5 – 1.5 m *(100% avail.)* | Target decimeter accuracy; IMU coasting prevents overpass resets |

**Measured Warm-Start Curve (`tokyo/run2`, `CS_ZERO_NAV_ONLY` with HAS/MADOCA SISRE noise):** `0 -> 10 s`: `0.79 m -> 0.50 m` (vs. Paid PPP `1.73 -> 1.61 m`); `10–60 s`: `0.30–0.57 m` (first hits `0.30 m` at `56 s`); `60–108 s`: `0.18–0.45 m`. Fleets maintaining low-power Warm Start in standby depart immediately at `0.3–0.8 m`.
