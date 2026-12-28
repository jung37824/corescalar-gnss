# Requesting an Encrypted Evaluation Binary SDK (PoC)

CoreScalar GNSS engines (**Nav v1.4.8**, **GNSS/INS ESKF v1.1.2**, and **GNSS I/O Add-On v1.0.0**) are proprietary, patent-pending OEM software developed by **CoreScalar Inc.**

To protect pending intellectual property, no proprietary source code (`src/*`), internal headers, or prebuilt binaries are hosted in this public repository.

## What Is Provided Upon Evaluation Request (Under Mutual NDA)

- **Serialized, AES-256 Encrypted Binary SDK Package** with SHA-256 verification manifest:
  - `libcs_nav_pro.a/.so` and `libcs_nav_l1_lite.a/.so` (v1.4.8)
  - `libcs_ins_eskf.a/.so` and `libcs_ins_eskf_lite.a/.so` (v1.1.2)
  - `libcs_gnss_io.a/.so` (v1.0.0)
  - Complete public C99 headers & 2-engine / 3-engine header-only bridge headers (`cs_io_eskf_bridge.h`, `cs_io_nav_bridge.h`, `cs_io_suite_bridge.h`)
- **Supported Target Platforms:**
  - Linux `x86_64` / `ARM64` (NVIDIA Jetson, Raspberry Pi, automotive SoC)
  - Windows `x64`
  - Embedded MCU / RTOS cross-compiled static libraries (`ARM Cortex-M7 / M33 / R5`, FreeRTOS, Zephyr, bare-metal)
- **Custom NRE Integration Options:**
  - Target chipset satellite SSR decoder integration (**Galileo HAS E6-B**, **QZSS MADOCA-PPP L6E / CLAS L6D**, **SouthPAN**, **BeiDou PPP-B2b**)
  - Vendor-specific binary protocol parsers (**Unicore**, **Quectel**, **u-blox**, **Septentrio**)
  - Platform-specific IMU/wheel-odometer/V-SLAM global-anchor coupling

## How to Request

Email **k.jung@corescalar.com** with:
1. Organization name, application domain (e.g., telematics, micromobility, robotics, UAV, agriculture, defense), and target region.
2. Target GNSS receiver module (e.g., ZED-X20P, ZED-F9P, mosaic-X5, UM980/UM982, LG290P) and host MCU/SoC architecture.
3. Desired evaluation tier (`Add-On + Nav Pro` Zero-Sub Standard, `ESKF` Anti-Jamming, or `3-Engine Full Suite`).

- **Website:** https://corescalar.com
- **ORCID:** https://orcid.org/0009-0007-7283-2083
