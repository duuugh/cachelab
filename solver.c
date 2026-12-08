/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */

#include <stdint.h>
#include "solver.h"

/* 判断n个间隔为stride的块能否同时留在缓存中 */
static int all_hit(int n, uint32_t stride)
{
    cache_flush();

    /* 第一轮：装入n个不同的块 */
    for (int i = 0; i < n; i++)
        cache_load(i * stride);

    /* 第二轮：检查是否全部命中 */
    for (int i = 0; i < n; i++) {
        if (!cache_load(i * stride))
            return 0;
    }

    return 1;
}

/* 构造替换过程，检查第target个块是否仍在缓存中 */
static int probe_policy(int E, uint32_t stride, int target)
{
    cache_flush();

    /* 填满同一个缓存组 */
    for (int i = 0; i < E; i++)
        cache_load(i * stride);

    /* 再次访问最早装入的块 */
    cache_load(0);

    /* 装入新块，触发替换 */
    cache_load(E * stride);

    /* 检查指定块是否被替换 */
    return cache_load(target * stride);
}

void solve(void)
{
    int b = 0;
    int s, E;
    int policy = POLICY_LRU;
    int write_allocate;
    uint32_t stride;

    /* 1. 求块偏移位数b */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* 2. 求相联度E */
    stride = 1u << (b+9);

    for (E = 1; E <= 16; E++) {
        if (!all_hit(E+1, stride))
            break;
    }

    /* 3. 求组索引位数s */
    for (s = 1; s <= 9; s++) {
        stride = 1u << (b+s);

        if (!all_hit(E+1, stride))
            break;
    }

    /* 4. 判断是否采用写分配 */
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    /* 5. 判断替换策略 */
    if (E > 1) {
        int lru_possible = 1;
        int fifo_possible = 1;

        stride = 1u << (b+s);

        for (int i = 0; i < 32; i++) {
            int hit0 = probe_policy(E, stride, 0);
            int hit1 = probe_policy(E, stride, 1);

            /* LRU：第0块命中，第1块缺失 */
            if (!hit0 || hit1)
                lru_possible = 0;

            /* FIFO：第0块缺失，第1块命中 */
            if (hit0 || !hit1)
                fifo_possible = 0;

            /* 两种确定性策略均被排除 */
            if (!lru_possible && !fifo_possible)
                break;
        }

        if (lru_possible)
            policy = POLICY_LRU;
        else if (fifo_possible)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    /* 6. 提交探测结果 */
    report(b, s, E, policy, write_allocate);
}