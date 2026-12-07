/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_blocks_fit(uint32_t stride, int count)
{
    cache_flush();

    for (int i = 0; i < count; ++i) {
        cache_load((uint32_t)i * stride);
    }

    for (int i = 0; i < count; ++i) {
        if (!cache_load((uint32_t)i * stride)) {
            return 0;
        }
    }

    return 1;
}

static int detect_policy(uint32_t set_stride, int E)
{
    if (E == 1) {
        return POLICY_LRU;
    }

    int first_block_hits = 0;
    const int trials = 512;

    for (int trial = 0; trial < trials; ++trial) {
        cache_flush();
        for (int i = 0; i < E; ++i) {
            cache_load((uint32_t)i * set_stride);
        }

        cache_load(0);
        cache_load((uint32_t)E * set_stride);

        first_block_hits += cache_load(0);
    }

    if (first_block_hits == trials) {
        return POLICY_LRU;
    }
    if (first_block_hits == 0) {
        return POLICY_FIFO;
    }
    return POLICY_RANDOM;
}

void solve(void)
{
    int b = 0;
    for (b = 3; b <= 7; ++b) {
        cache_flush();
        cache_load(0);

        if (!cache_load(UINT32_C(1) << b)) {
            break;
        }
    }

    uint32_t max_stride = UINT32_C(1) << (b + 9);
    int E;
    for (E = 1; E < 16; ++E) {
        if (!all_blocks_fit(max_stride, E + 1)) {
            break;
        }
    }

    int s;
    for (s = 1; s < 9; ++s) {
        uint32_t stride = UINT32_C(1) << (b + s);
        if (!all_blocks_fit(stride, E + 1)) {
            break;
        }
    }

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    uint32_t set_stride = UINT32_C(1) << (b + s);
    int policy = detect_policy(set_stride, E);

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    report(b, s, E, policy, write_allocate);
}