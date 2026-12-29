# CoreScalar 보정료 0원(Zero-Subscription) GNSS 항법 스위트

**언어:** [English](README.md) | **한국어 (Korean)**

**매월 반복되는 유료 GNSS 보정 구독료(0원) 및 RTK용 셀룰러 모뎀 제거 — 순수 ISO C99 · 제로-힙(0-Heap) 온디바이스 측위(`Nav v1.4.8`), 밀결합 항재밍 ESKF(`v1.1.2`), 다중 프로토콜·이중안테나 애드온(`v1.0.0`)**

개발사: **주식회사 코어스칼라 (CoreScalar Inc.)** *(NVIDIA Inception 회원사)* | 특허 출원 중

[![Language](https://img.shields.io/badge/Language-ISO%20C99%20(Strict)-blue.svg)](#2-통합-3엔진-아키텍처-및-메모리-규격)
[![Dynamic Heap](https://img.shields.io/badge/Dynamic%20Heap-0%20Bytes%20(Audited)-brightgreen.svg)](#2-통합-3엔진-아키텍처-및-메모리-규격)
[![Zero-Sub Wins](https://img.shields.io/badge/Zero--Sub%20vs%20Paid-6%2F6%20Tracks%20Won-brightgreen.svg)](#1-보정료-0원-vs-유료-보정-서비스--실도로-벤치마크)
[![Availability](https://img.shields.io/badge/Urban%20Availability-100.0%25-brightgreen.svg)](#1-보정료-0원-vs-유료-보정-서비스--실도로-벤치마크)
[![Anti-Jamming](https://img.shields.io/badge/Attack%20C%20C3%20Suppression-100%25%20(60%2F60)-blue.svg)](#32-corescalar-gnssins-eskf-v112--단독-항재밍-및-항스푸핑)
[![Animal Tag](https://img.shields.io/badge/L1--Lite%20Animal%20Tag-50.6%20KB%20%7C%200.00%25%20False%20Shock-blue.svg)](#13-초저전력-적용-사례--야생동물-태그-및-가축-가상울타리-nav-v148-l1-lite)

> **공개 벤치마크 · 아키텍처 · ABI 저장소 안내:**
> 코어스칼라의 핵심 알고리즘과 파서는 특허 출원 중인 독점 상용 OEM 소프트웨어입니다. **본 공개 저장소에는 내부 소스코드(`src/*`) 및 컴파일 바이너리를 포함하지 않습니다.** 본 저장소는 실도로·실전파 벤치마크(PPC-Dataset 도심 6트랙, 노르웨이 JammerTest 2024 전자전 스위트, 실물 u-blox ZED-F9P `.ubx` 84.55 MB 로그, 초저전력 동물 태그·가상울타리 벤치마크), 300 DPI 차트, 보정료 0원 OEM 하드웨어 가이드, 공개 C99 ABI 헤더 및 연동 골격을 제공합니다. 기업·연구기관의 기술 평가(PoC) 요청 시 **일련번호 추적형 AES-256 암호화 평가판 바이너리 SDK**를 **`k.jung@corescalar.com`**으로 개별 발급해 드립니다 — [`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md) 참조.

---

## 왜 '보정료 0원(Zero-Subscription)' GNSS 항법인가?

**1~5 cm급 특수 측량용 RTK** 분야를 제외하면, 다수의 차량 관제 단말기, 공유 모빌리티, 야생동물·가축 추적 태그, 배달·순찰 로봇, 산업용 무인기(UAV)는 일반 GPS(개활지 3~5 m / 도심 10~30 m)의 정밀도 한계 때문에 매월 **기본 유료 보정 서비스(DGNSS 또는 상용 글로벌 PPP/SSR)** 구독료와 **셀룰러 데이터 통신비**를 부담하고 있습니다.

코어스칼라는 **무료 위성 보정 신호**(**Galileo HAS E6-B**, **QZSS MADOCA-PPP L6E / CLAS L6D**, **SouthPAN**, **권역별 SBAS/KASS**)와 동결된 3종의 순수 C99 제로-힙 온디바이스 엔진을 결합했습니다.

1. **보정 구독료 0원 및 선택적 통신 모뎀 제거:** 유료 보정 구독료와 필수 RTK 통신 모뎀 없이 **개활지 15~30 cm**, **도심 서브미터~약 1.5 m** 정밀도를 확보합니다.
2. **도심 가용성 100% 및 고가도로 스파이크 억제:** **실도로 6/6 전 트랙**에서 유료 단독 DGNSS·PPP 대비 우위를 달성하며, 단독 GNSS 수신기에서 흔한 5~35% 출력 단절과 40~199 m 고가도로 스파이크를 억제합니다.
3. **결정론적 임베디드 자원 및 항재밍 안전망:** 별도 리눅스 OBC 없이 기존 제어 보드 MCU에서 직접 동작(**조합별 정적 SRAM 32.4~431 KB**: L1-Lite 단독 `50.6 KB` ~ 3-Engine 풀 스위트 `약 431 KB`, **동적 힙 0 B**, **전역 `.data/.bss` 0 B**, `libstdc++` 미의존, 함수당 최대 스택 `<= 784 B`)하며 재밍·스푸핑 방어와 이중안테나 `-8` Fail-Safe 게이트를 내장했습니다.

---

## 1. 보정료 0원 vs. 유료 보정 서비스 — 실도로 벤치마크

공개 실도로 주행 데이터셋 **PPC-Dataset**(나고야·도쿄 도심~개활지 6트랙, 1 Hz 동기화 평가)에서 코어스칼라 구성은 **기준국 없음(`base_pos_valid = 0`)** 조건으로 평가했습니다.

> **보수적 공정성 프로토콜:** 성능 과장을 방지하기 위해 유료 PPP 기준선(`PAID_PPP_RTKLIB`)에는 **무잡음(noiseless)** 사후 정밀 Final SP3/CLK 궤도를 제공한 반면, 코어스칼라 `$0` 구성에는 **Galileo HAS / QZSS MADOCA-PPP 등가 상관 SISRE 잡음**(`sigma_orb = 0.05 m`, `sigma_clk = 0.08 m`, `tau = 300 s`, seed `20261226`)을 의도적으로 주입했습니다.

![Zero-Subscription vs Paid Corrections 6-Track P50 & 2D RMS](docs/charts/fig1_zero_sub_vs_paid_6track_p50_rms.png)

### 1.1 6트랙 핵심 비교 요약 (1 Hz 정상 구간)

| 구성 (6트랙, 1 Hz 정상) | 구독료 / 통신 | 출력 가용성 | 1 Hz P50 범위 (6트랙) | 1 Hz 2D RMS 범위 (6트랙) | 도심 최대 스파이크 (도쿄 run1 / run2) | 핵심 결과 |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **유료 기본 DGNSS** (`RTKLIB DGNSS`, 기준국) | **유료** | `98.4–100%` | `1.42–6.23 m` | `6.86–36.88 m` | `593.6 m / 39.8 m` | 일반 유료 코드 차분 단말기 |
| **유료 Final PPP** (`RTKLIB Final PPP`, 무잡음) | **유료** | `65.0–94.8%` | `1.14–1.96 m` | `2.38–12.38 m` | `152.2 m / 199.5 m` | 일반 유료 글로벌 PPP/SSR 단독 |
| **유료 RTK 단독 참고** (`2E_IO_NAV`, 기준국) | **유료** | Fix `5.2–38.5%`* | `0.27–1.13 m` | `3.58–27.61 m` | `—` | 도심 고정률 참고 *(1~5 cm 측량 RTK 제외)* |
| **CoreScalar $0 표준형** (`Add-On + Nav Pro`, IMU 없음) | **0원** | **`100.0%`** | **`0.53–1.31 m`** *(평균 0.93 m)* | **`1.50–8.73 m`** *(평균 4.60 m)* | `160.0 m / 42.8 m` | **유료 DGNSS·유료 PPP 대비 6/6 전승** |
| **CoreScalar $0 생존형** (`3-Engine 스위트`, 6축 IMU) | **0원** | **`100.0%`** | `0.61–12.95 m` *(도쿄 0.61–1.56 m)* | 도쿄 **`1.58–5.12 m`** *(나고야 11.5–26.6 m)* | **`9.45 m / 11.87 m`** | **도쿄 스파이크 최소 · C3 재밍 60/60 (트랙당 10/10)** |

*\*참고: `PAID_RTK_STANDALONE_REF`는 전체 출력 가용성이 아닌 `RTK-Fixed %`(`5.19–38.52%`) 기준입니다. 전체 49행 CSV는 [`benchmarks/ppc_6track_paid_vs_zerobase_summary.csv`](benchmarks/ppc_6track_paid_vs_zerobase_summary.csv), 상세 보고서는 [`benchmarks/paid_vs_zerobase_benchmark_report.md`](benchmarks/paid_vs_zerobase_benchmark_report.md)에 수록되어 있습니다.*

![Zero-Subscription Availability & Urban Spike Suppression](docs/charts/fig2_zero_sub_availability_and_spikes.png)

### 1.2 투트랙 OEM 제품 포지셔닝 및 투명한 한계 고지

- **트랙 A — 일반 관제·모빌리티 (`Add-On + Nav Pro`, 권장 ~330 KB / 실측 ~257 KB SRAM, IMU 미탑재):** `PAID_DGNSS`와 `PAID_PPP` 대비 **6/6 전 트랙 우위**, **가용성 100%**, 6트랙 P50 `0.53–1.31 m`(무잡음 Precise PPP 기준 `tokyo/run2` 개활지 구간 `0.42–0.44 m`)를 달성합니다. IMU가 없는 관제 단말기·공유 모빌리티에 적합합니다.
- **트랙 B — 도심 고가도로·항재밍 생존형 (`3-Engine 풀 스위트`, 권장 ~431 KB / 실측 ~358 KB SRAM, 6축 IMU):** `tokyo/run2` 최악 스파이크를 `199.5 m`(유료 PPP) / `42.8 m`(GNSS 단독)에서 **`11.87 m`**로 낮추고(`tokyo/run1`: `593.6 m / 160.0 m -> 9.45 m`), 전 6트랙 Attack C `C3` 재밍을 **60/60(트랙당 10/10, 100%)** 차단합니다.
- **이중안테나 옵션 (`CS_ZERO_2ANT`):** 개활지 절대 위치 오차 축소용이 아니라 **정지·저속 진북 방위각(Yaw) 고정**과 **단일 송신기 스푸핑 즉시 `-8` Fail-Safe 차단** 용도로 설계되었습니다(`tokyo/run3` `5.12 -> 4.69 m` 개선, `nagoya/run2` `26.63 -> 44.66 m` 열화; IMU 보어사이트 보정 필수).
- **투명한 공학적 한계 고지:**
  1. **시장 경계:** 1~5 cm급 개활지 측량·지적용 RTK 구독 대체는 명시적으로 제외합니다(일본 무료 QZSS CLAS 및 검증된 무료 공공 NTRIP 권역 제외).
  2. **나고야 도심 협곡 4-Gate 거동:** `nagoya/run1–3`의 극심한 도심 다중경로로 단독 ESKF 표류가 커져 보수적 15 m 4-Gate 중재기가 1 Hz PPP 채택률을 `14.54–45.82%`(도쿄 `61.03–77.50%`)로 제한함에 따라 `3-Engine`의 RMS가 `Add-On + Nav Pro`보다 높게 나타났습니다.
  3. **초기 수렴 구간(0~5분):** 무료 위성 SSR은 15~30 cm 정상 상태 도달에 약 2~5분이 필요하나 **t = 0초부터 연속 출력**됩니다: `0–30초`(`1.0–2.0 m` 방송/SBAS) -> `30초–1분`(`0.5–1.2 m`, 유료 DGNSS급) -> `1–2분`(`0.3–0.6 m`). `tokyo/run2` Warm Start 기준 `CS_ZERO_NAV_ONLY`는 `10초` 만에 `0.50 m`, `56초`에 `0.30 m`에 도달했습니다.
  4. **Pre-EVK 아카이브 기준선:** 본 벤치마크는 실시간 E6/L6 RF 수신이 아닌 CODE MGEX SP3/CLK/OSB + `igs20.atx` PCO + 위상 와인드업에 실시간 SISRE 잡음을 주입해 평가했습니다. 차기 E6/L6 하드웨어 BOM(`ZED-X20P`, `mosaic-X5/G5`, `UM980/UM982`, `LG290P`) 및 8대 권역 무료 보정 안내서는 [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md)를 참고하십시오.

### 1.3 초저전력 적용 사례 — 야생동물 태그 및 가축 가상울타리 (`Nav v1.4.8 L1-Lite`)

배터리 제약이 극심한 야생동물 추적 칼라, 가축 가상울타리(Virtual Fence) 태그, 간헐 버스트(Intermittent Burst) IoT 트래커용 L1 단일칩·Cortex-M4F 환경(**정적 SRAM `50.62 KB` / `51,840 B`**, **동적 힙 `0 B`**, 보정·통신 구독료 0원) 벤치마크는 전용 폴더에 정리되어 있습니다: **[`use-cases/animal-tag/README_KR.md`](use-cases/animal-tag/README_KR.md)** ([English](use-cases/animal-tag/README.md)).

| 평가 스위트 (`Nav v1.4.8 L1-Lite`, `50.62 KB` SRAM) | CoreScalar `L1-Lite` 실측 결과 | 비교 기준선 | 공학적 의의 |
| :--- | :---: | :---: | :--- |
| **T1. 실측 RINEX 간헐 버스트 조기 RF 차단** *(6트랙 392버스트)* | 5초 P50 **`1.67 m`**, `<10 m` **`91.3%`**, 평균 RF **`1.26 s`**, `>20 m` 스파이크 `4.3%` | RTKLIB L1 Single: P50 `4.56 m`, `<10 m` `69.0%`, `>20 m` 스파이크 `15.1%` | 품질 게이트 기반 조기 RF 차단으로 수신 시간 단축과 스파이크 억제 동시 달성 |
| **T2. 가축 가상울타리 + NLOS 스트레스** *(1,800초, +25 m NLOS)* | **CS Burst-PPP:** P50 **`1.20 m`**, P95 **`2.12 m`**, Max **`3.33 m`**, 오충격 **`0.00%`** | 단일에폭 WLS: 오충격 `0.67–0.78%` (NLOS 구간 `1.67%`) | 경계 3 m 내측 방목 1,800초 전 구간 오충격 0건 달성 |
| **T3. 하드웨어 전류 모델 배터리 수명** *(실효 Hot-Start RF 3.77초, 10년 상한)* | LiteTrack 330 (1C, 144/일): **`4.74년`** · V-Fence (1,800 mAh, 288/일): **`1.11년`** | 기존 20초 고정 (12 / 22 mA): `1.46 / 0.85년` · V-Fence: `0.25 / 0.14년` | **모델 수명 3.2~8.1배 연장** (Li-SOCl₂ 실용 보존수명 10년 상한 적용) |
| **T4/T5. 온보드 배치 전송 & RF:CPU 에너지 감사** | **TX 에너지 `-90.0%`** (`10 B` vs. `120 B` 클라우드 스냅샷) · **RF:CPU = `681:1`** | CPU 오버헤드 **`0.15%`** (3.77초 RF 대비, `< 0.5%` 게이트 PASS) | 원시 스냅샷 업링크 전력 제거 및 무시 가능한 수준의 MCU 연산 부담 |

*\*투명성 고지: RF On-Time과 정확도는 실제 RINEX(PPC-Dataset 도심~수관 프록시) 및 합성 스트레스 테스트 결과이며, 배터리 수명은 Warm/Hot Start(캐시·예측 궤도력 보유; 순수 Cold Start는 방송 궤도력 수신에 약 30초 소요) 및 Li-SOCl₂ 실용 보존수명 10년 상한을 반영한 데이터시트 전류 기반 SIL 모델입니다.*

---

## 2. 통합 3엔진 아키텍처 및 메모리 규격

동결된 3종 엔진은 **바이트 단위 동일 `168 B` 위성 관측 / `48 B` 에폭 구조체**와 헤더 전용 브리지(`0 B` 코어 수정)로 결합되며, `-std=c99 -O3 -fno-fast-math -Wall -Wextra -Werror -pedantic` 및 `-Wl,--wrap=malloc/calloc/realloc/free`로 전수 검증되었습니다. *(아래 KB 표기는 이진 KiB = 1,024 B 기준입니다.)*

| 구성 요소 / 스택 | 버전 및 ABI | 정적 SRAM (0-Heap, KiB) | `.data` / `.bss` | 최대 스택 | 공개 C99 심볼 | 실행 지연 (x86_64) |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **CoreScalar Nav** *(Pro / L1-Lite)* | `v1.4.8` (`0x010402`) | 권장 `256 KB` (실측 `183.3 KB` / `187,648 B`) / 권장 `64 KB` (실측 `50.6 KB` / `51,840 B`) | `0 B / 0 B` | 상한 제한 | `7` | `25.2–137.0 µs/ep` |
| **CoreScalar GNSS/INS ESKF** *(Full 49D / Lite 17D)* | `v1.1.2` (`0x010100`) | `100.91 KB` (`103,328 B`) / `32.41 KB` (`33,192 B`) | `0 B / 0 B` | `784 B` | `13` | `15.4–21.0 µs/ep` (`IMU ~1.9 µs`) |
| **CoreScalar GNSS I/O Add-On** *(UBX/SBF/RTCM3/NMEA)* | `v1.0.0` (`0x010000`) | `73.69 KB` (`75,456 B`) | `0 B / 0 B` | `736 B` | `60` | `6.08–10.28 µs/ep` |
| **보정료 0원 표준형** (`Add-On + Nav Pro`) | 2엔진 (`cs_io_nav_bridge.h`) | 권장 **~`330 KB`** *(실측 ~`257 KB`)* | `0 B / 0 B` | `<= 736 B` | Zero-Copy | `96.0–137.0 µs/ep` |
| **보정료 0원 생존형** (`3-Engine 풀 스위트`) | 3엔진 (`cs_io_suite_bridge.h`) | 권장 **~`431 KB`** *(실측 ~`358 KB`)* | `0 B / 0 B` | `<= 784 B` | Zero-Copy | `110.1–208.3 µs/ep` |

---

## 3. 개별 엔진 단독 성능 벤치마크

각 엔진은 단독 탑재하거나 제로카피 브리지 계층을 통해 2종·3종으로 결합할 수 있습니다.

### 3.1 CoreScalar Nav v1.4.8 — 단독 GNSS 측위 (`Pro` & `L1-Lite`)

다중 위성군 RTK, PPP, WLS 및 Pro 전용 **무충격 RTK <-> PPP 하이브리드 전환**(`CS_NAV_MODE_HYBRID`)과 Partial AR, 3에폭 오고정 차단 가드를 지원합니다(전 벤치마크 오고정 `0건`).

#### A. 도심 주행 및 JammerTest 단독 검증 (`heap = 0`, `NaN = 0`, `오고정 = 0`)

| 데이터셋 / 시나리오 | 에디션 및 모드 | 유효 에폭 | RTK 고정률 | 오고정 | 2D RMS | 평균 지연 |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| `sample_urban_drive` (이동국 + 기준국) | **Nav Pro** (`GROUND_RTK` / `HYBRID`) | `120 / 120` | **`100.0%`** | **`0`** | **`2.2 mm`** (`0.0022 m`) | `61.2–62.1 µs/ep` |
| `sample_urban_drive` (이동국 + 기준국) | **Nav L1-Lite** (`GROUND_RTK`, 실측 `50.6 KB`) | `120 / 120` | **`98.3%`** | **`0`** | **`4.45 cm`** (`0.0445 m`) | **`25.15 µs/ep`** |
| `sample_urban_drive` (이동국 단독) | **Nav Pro** (`GROUND_PPP`) | `120 / 120` | — | **`0`** | **`20.0 cm`** (`0.2000 m`) | `54.30 µs/ep` |
| `v1.4.8` 35초 기준국 단절 + NLOS 시험 | **Nav Pro** (`HYBRID` vs. 순수 RTK) | — | 재고정 `24/24` | **`0`** | **`0.145 m`** *(RTK `0.751 m`)* | 무충격 전환 |
| `JammerTest 2024 JT0_clean` | **Nav Pro** (`PPP` / `HYBRID`) | `421 / 421` | — | **`0`** | **`0.4165 m`** | `111.2–114.4 µs/ep` |
| `JammerTest 2024 JT1_jamming` | **Nav Pro** (`PPP` / `HYBRID`) | `891 / 1,061` | — | **`0`** | **`0.6546 m`** *(정상 `0.39 m`)* | `95.8–98.8 µs/ep` |

#### B. 무기준국 정밀 PPP 단독 vs. RTKLIB demo5 (PPC-Dataset 6트랙, MGEX Final)

| 트랙 (기준국 없음, IMU 없음) | CoreScalar BRDC PPP | CoreScalar Precise PPP (실측 `183.3 KB`) | RTKLIB demo5 Precise PPP |
| :--- | :---: | :---: | :---: |
| `nagoya/run1` | P50 `2.29 m` / RMS `10.20 m` | **P50 `0.97 m` / RMS `6.57 m`** (가용 `98.7%`) | P50 `1.14 m` / RMS `11.48 m` (가용 `76.9%`) |
| `nagoya/run2` | P50 `1.77 m` / RMS `13.95 m` | **P50 `1.07 m` / RMS `7.38 m`** (가용 `99.8%`) | P50 `1.54 m` / RMS `9.50 m` (가용 `65.0%`) |
| `nagoya/run3` | P50 `2.12 m` / RMS `11.51 m` | **P50 `1.51 m` / RMS `3.25 m`** (가용 `100.0%`) | P50 `1.84 m` / RMS `6.58 m` (가용 `66.5%`) |
| `tokyo/run1` | P50 `1.91 m` / RMS `5.77 m` | **P50 `0.59 m` / RMS `3.39 m`** (가용 `99.7%`) | P50 `1.32 m` / RMS `12.38 m` (가용 `67.0%`) |
| `tokyo/run2` | P50 `1.85 m` / RMS `3.80 m` | **P50 `0.42 m` / RMS `2.00 m`** (가용 `99.7%`) | P50 `1.53 m` / RMS `12.11 m` (가용 `86.0%`) |
| `tokyo/run3` | P50 `1.09 m` / RMS `5.82 m` | **P50 `0.40 m` / RMS `1.19 m`** (가용 `100.0%`) | P50 `1.96 m` / RMS `2.38 m` (가용 `94.8%`) |

*CSV: [`benchmarks/nav_standalone_precise_ppp_6tracks.csv`](benchmarks/nav_standalone_precise_ppp_6tracks.csv)*

---

### 3.2 CoreScalar GNSS/INS ESKF v1.1.2 — 단독 항재밍 및 항스푸핑

행렬 프리 100–400 Hz 스트랩다운 기계화 + 이중 프로파일 Bierman $UDU^T$ / Joseph 스칼라 ESKF (`32.41 KB` Lite 17D / `100.91 KB` Full 49D) + 4계층 무결성 가드(수신기 `±1 ms` 시계 리셋 흡수, LCDD 완만 램프 탐지, 시간 정규화 CUSUM, 원자적 롤백) + **v1.1.2 5계층 키네마틱 WLS 재획득 FSM** + 4종 플랫폼 프리셋(`LAND`, `UAV_MULTI`, `UAV_FIXED`, `UAV_MINIMAL`).

![Standalone ESKF v1.1.2 JammerTest 2024 & PPC Recovery](docs/charts/fig3_eskf_v112_jammertest_and_ppc.png)

#### A. 노르웨이 JammerTest 2024 전자전 실증 (`24/24` `final_mode = 3` 복귀, `0 B` 힙)

| 시나리오 | 미보호 `2E_IO_ESKF` *(공격 구간 최대 / 종료)* | 보호 `UAV_MINIMAL` 최대 2D | 단독 `core_bierman` *(정상 / 종료 2D)* | 키네마틱 재앵커 (`core_bierman`) | `max \|\|Bierman - Joseph\|\|` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `JT0_clean` | `—` | `—` | **`0.84 m` / `0.77 m`** | `0` | `2.11e-09 m` |
| `JT1_direct` (재밍 0.2 µW -> 50 W) | `5,107.8 m` | **`41.2 m`** *(2E `5,107.8 m` 대비 **124배**, 미보호 단독 `5,852.9 m` 대비 **142배**, 복구 `1.47 m`)* | **`0.85 m` / `1.61 m`** | `0` | `7.70e-07 m` |
| `JT1_tgd1` (재밍 + TGD1) | `—` | `—` | **`1.83 m` / `2.06 m`** | `1 (@ 783.00 s)` | `1.10e-07 m` |
| `JT2_spoof_jump` (`-43 ms` 점프) | `101,004.6 m` *(공격 후 종료 `193,673 m`)* | **`64.8 m`** *(종료 `3.94 m`)* | **`5.13 m` / `3.93 m`** | `1 (@ 1196.84 s)` | `3.76e-07 m` |
| `JT3_spoof_route` (일관 경로 스푸핑) | `1,256,922.8 m` | **`135.4 m`** *(UAV_MINIMAL)* | **`3.05 m` / `264.38 m`** *(무보조 INS)* | **`0` (차단)** | `7.50e-09 m` |
| `JT4_meaconing` (1 W 재송신) | `3,436.8 m` | **`469.8 m`** | **`0.56 m` / `466.73 m`** *(무보조 INS)* | **`0` (차단)** | `5.10e-07 m` |

*\*참고: `UAV_MINIMAL` 열은 드론 프리셋의 보호 최대 2D 오차이며, `단독 core_bierman` 열은 보조센서 없는 순수 관성 코스팅 기준의 정상 구간 및 종료 시점 2D 오차입니다(`JT3`/`JT4`는 오재앵커 없이 차단 유지).*

#### B. PPC-Dataset 6트랙 시나리오 C 회귀 (`v1.1.1 -> v1.1.2`)

- **공격 탐지율:** C1(스텝) `6/6`, C2(완만 램프) `6/6`, C3(재밍) `6/6` (**100%**).
- **공격 구간 내 오재앵커:** **전 6트랙 `0건`**.
- **도쿄 도심 협곡 복구 개선:** `tokyo/run1` **`-37.5%`** (`508.4 -> 317.5 m`), `tokyo/run2` **`-94.5%`** (`19,280.9 -> 1,052.6 m`), `tokyo/run3` **`-94.4%`** (`27,880.4 -> 1,553.8 m`).
- *CSV: [`benchmarks/eskf_v112_jammertest_2024_summary.csv`](benchmarks/eskf_v112_jammertest_2024_summary.csv), [`benchmarks/eskf_v112_ppc_6track_regression.csv`](benchmarks/eskf_v112_ppc_6track_regression.csv)*

---

### 3.3 CoreScalar GNSS I/O Add-On v1.0.0 — 단독 프런트엔드 및 이중안테나 항스푸핑

`73.69 KB` (`75,456 B`) 순수 C99 다중 프로토콜 스트림 프레이머(`UBX`, `SBF`, `RTCM 10403.3`, `NMEA $xxHDT`), 5대 위성군 방송궤도력 엔진(케플러 141 + GLONASS RK4 28), **3→2 항재밍 대역 페일오버**, 반파장/LLI 위상 마스킹 및 **이중안테나 기선 항스푸핑 제어기**.

![Standalone Add-On v1.0.0 Raw .ubx & Unified SRAM Footprint](docs/charts/fig4_addon_v100_raw_ubx_and_footprint.png)

#### A. 실물 u-blox ZED-F9P 원시 `.ubx` 직접 바이트 스트림 주입 (`84.55 MB`, `0 B` 힙, `0` NaN)

| 원시 `.ubx` 로그 (Zenodo JammerTest) | 크기 (MB) | UBX 프레임 | `RXM-RAWX` 에폭 | 실시간 `SFRBX` 궤도력 | `MON-RF` 경보 | 항재밍 대역 페일오버 | 반파장 마스킹 | 평균 속도 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `1.6.4` Jamming | `19.13` | `23,294` | `6,627` | `37` | `1` | **`4,638`** | **`779`** | **`9.55 µs/ep`** |
| `2.1.3 / 2.1.2` Spoof Jump | `42.96` | `60,023` | `18,355` | `45` | `214` | **`28,406`** | **`481`** | **`6.08 µs/ep`** |
| `3.1.1 / 3.1.2` Meaconing | `22.46` | `28,179` | `8,165` | `55` | `17` | **`6,700`** | **`2,145`** | **`10.28 µs/ep`** |
| **합계** | **`84.55`** | **`111,496`** | **`33,147`** | **`137`** | **`232`** | **`39,744`** | **`3,405`** | **`6.08–10.28 µs/ep`** |

#### B. 이중안테나 항스푸핑 기선 무결성 게이트 (`1.00 m ± 0.15 m`)

- **정상 기선 `1.00 m` (`90.00°`):** `CS_IO_OK (0)` -> 진북 방위각 `90.00°` 출력.
- **단일 송신기 스푸핑 붕괴 (`0.30 m`) / 신장 (`2.40 m`):** 즉시 **`CS_IO_ERR_REJECTED (-8)`** 반환 및 방위각 슬롯 무효화(`valid = 0`, 엄격한 Fail-Safe — 구값 재사용 금지).
- **정상 복귀 (`1.02 m`, `0.00°`):** `heap_calls = 0` 상태로 즉시 `CS_IO_OK (0)` 재잠금.
- *CSV: [`benchmarks/addon_v100_raw_ubx_84mb_summary.csv`](benchmarks/addon_v100_raw_ubx_84mb_summary.csv)*

---

### 3.4 다중 엔진 4종 조합 통합 요약 (`0 B` 코어 수정, `0 B` 힙)

*기준 조건 참고: 아래 표는 1절의 무기준국 SSR-PPP 벤치마크와 구분되는 방송궤도력/기준국 RTK(`BRDC + base`) 통합 회귀 검증 결과입니다.*

| 벤치마크 스위트 (방송궤도력 / RTK 통합 기준) | `2E_IO_ESKF` (Add-On + ESKF) | `2E_IO_NAV` (Add-On + Nav) | `2E_ESKF_NAV` (ESKF + Nav) | `3E_SUITE` (3종 풀 스위트) |
| :--- | :---: | :---: | :---: | :---: |
| **JammerTest 2024 연산 지연** | `19.9–29.6 µs/ep` | `69.7–111.2 µs/ep` | `73.3–118.9 µs/ep` | `80.1–132.5 µs/ep` |
| **PPC 도쿄 3트랙 정상 2D RMS** *(BRDC/RTK)* | `2.85–6.32 m` | `3.58–27.61 m` *(run2–run1)* | `2.83–6.29 m` | **`2.82–6.30 m`** |
| **PPC 6트랙 대형 오고정 (`>50 cm`)** | — | `0` | `0` | **`0`** |
| **PPC Attack C `C3` RTK/PPP 억제** | — | — | `0/10` *(RF 브리지 미사용)* | **`60/60` (6트랙 전수 `10/10`)** |

---

## 4. 저장소 구조

- [`README.md`](README.md) / [`README_KR.md`](README_KR.md) — 영문·국문 통합 개요 (보정료 0원 주력 + 동물 태그 적용 사례 + 단독 엔진 벤치마크)
- [`use-cases/animal-tag/`](use-cases/animal-tag/README_KR.md) — 초저전력 야생동물 태그·가축 가상울타리 벤치마크 (`Nav v1.4.8 L1-Lite`, `50.6 KB` SRAM), JSON 실측 로그 및 300 DPI 차트 (`fig1`–`fig4`)
- [`include/cs_nav.h`](include/cs_nav.h) — CoreScalar Nav v1.4.8 동결 공개 C99 ABI 헤더 *(ESKF, I/O Add-On 및 제로카피 브리지 헤더는 암호화 평가판 SDK에 포함)*
- [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE.md) / [`docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md`](docs/ZERO_SUBSCRIPTION_OEM_GUIDE_KR.md) — 차기 E6/L6 하드웨어 BOM, 8대 권역 무료 보정 가이드, 기존 단말기 전환안 및 0–5분 초기 수렴 안내
- [`docs/STANDALONE_ENGINES.md`](docs/STANDALONE_ENGINES.md) — Nav v1.4.8, ESKF v1.1.2, Add-On v1.0.0 상세 기술 사양 및 ABI 개요
- [`docs/EVALUATION_REQUEST.md`](docs/EVALUATION_REQUEST.md) — 암호화 평가판 바이너리 SDK 요청 절차
- [`docs/charts/`](docs/charts/) — 300 DPI 검증 차트 (`fig1`–`fig4`)
- [`benchmarks/`](benchmarks/) — 실도로 검증 CSV 데이터셋 및 무기준국 상세 비교 보고서
- [`examples/zero_sub_suite_quickstart.c`](examples/zero_sub_suite_quickstart.c) — 제로-힙 C99 통합 골격 예제
- [`LICENSE`](LICENSE) & [`SHA256SUMS.txt`](SHA256SUMS.txt) — 독점 평가 라이선스 및 파일 무결성 매니페스트

---

## 5. 문의, 상용 라이선스 및 법적 고지

- **개발사:** 주식회사 코어스칼라 (CoreScalar Inc.) *(NVIDIA Inception 회원사 · 세종특별자치시)*
- **기술 평가(PoC) 및 상용 라이선스 문의:** **`k.jung@corescalar.com`**
- **웹사이트:** [https://corescalar.com](https://corescalar.com)
- **All Rights Reserved / 독점 권리 고지:** 본 저장소의 문서, 벤치마크 리포트, 차트 및 공개 인터페이스 헤더는 기술 평가 및 연동 참조 목적으로만 제공되며, 주식회사 코어스칼라의 사전 서면 동의 없는 상업적 사용·재배포·수정·2차 저작물 생성을 엄격히 금지합니다. 오픈소스 라이선스(MIT, Apache-2.0, BSD, GPL 등)는 부여되지 않습니다.
- **Binary-Only & 역설계 금지:** 핵심 엔진 원천 소스코드는 공개되지 않으며, 별도 서면 계약에 따라 지정 타깃용 바이너리 형태로만 제공됩니다. 역설계, 디컴파일, 디스어셈블 및 알고리즘 추출을 일체 금지합니다.
- **특허 출원 중(Patent Pending):** 본 저장소에 소개된 기술 및 아키텍처는 대한민국 특허 출원 중(Patent Pending)입니다.

**Copyright © 2026 CoreScalar Inc. All Rights Reserved. 특허 출원 중.**
