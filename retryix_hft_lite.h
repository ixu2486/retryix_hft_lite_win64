#ifndef RETRYIX_HFT_LITE_H
#define RETRYIX_HFT_LITE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct retryix_hft_lite_engine retryix_hft_lite_engine;

typedef struct retryix_hft_lite_config {
    uint8_t resident_stages[4];
    float resident_latency_us[4];
    float staged_latency_us[4];
    float fallback_latency_us[4];
    float throttle_spread_bps;
    float block_spread_bps;
    float block_notional_usd;
} retryix_hft_lite_config;

typedef struct retryix_hft_lite_tick {
    uint32_t symbol_id;
    float price_delta_bps;
    float spread_bps;
    float depth_imbalance;
    float notional_usd;
} retryix_hft_lite_tick;

typedef struct retryix_hft_lite_outcome {
    uint32_t symbol_id;
    float hotness_score;
    float volatility_score;
    uint32_t risk_code; /* 0=Allow, 1=Throttle, 2=Block */
    float order_intent_score;
    float estimated_total_latency_us;
    uint32_t stage_class_codes[4]; /* 0=Resident, 1=Staged, 2=Fallback */
    float stage_latency_us[4];
} retryix_hft_lite_outcome;

/* returns 0 on success */
int32_t retryix_hft_lite_default_config(retryix_hft_lite_config* out_cfg);

/* returns engine pointer or NULL */
retryix_hft_lite_engine* retryix_hft_lite_engine_new(
    const retryix_hft_lite_config* cfg_or_null
);

void retryix_hft_lite_engine_free(retryix_hft_lite_engine* engine);

/* returns 0 on success, non-zero on invalid pointers */
int32_t retryix_hft_lite_process_tick(
    retryix_hft_lite_engine* engine,
    const retryix_hft_lite_tick* tick,
    retryix_hft_lite_outcome* out
);

#ifdef __cplusplus
}
#endif

#endif /* RETRYIX_HFT_LITE_H */

