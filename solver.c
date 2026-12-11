/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"
static int fits(int count, uint32_t stride)
{
    cache_flush();

    for (int i = 0; i < count; ++i)
        cache_load(i * stride);

    for (int i = 0; i < count; ++i) {
        if (!cache_load(i * stride))
            return 0;
    }
    return 1;
}

/* The first entry is the next victim. Unused entries start at -1. */
static int predict(int order[], int ways, int tag, int refresh_on_hit)
{
    int i = 0;
    while (i < ways && order[i] != tag)
        ++i;

    int hit = i < ways;
    if (hit && !refresh_on_hit)
        return 1;

    if (!hit)
        i = 0;
    for (; i + 1 < ways; ++i)
        order[i] = order[i + 1];
    order[ways - 1] = tag;
    return hit;
}

static int detect_policy(int ways, uint32_t stride)
{
    int lru[16], fifo[16];
    int matches_lru = 1, matches_fifo = 1;
    uint32_t state = 1;

    for (int i = 0; i < ways; ++i)
        lru[i] = fifo[i] = -1;

    cache_flush();
    for (int i = 0; i < 1024; ++i) {
        state = state * 1664525u + 1013904223u;
        int tag = (state >> 16) % (ways + 2);
        int hit = cache_load(tag * stride);

        matches_lru &= hit == predict(lru, ways, tag, 1);
        matches_fifo &= hit == predict(fifo, ways, tag, 0);
        if (!matches_lru && !matches_fifo)
            return POLICY_RANDOM;
    }

    return matches_lru ? POLICY_LRU : POLICY_FIFO;
}

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b)) {
        ++b;
    }

    uint32_t same_set_stride = 1u << (b + 9);

    int E = 1;
    while (E < 16 && fits(E + 1, same_set_stride))
        ++E;

    int s = 1;
    while (s < 9 && fits(E + 1, 1u << (b + s)))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = E == 1 ? POLICY_LRU : detect_policy(E, same_set_stride);
    report(b, s, E, policy, write_allocate);
}
