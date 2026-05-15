# RetryIX HFT Lite SDK

Standalone public-safe SDK for low-latency market signal and risk gating.

This project is intentionally separated from private RetryIX runtime internals so
it can be shared for evaluation, demos, and partner onboarding without exposing
patent-sensitive implementation details.

## What It Does

- Ingests tick-like market frames
- Produces stage-level execution class (`Resident` / `Staged` / `Fallback`)
- Produces risk decision (`Allow` / `Throttle` / `Block`)
- Produces intent score and estimated latency
- Supports JSON in/out demo flow
- Supports binary-first evaluation via DLL + C ABI header

## What It Does Not Expose

- Internal scheduling and routing internals
- Private acceleration internals
- Proprietary policy tables, telemetry, or model IP
- Hardware-specific implementation details
- Broker APIs, exchange gateways, or order placement logic
- Production trading connectivity

## Quick Start

```bash
cd sdk/retryix_hft_lite
cargo build
cargo test
cargo run --example basic_usage
cargo run --example json_demo -- examples/json_demo_input.json examples/json_demo_output.json
```

## Binary / FFI Delivery

Build shared library:

```bash
cargo build --release
```

Windows output example:

```text
target/release/retryix_hft_lite.dll
```

C ABI header:

```text
include/retryix_hft_lite.h
```

This allows binary-first distribution for evaluation without exposing private
RetryIX runtime internals.

C integration sample:

```text
examples/c_api_usage.c
```

## Public Boundary

This SDK is an application-layer signal/risk evaluation package.

It is **not** a production trading system and does not include execution
connectivity, broker APIs, exchange gateways, or order placement.

Outputs such as stage class, risk decision, intent score, and estimated latency
are technical demonstration outputs only. They are not financial advice and must
not be relied upon for live trading or investment decisions.

## License Boundary

This project is **not MIT licensed**.

It is provided under the **RetryIX HFT Lite SDK Evaluation License v1.0**:

- personal, academic, research, demo, and non-commercial evaluation use is allowed
- commercial use requires a separate written commercial license from RetryIX
- redistribution, resale, SaaS/cloud use, proprietary trading integration,
  enterprise deployment, and commercial analytics use require written permission

See:

```text
LICENSE
LICENSE_SUMMARY.md
```

Commercial license contact:

```text
ice____@msn.com
```

## Distribution Notes

Recommended public evaluation package:

```text
retryix_hft_lite_win64/
 ┣ LICENSE
 ┣ LICENSE_SUMMARY.md
 ┣ README.md
 ┣ retryix_hft_lite.dll
 ┣ retryix_hft_lite.dll.exp
 ┣ retryix_hft_lite.dll.lib
 ┗ retryix_hft_lite.h
```

Do not include private RetryIX runtime internals, proprietary policy tables,
private dispatch logic, or patent-sensitive implementation details in this
public package.
