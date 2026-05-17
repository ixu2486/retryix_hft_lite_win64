# 03 Quick Verify

Purpose:
- Provide reproducible evaluation commands
- Verify the public sample behaves as described

Recommended steps:
1. Open terminal at `E:\0421\retryix_hft_lite_win64\hft_test`
2. Run:
```powershell
cargo check
cargo test
cargo run --release --bin retryix_hft_lite_ffi_latency_rc1
cargo run --release --bin retryix_hft_lite_gateway_closure_rc1_multirun
```
3. Confirm reports exist under:
`E:\0421\retryix_hft_lite_win64\hft_test\reports`

Expected public-safe validation points:
- FFI latency report generated
- Closure report generated
- Ghost-order telemetry present
- No requirement to expose proprietary internals

