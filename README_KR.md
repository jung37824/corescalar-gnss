# CoreScalar 보정료 0원(Zero-Subscription) GNSS 항법 스위트

**언어:** [English](README.md) | **한국어 (Korean)**

**매월 발생하는 GNSS 유료 보정료(0원)와 RTK용 통신 모뎀을 제거하는 순수 ISO C99 · 0-Heap 온디바이스 정밀 측위(`Nav v1.4.8`) · 초밀결합 항재밍 ESKF(`v1.1.2`) · 다중 프로토콜/이중안테나 애드온(`v1.0.0`) 통합 스위트**

개발사: **주식회사 코어스칼라 (CoreScalar Inc.)** *(NVIDIA Inception Program 회원사)* | 특허 출원 중 (Patent Pending)

[![Language](https://img.shields.io/badge/Language-ISO%20C99%20(Strict)-blue.svg)](#2-3종-엔진-통합-아키텍처-및-메모리-규격)
[![Dynamic Heap](https://img.shields.io/badge/Dynamic%20Heap-0%20Bytes%20(Audited)-brightgreen.svg)](#2-3종-엔진-통합-아키텍처-및-메모리-규격)
[![Zero-Sub Wins](https://img.shields.io/badge/보정료%200원%20vs%20유료-6트랙%20전승-brightgreen.svg)](#1-보정료-0원-vs-유료-보정-서비스--실차-도심-벤치마크)
[![Availability](https://img.shields.io/badge/도심%20가용성-100.0%25-brightgreen.svg)](#1-보정료-0원-vs-유료-보정-서비스--실차-도심-벤치마크)
[![Anti-Jamming](https://img.shields.io/badge/Attack%20C%20C3%20억제-100%25%20(60%2F60)-blue.svg)](#32-corescalar-gnssins-eskf-v112--단독-항재밍--항스푸핑-성능)

> **공개 벤치마크 · 아키텍처 · ABI 저장소 안내:**
> CoreScalar의 핵심 알고리즘과 프로토콜 파서는 특허 출원 중인 비공개 독점 자산입니다. **본 저장소에는 내부 소스코드(`src/*`) 및 컴파일된 바이너리가 포함되지 않으며**, 실물 데이터셋 검증 리포트(PPC-Dataset 도심 6트랙, 노르웨이 JammerTest 2024 전자전 실증, 실물 u-blox ZED-F9P 84.55 MB `.ubx`), 300 DPI 차트, OEM 보정료 0원 하드웨어 가이드, 공개 C99 ABI 헤더 및 연동 골격만 공개합니다. 기술 평가(PoC)용 **일련번호 추적형 AES-256 암호화 평가판 바이너리 SDK**는 **`k.jung@corescalar.com`**으로 요청하실 수 있습니다([`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md)).

---

## 왜 「보정료 0원(Zero-Subscription)」 GNSS 스위트인가?

1~5 cm급 고정밀 측량용 RTK가 필수인 특수 시장을 제외하면, 수많은 차량 관제·공유 모빌리티·자율주행 배달/순찰 로봇·상업용 드론 단말기가 일반 GPS(개활지 3~5 m / 도심 10~30 m)의 한계 때문에 매월 **기본 유료 보정료(DGNSS·글로벌 PPP/SSR)**와 **LTE 통신비**를 부담하고 있습니다.

CoreScalar는 **무료 위성 보정 신호(Galileo HAS E6-B · QZSS MADOCA-PPP L6E / CLAS L6D · SouthPAN · KASS/SBAS)**에 동결된 3종의 순수 C99 0-Heap 온디바이스 엔진을 결합해 다음 3가지를 동시에 실현합니다.

1. **보정료 0원 및 RTK용 LTE 모뎀 제거 가능:** 유료 구독료 없이 개활지 **15~30 cm급**, 도심 **서브미터~1.5 m급** 정확도를 구현합니다.
2. **도심 가용성 100% 및 고가도로 스파이크 억제:** 일본 도쿄·나고야 실차 6트랙에서 유료 기본 DGNSS·유료 Final PPP를 **6전 6승**으로 앞섰으며, 단독 수신기의 5~35% 도심 출력 단절과 40~199 m 고가도로 스파이크를 억제합니다.
3. **기존 MCU 직접 탑재 & 항재밍/항스푸핑 생존성:** 고가 AP 없이 기존 MCU에 탑재 가능한 **정적 SRAM 106~437 KB · 동적 힙 0 B · `.data/.bss` 0 B · `libstdc++` 미의존** 구조로, 전자전 재밍·스푸핑 방어와 이중 안테나 `-8` Fail-Safe를 기본 제공합니다.

---

## 1. 보정료 0원 vs. 유료 보정 서비스 — 실차 도심 벤치마크

공개 실차 도심 주행 데이터셋 **PPC-Dataset (나고야 3트랙 + 도쿄 3트랙, 1 Hz 동기화)**에서 **기준국을 사용하는 유료 보정 비교군**과 **기준국 0 · 통신비 0 CoreScalar 0원 구성**을 동일 조건으로 실측 비교했습니다.

> **보수적 공정성 원칙:** 과대평가를 막기 위해 유료 PPP 비교군(`PAID_PPP_RTKLIB`)에는 **잡음 없는 최정밀 사후 Final SP3/CLK**를 제공한 반면, CoreScalar 0원 구성(`CS_ZERO_*`)에는 실제 무료 위성 SSR(Galileo HAS / QZSS MADOCA-PPP) 수준의 **실시간 SISRE 상관 잡음**(`sigma_orb = 0.05 m`, `sigma_clk = 0.08 m`, `tau = 300 s`, 시드 `20261226`)을 일부러 추가했습니다.

![보정료 0원 vs 유료 보정 6트랙 P50 및 2D RMS 비교](docs/charts/fig1_zero_sub_vs_paid_6track_p50_rms.png)

### 1.1 6트랙 통합 실측 요약 (1 Hz Clean)

| 비교 모델 (6트랙 1 Hz Clean) | 보정료 · 통신비 | 출력 가용성 | 1 Hz P50 범위 (6트랙) | 1 Hz 2D RMS 범위 (6트랙) | 최대 스파이크 (도쿄 run1 / run2) | 핵심 결과 |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **유료 기본 DGNSS** (`RTKLIB DGNSS`, 기준국) | **유료** | `98.4–100%` | `1.42–6.23 m` | `6.86–36.88 m` | `593.6 m / 39.8 m` | 기본 유료 코드 차분 단말 |
| **유료 Final PPP** (`RTKLIB Final PPP`, 무잡음) | **유료** | `65.0–94.8%` | `1.14–1.96 m` | `2.38–12.38 m` | `152.2 m / 199.5 m` | 유료 구독형 글로벌 PPP 단독 |
| **유료 RTK 단독 참고** (`2E_IO_NAV`, 기준국) | **유료** | Fix `5.2–38.5%`* | `0.27–1.13 m` | `3.58–27.61 m` | `—` | 도심 단절 참고 *(1~5 cm 측량 제외)* |
| **CoreScalar 0원 표준형** (`Add-On + Nav Pro`, IMU 없음) | **0원** | **`100.0%`** | **`0.53–1.31 m`** *(평균 0.93 m)* | **`1.50–8.73 m`** *(평균 4.60 m)* | `160.0 m / 42.8 m` | **유료 DGNSS · 유료 PPP 대비 6전 6승** |
| **CoreScalar 0원 생존형** (`3-Engine Suite`, 6축 IMU) | **0원** | **`100.0%`** | `0.61–12.95 m` *(도쿄 0.61–1.56 m)* | 도쿄 **`1.58–5.12 m`** *(나고야 11.5–26.6 m)* | **`9.45 m / 11.87 m`** | **도쿄 스파이크 최우수 억제 · C3 재밍 10/10 (100%)** |

*\*참고: `PAID_RTK_STANDALONE_REF`의 퍼센트는 전체 출력 가용성이 아닌 `RTK-Fixed %` (`5.19–38.52%`)입니다. 49행 상세 CSV는 [`benchmarks/ppc_6track_paid_vs_zerobase_summary.csv`](benchmarks/ppc_6track_paid_vs_zerobase_summary.csv), 전문 리포트는 [`benchmarks/paid_vs_zerobase_benchmark_report.md`](benchmarks/paid_vs_zerobase_benchmark_report.md)에 수록되어 있습니다.*

![보정료 0원 도심 가용성 및 고가도로 스파이크 억제](docs/charts/fig2_zero_sub_availability_and_spikes.png)

### 1.2 2트랙 OEM 도입 구성 및 투명성 고지

- **트랙 A — 일반 관제·모빌리티 표준형 (`Add-On + Nav Pro`, 정적 SRAM 약 330 KB, IMU 미탑재):** 6트랙 전수에서 유료 DGNSS·유료 PPP를 앞섰으며 **가용성 100%**와 P50 `0.53–1.31 m`(`tokyo/run2` 개활지 `0.43–0.44 m`)를 달성했습니다.
- **트랙 B — 도심 고가도로·항재밍 생존형 (`3-Engine Full Suite`, 정적 SRAM 약 431 KB, 6축 IMU):** `tokyo/run2` 최대 스파이크를 `199.5 m`(유료 PPP) / `42.8 m`(GNSS 단독)에서 **`11.87 m`**로 억제하고(`tokyo/run1`: `593.6 m / 160.0 m -> 9.45 m`), 전 6트랙 Attack C `C3` 재밍에서 **10/10 (100%)** PPP 선제 억제를 입증했습니다.
- **이중 안테나 확장 옵션 (`CS_ZERO_2ANT`):** 절대 위치 오차 축소용이 아니라 **정지·저속 진북 방위각(Yaw) 고정 및 단일 송신기 스푸핑 `-8` 즉시 차단** 목적의 옵션입니다(`tokyo/run3` RMS `5.12 -> 4.69 m` 개선, `nagoya/run2` `26.63 -> 44.66 m` 악화; 실차 적용 시 IMU 장착각 보정 필수).
- **투명성 고지:**
  1. **대상 시장 경계:** 개활지 1~5 cm 고정밀 측량용 RTK 대체는 대상에서 제외합니다(일본 QZSS CLAS 무료 cm급 또는 무료 공공 NTRIP 가능 지역 제외).
  2. **나고야 협곡 4중 게이트 특성:** `nagoya/run1–3` 극심 도심 협곡에서는 단독 ESKF 표류 시 보수적 15 m 4중 게이트가 1 Hz PPP 채택률을 `14.54–45.82%`(도쿄 `61.03–77.50%`)로 제한해 `3-Engine` RMS가 `Add-On + Nav Pro`보다 높게 나타났습니다.
  3. **초기 수렴 구간(0~5분):** 최종 15~30 cm 안착까지 2~5분이 소요되나 **측위 공백이 아닙니다.** 전원 인가 직후 `0~30초` `1.0~2.0 m`(방송궤도력/SBAS) -> `30초~1분` `0.5~1.2 m`(유료 DGNSS 수준) -> `1~2분` `0.3~0.6 m`로 점진 수렴하며, `tokyo/run2` Warm Start 실측에서는 `10초` 만에 `0.50 m`, `56초`에 `0.30 m`에 도달했습니다.
  4. **차기 하드웨어·권역별 무료 보정 가이드:** E6/L6 전대역 모듈(`ZED-X20P`, `mosaic-X5/G5`, `UM980/UM982`, `LG290P`) 및 현행 모델별 즉시 전환안은 [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md)(글로벌 8개 권역표는 [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md))를 참고하십시오.

---

## 2. 3종 엔진 통합 아키텍처 및 메모리 규격

3종의 동결 C99 엔진은 **168 B 위성 관측치 / 48 B 에폭 바이너리 레이아웃이 100% 일치**하며, 코어 수정 0바이트 상태에서 헤더-온리 브리지로 결합됩니다. 모든 빌드는 `-std=c99 -O3 -fno-fast-math -Wall -Wextra -Werror -pedantic` 및 `--wrap=malloc/calloc/realloc/free` 힙 감사를 통과했습니다.

| 구성 요소 / 스택 | 버전 및 ABI | 정적 SRAM (0-Heap) | `.data` / `.bss` | 최대 스택 | 공개 심볼 | 평균 지연 (x86_64) |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **CoreScalar Nav** *(Pro / L1-Lite)* | `v1.4.8` (`0x010402`) | `256 KB` 권장 (`187.6 KB` 실측) / `64 KB` 권장 (`50.6 KB` 실측) | `0 B / 0 B` | 유계 | `7` | `25.2–137.0 µs/ep` |
| **CoreScalar GNSS/INS ESKF** *(Full 49D / Lite 17D)* | `v1.1.2` (`0x010100`) | `100.91 KB` / `32.41 KB` | `0 B / 0 B` | `784 B` | `13` | `15.4–21.0 µs/ep` (`IMU ~1.9 µs`) |
| **CoreScalar GNSS I/O Add-On** *(UBX/SBF/RTCM3/NMEA)* | `v1.0.0` (`0x010000`) | `73.69 KB` (`75,456 B`) | `0 B / 0 B` | `736 B` | `60` | `6.08–10.28 µs/ep` |
| **보정료 0원 표준형** (`Add-On + Nav Pro`) | 2종 (`cs_io_nav_bridge.h`) | **약 `330 KB`** | `0 B / 0 B` | `<= 736 B` | Zero-Copy | `96.0–137.0 µs/ep` |
| **보정료 0원 생존형** (`3-Engine Full Suite`) | 3종 (`cs_io_suite_bridge.h`) | **약 `431 KB`** | `0 B / 0 B` | `<= 784 B` | Zero-Copy | `110.1–208.3 µs/ep` |

---

## 3. 개별 엔진 단독 성능 및 실측 검증

각 엔진은 단독 라이브러리로 탑재하거나 필요에 따라 2종·3종 스위트로 확장할 수 있습니다.

### 3.1 CoreScalar Nav v1.4.8 — 단독 GNSS 정밀 측위 성능 (`Pro` / `L1-Lite`)

다중 위성군 RTK · PPP · WLS 및 Pro 전용 **무중단 RTK ↔ PPP 자동 전환(`CS_NAV_MODE_HYBRID`)**을 제공하며, Partial AR과 3에폭 오고정 차단 가드로 전 구간 **오고정(False-Fix) 0건**을 입증했습니다.

#### A. 도심 주행 및 전자전 단독 검증 (`heap = 0`, `NaN = 0`, `False-Fix = 0`)

| 데이터셋 / 시나리오 | 에디션 및 모드 | 유효 에폭 | RTK 고정률 | 오고정 | 2D RMS | 평균 지연 |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| `sample_urban_drive` (이동국 + 기준국) | **Nav Pro** (`GROUND_RTK` / `HYBRID`) | `120 / 120` | **`100.0%`** | **`0`** | **`2.2 mm`** (`0.0022 m`) | `61.2–62.1 µs/ep` |
| `sample_urban_drive` (이동국 + 기준국) | **Nav L1-Lite** (`GROUND_RTK`, 64 KB) | `120 / 120` | **`98.3%`** | **`0`** | **`4.45 cm`** (`0.0445 m`) | **`25.15 µs/ep`** |
| `sample_urban_drive` (단독 이동국) | **Nav Pro** (`GROUND_PPP`) | `120 / 120` | — | **`0`** | **`20.0 cm`** (`0.2000 m`) | `54.30 µs/ep` |
| `v1.4.8` 35초 기준국 단절 + NLOS 시험 | **Nav Pro** (`HYBRID` vs. 순수 RTK) | — | 재고정 `24/24` | **`0`** | **`0.145 m`** *(RTK `0.751 m`)* | 무점프 전환 |
| `JammerTest 2024 JT0_clean` | **Nav Pro** (`PPP` / `HYBRID`) | `421 / 421` | — | **`0`** | **`0.4165 m`** | `111.2–114.4 µs/ep` |
| `JammerTest 2024 JT1_jamming` | **Nav Pro** (`PPP` / `HYBRID`) | `891 / 1,061` | — | **`0`** | **`0.6546 m`** *(정상 `0.39 m`)* | `95.8–98.8 µs/ep` |

#### B. 무기준국 정밀 PPP 단독 비교 (PPC-Dataset 6트랙, MGEX Final vs. RTKLIB demo5)

| 트랙 (기준국 0, IMU 0) | CoreScalar BRDC PPP | CoreScalar Precise PPP (`183 KB`) | RTKLIB demo5 Precise PPP |
| :--- | :---: | :---: | :---: |
| `nagoya/run1` | P50 `2.29 m` / RMS `10.20 m` | **P50 `0.97 m` / RMS `6.57 m`** (가용 `98.7%`) | P50 `1.14 m` / RMS `11.48 m` (가용 `76.9%`) |
| `nagoya/run2` | P50 `1.77 m` / RMS `13.95 m` | **P50 `1.07 m` / RMS `7.38 m`** (가용 `99.8%`) | P50 `1.54 m` / RMS `9.50 m` (가용 `65.0%`) |
| `nagoya/run3` | P50 `2.12 m` / RMS `11.51 m` | **P50 `1.51 m` / RMS `3.25 m`** (가용 `100.0%`) | P50 `1.84 m` / RMS `6.58 m` (가용 `66.5%`) |
| `tokyo/run1` | P50 `1.91 m` / RMS `5.77 m` | **P50 `0.59 m` / RMS `3.39 m`** (가용 `99.7%`) | P50 `1.32 m` / RMS `12.38 m` (가용 `67.0%`) |
| `tokyo/run2` | P50 `1.85 m` / RMS `3.80 m` | **P50 `0.42 m` / RMS `2.00 m`** (가용 `99.7%`) | P50 `1.53 m` / RMS `12.11 m` (가용 `86.0%`) |
| `tokyo/run3` | P50 `1.09 m` / RMS `5.82 m` | **P50 `0.40 m` / RMS `1.19 m`** (가용 `100.0%`) | P50 `1.96 m` / RMS `2.38 m` (가용 `94.8%`) |

*CSV: [`benchmarks/nav_standalone_precise_ppp_6tracks.csv`](benchmarks/nav_standalone_precise_ppp_6tracks.csv)*

---

### 3.2 CoreScalar GNSS/INS ESKF v1.1.2 — 단독 항재밍 · 항스푸핑 성능

행렬-프리 100–400 Hz 관성항법 기계화 + Bierman $UDU^T$ / Joseph 스칼라 이중 ESKF(`32.41 KB` Lite 17D / `100.91 KB` Full 49D) + 4계층 무결성 가드(수신기 `±1 ms` 시계 리셋 무중단 흡수, LCDD 완만 램프 감지기, 시간 스케일링 CUSUM, 원자적 롤백) + **v1.1.2 5계층 키네마틱 WLS 재획득 FSM** + 4종 플랫폼 프리셋(`LAND`, `UAV_MULTI`, `UAV_FIXED`, `UAV_MINIMAL`)을 제공합니다.

![ESKF v1.1.2 JammerTest 2024 전자전 방어 및 PPC 도심 복구](docs/charts/fig3_eskf_v112_jammertest_and_ppc.png)

#### A. 노르웨이 JammerTest 2024 전자전 실증 (`24/24` 전 조합 `final_mode = 3` 복귀, `0 B` 힙)

| 시나리오 | 무방어 피크 2D (`2E_IO_ESKF`) | ESKF `UAV_MINIMAL` 피크 2D | 단독 v1.1.2 정상 / 종료 2D | 키네마틱 재앵커 | `max \|\|Bierman - Joseph\|\|` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `JT0_clean` | `—` | `—` | **`0.84 m` / `0.77 m`** | `0` | `2.11e-09 m` |
| `JT1_jamming` (0.2 µW -> 50 W) | `5,107.8 m` | **`41.2 m`** *(**142배 억제**, 복구 `1.47 m`)* | **`0.85 m` / `1.61 m`** (`tgd1`: `2.06 m`) | `1 (@ 783.00 s)` | `7.70e-07 m` |
| `JT2_spoof_jump` (`-43 ms` 점프) | `101,004.6 m` *(종료 `193,673 m`)* | **`64.8 m`** *(종료 `3.94 m`)* | **`5.13 m` / `3.93 m`** | `1 (@ 1196.84 s)` | `3.76e-07 m` |
| `JT3_spoof_route` (경로 스푸핑) | `1,256,922.8 m` | **`135.4 m`** | **`3.05 m` / `264.38 m`** | **`0` (차단)** | `7.50e-09 m` |
| `JT4_meaconing` (1 W 재송신) | `3,436.8 m` | **`469.8 m`** | **`0.56 m` / `466.73 m`** | **`0` (차단)** | `5.10e-07 m` |

#### B. PPC-Dataset 6트랙 시나리오 C 회귀 (`v1.1.1 -> v1.1.2`)

- **공격 탐지율:** C1(스텝) `6/6`, C2(완만 램프) `6/6`, C3(재밍) `6/6` (**100%**).
- **공격 구간 내 오재앵커:** **전 6트랙 `0건`**.
- **도쿄 도심 협곡 복구 개선:** `tokyo/run1` **`-37.5%`** (`508.4 -> 317.5 m`), `tokyo/run2` **`-94.5%`** (`19,280.9 -> 1,052.6 m`), `tokyo/run3` **`-94.4%`** (`27,880.4 -> 1,553.8 m`).
- *CSV: [`benchmarks/eskf_v112_jammertest_2024_summary.csv`](benchmarks/eskf_v112_jammertest_2024_summary.csv), [`benchmarks/eskf_v112_ppc_6track_regression.csv`](benchmarks/eskf_v112_ppc_6track_regression.csv)*

---

### 3.3 CoreScalar GNSS I/O Add-On v1.0.0 — 단독 프런트엔드 & 이중안테나 제어 성능

단일 정적 컨텍스트 `73.69 KB` (`75,456 B`) 내에 4종 프로토콜 자동 감지 프레이머(`UBX`, `SBF`, `RTCM 10403.3`, `NMEA $xxHDT`), 5위성군 방송궤도력(141 Keplerian + 28 GLONASS RK4), **3→2 항재밍 대역 페일오버**, 반파장/LLI 마스킹, **이중안테나 기선 안티스푸핑 제어기**를 모두 내장했습니다.

![GNSS I/O Add-On v1.0.0 실물 .ubx 처리 및 3종 엔진 정적 SRAM](docs/charts/fig4_addon_v100_raw_ubx_and_footprint.png)

#### A. 실물 u-blox ZED-F9P 원시 `.ubx` 직접 주입 (`84.55 MB`, `0 B` 힙, `NaN 0건`)

| 원시 `.ubx` 파일 (Zenodo JammerTest) | 용량 (MB) | UBX 프레임 | `RXM-RAWX` 에폭 | 실시간 `SFRBX` 궤도력 | `MON-RF` 경보 | 항재밍 대역 페일오버 | 반파장 마스킹 | 평균 속도 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `1.6.4` Jamming | `19.13` | `23,294` | `6,627` | `37` | `1` | **`4,638`** | **`779`** | **`9.55 µs/ep`** |
| `2.1.3 / 2.1.2` Spoof Jump | `42.96` | `60,023` | `18,355` | `45` | `214` | **`28,406`** | **`481`** | **`6.08 µs/ep`** |
| `3.1.1 / 3.1.2` Meaconing | `22.46` | `28,179` | `8,165` | `55` | `17` | **`6,700`** | **`2,145`** | **`10.28 µs/ep`** |
| **합계** | **`84.55`** | **`111,496`** | **`33,147`** | **`137`** | **`232`** | **`39,744`** | **`3,405`** | **`6.08–10.28 µs/ep`** |

#### B. 이중 안테나 기선 안티스푸핑 무결성 게이트 (`1.00 m ± 0.15 m`)

- **정상 기선 `1.00 m` (`90.00°`):** `CS_IO_OK (0)` -> 진북 방위각 `90.00°` 출력.
- **단일 송신기 스푸핑 붕괴 (`0.30 m`) / 신장 (`2.40 m`):** 즉시 **`CS_IO_ERR_REJECTED (-8)`** 반환 및 슬롯 무효화(`valid = 0`, 구 방위각 홀드 원천 차단).
- **정상 복귀 (`1.02 m`, `0.00°`):** 즉시 `CS_IO_OK (0)` 복구 (`heap_calls = 0`).
- *CSV: [`benchmarks/addon_v100_raw_ubx_84mb_summary.csv`](benchmarks/addon_v100_raw_ubx_84mb_summary.csv)*

---

### 3.4 멀티엔진 4조합 통합 검증 요약 (`코어 수정 0 B`, `힙 0 B`)

| 검증 항목 | `2E_IO_ESKF` (Add-On + ESKF) | `2E_IO_NAV` (Add-On + Nav) | `2E_ESKF_NAV` (ESKF + Nav) | `3E_SUITE` (3종 스위트) |
| :--- | :---: | :---: | :---: | :---: |
| **JammerTest 2024 평균 지연** | `19.9–29.6 µs/ep` | `69.7–111.2 µs/ep` | `73.3–118.9 µs/ep` | `80.1–132.5 µs/ep` |
| **PPC 도쿄 3트랙 Clean 2D RMS** | `2.85–6.32 m` | `3.58–27.61 m` | `2.83–6.29 m` | **`2.82–6.30 m`** |
| **PPC 6트랙 대형 오고정 (`>50 cm`)** | — | `0` | `0` | **`0`** |
| **PPC Attack C `C3` RTK/PPP 억제** | — | — | `0/10` *(RF 브리지 없음)* | **`10/10` (6트랙 전수 100%)** |

---

## 4. 저장소 구성

- [`README.md`](README.md) / [`README_KR.md`](README_KR.md) — 보정료 0원 핵심 제안 및 개별 엔진 단독 성능 통합 문서 (영문/국문)
- [`include/cs_nav.h`](include/cs_nav.h) — CoreScalar Nav v1.4.8 공개 C99 ABI 헤더
- [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md) / [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md) — 차기 E6/L6 단말기 권장 사양, 8개 권역별 무료 보정 인프라, 현행 모델 전환안, 0~5분 수렴 구간 안내
- [`docs/STANDALONE_ENGINES.md`](docs/STANDALONE_ENGINES.md) — Nav v1.4.8 · ESKF v1.1.2 · Add-On v1.0.0 단독 규격 및 ABI 개요
- [`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md) — AES-256 암호화 평가판 바이너리 SDK 요청 안내
- [`docs/charts/`](docs/charts/) — 300 DPI 검증 차트 4종 (`fig1`–`fig4`)
- [`benchmarks/`](benchmarks/) — 실측 검증 CSV 5종 및 무기준국 비교 리포트 전문
- [`examples/zero_sub_suite_quickstart.c`](examples/zero_sub_suite_quickstart.c) — 0-Heap C99 호스트 연동 골격
- [`LICENSE`](LICENSE) & [`SHA256SUMS.txt`](SHA256SUMS.txt) — 독점 평가 라이선스 및 파일 무결성 체크섬

---

## 5. 평가판 SDK 및 상용 라이선스 문의

- **개발사:** 주식회사 코어스칼라 (CoreScalar Inc., 대표이사 정기만) — *NVIDIA Inception Program 회원사*
- **이메일:** `k.jung@corescalar.com`
- **웹사이트:** https://corescalar.com
- **ORCID:** https://orcid.org/0009-0007-7283-2083
- **권리 고지:** Copyright © 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.
