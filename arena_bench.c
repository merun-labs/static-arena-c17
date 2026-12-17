#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
/*
 * static-arena-c17 — Reference Artifact for ZND-10
 * Static Linear Arenas (Zero-Malloc) & <4 KiB Stack Discipline in Portable ISO C17
 * Author: R. Morbeck (Merun Labs, Brasilia, DF, Brazil) | ORCID: 0009-0009-8291-4263
 * License: MIT
 */
#include <stdint.h>
#include <stddef.h>
#include <stdalign.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define NOINLINE __declspec(noinline)
static double now_us(void) {
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER t;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1e6 / (double)freq.QuadPart;
}
#else
#include <time.h>
#define NOINLINE __attribute__((noinline))
static double now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e6 + (double)ts.tv_nsec * 1e-3;
}
#endif

typedef struct {
    uint8_t *base;
    size_t   cap;
    size_t   offset;
    size_t   peak;
    uint32_t fail_count;
} LinearArena;

static inline void arena_init(LinearArena *a, uint8_t *buf, size_t cap) {
    a->base = buf;
    a->cap = cap;
    a->offset = 0;
    a->peak = 0;
    a->fail_count = 0;
}

static inline void arena_reset(LinearArena *a) {
    a->offset = 0;
}

/* Fail-closed 16-byte aligned bump allocator (zero overflow, zero malloc) */
static inline void *arena_alloc(LinearArena *a, size_t size) {
    size_t aligned = (a->offset + 15u) & ~(size_t)15u;
    if (aligned < a->offset || size > a->cap || aligned > a->cap - size) {
        a->fail_count++;
        return NULL;
    }
    void *ptr = a->base + aligned;
    a->offset = aligned + size;
    if (a->offset > a->peak) a->peak = a->offset;
    return ptr;
}

/* Workload: allocate K heterogeneous records per frame, process, release */
#define K_RECS 64

static const size_t REC_SIZES[8] = {32, 48, 64, 96, 128, 192, 256, 384};

NOINLINE uint32_t frame_heap_malloc(uint32_t seed) {
    uint8_t *ptrs[K_RECS];
    uint32_t acc = seed;
    for (int i = 0; i < K_RECS; i++) {
        size_t sz = REC_SIZES[i & 7];
        ptrs[i] = (uint8_t *)malloc(sz);
        if (!ptrs[i]) {
            for (int j = 0; j < i; j++) free(ptrs[j]);
            return 0u;
        }
        ptrs[i][0] = (uint8_t)(seed + (uint32_t)i);
        ptrs[i][sz - 1] = (uint8_t)(seed ^ (uint32_t)(i * 13));
        acc = (acc * 1664525u + 1013904223u) ^ (uint32_t)ptrs[i][0] ^ ((uint32_t)ptrs[i][sz - 1] << 8);
    }
    for (int i = 0; i < K_RECS; i++) {
        free(ptrs[i]);
    }
    return acc;
}

NOINLINE uint32_t frame_static_arena(LinearArena *arena, uint32_t seed) {
    arena_reset(arena);
    uint8_t *ptrs[K_RECS];
    uint32_t acc = seed;
    for (int i = 0; i < K_RECS; i++) {
        size_t sz = REC_SIZES[i & 7];
        ptrs[i] = (uint8_t *)arena_alloc(arena, sz);
        if (!ptrs[i]) return 0u;
        ptrs[i][0] = (uint8_t)(seed + (uint32_t)i);
        ptrs[i][sz - 1] = (uint8_t)(seed ^ (uint32_t)(i * 13));
        acc = (acc * 1664525u + 1013904223u) ^ (uint32_t)ptrs[i][0] ^ ((uint32_t)ptrs[i][sz - 1] << 8);
    }
    /* O(1) bulk release on next reset — zero individual free() calls */
    return acc;
}

/* Stack boundary probes for static assembly inspection (__chkstk threshold = 4096 B) */
NOINLINE uint32_t stack_safe_3072b(uint32_t x) {
    uint8_t buf[3072];
    for (size_t i = 0; i < sizeof(buf); i += 64u) buf[i] = (uint8_t)(x + (uint32_t)i);
    uint32_t s = 0;
    for (size_t i = 0; i < sizeof(buf); i += 64u) s += buf[i];
    return s;
}

NOINLINE uint32_t stack_probe_4096b(uint32_t x) {
    uint8_t buf[4096];
    for (size_t i = 0; i < sizeof(buf); i += 64u) buf[i] = (uint8_t)(x + (uint32_t)i);
    uint32_t s = 0;
    for (size_t i = 0; i < sizeof(buf); i += 64u) s += buf[i];
    return s;
}

static int cmp_dbl(const void *a, const void *b) {
    double da = *(const double *)a, db = *(const double *)b;
    return (da > db) - (da < db);
}

static void calc_stat(double *v, int n, double *med, double *riqr) {
    qsort(v, (size_t)n, sizeof(double), cmp_dbl);
    *med = (n & 1) ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
    *riqr = (*med > 0.0) ? ((v[(3 * n) / 4] - v[n / 4]) / *med) * 100.0 : 0.0;
}

int main(void) {
    static alignas(16) uint8_t arena_mem[16384];
    LinearArena arena;
    arena_init(&arena, arena_mem, sizeof(arena_mem));

    /* 1. Bit-exact parity + fail-closed OOM test */
    uint32_t h1 = frame_heap_malloc(0x9E3779B9u);
    uint32_t h2 = frame_static_arena(&arena, 0x9E3779B9u);
    if (h1 != h2) { fprintf(stderr, "PARITY FAIL\n"); return 1; }

    /* Fail-closed overflow test on tiny 64 B arena */
    alignas(16) uint8_t tiny_mem[64];
    LinearArena tiny;
    arena_init(&tiny, tiny_mem, sizeof(tiny_mem));
    void *ok_p = arena_alloc(&tiny, 48);
    void *fail_p = arena_alloc(&tiny, 32);
    void *wrap_p = arena_alloc(&tiny, (size_t)-16);
    if (!ok_p || fail_p != NULL || wrap_p != NULL || tiny.fail_count != 2u) {
        fprintf(stderr, "FAIL_CLOSED CHECK FAILED\n");
        return 1;
    }
    printf("PARITY_OK: hash=0x%08x | arena_peak=%zu B / %zu B | fail_closed=PASS (2/2 rejections)\n",
           h1, arena.peak, arena.cap);
    printf("STACK_PROBES: safe3072=%u probe4096=%u\n",
           stack_safe_3072b(7u), stack_probe_4096b(7u));

    /* 2. ABBA r=15 benchmark (heap malloc/free vs static linear arena, 64 allocs/frame) */
    const int ROUNDS = 15;
    const int FRAMES = 10000;
    double th[30], ta[30], ratios[15];
    uint32_t sink = 0;

    /* Warmup */
    for (int i = 0; i < 1000; i++) {
        sink ^= frame_heap_malloc((uint32_t)i);
        sink ^= frame_static_arena(&arena, (uint32_t)i);
    }

    int idx = 0;
    for (int r = 0; r < ROUNDS; r++) {
        double t0 = now_us();
        for (int i = 0; i < FRAMES; i++) sink ^= frame_heap_malloc((uint32_t)i);
        double m1 = (now_us() - t0) / (double)FRAMES;

        t0 = now_us();
        for (int i = 0; i < FRAMES; i++) sink ^= frame_static_arena(&arena, (uint32_t)i);
        double a1 = (now_us() - t0) / (double)FRAMES;

        t0 = now_us();
        for (int i = 0; i < FRAMES; i++) sink ^= frame_static_arena(&arena, (uint32_t)i);
        double a2 = (now_us() - t0) / (double)FRAMES;

        t0 = now_us();
        for (int i = 0; i < FRAMES; i++) sink ^= frame_heap_malloc((uint32_t)i);
        double m2 = (now_us() - t0) / (double)FRAMES;

        th[idx] = m1; ta[idx] = a1; idx++;
        th[idx] = m2; ta[idx] = a2; idx++;
        ratios[r] = (0.5 * (m1 + m2)) / (0.5 * (a1 + a2));
    }

    double mh, rh, ma, ra, msp, rsp;
    calc_stat(th, 30, &mh, &rh);
    calc_stat(ta, 30, &ma, &ra);
    calc_stat(ratios, ROUNDS, &msp, &rsp);
    printf("HEAP_MALLOC_64  : median=%6.3f us/frame (%5.2f ns/alloc) | rIQR=%4.2f%%\n", mh, (mh * 1e3) / K_RECS, rh);
    printf("STATIC_ARENA_64 : median=%6.3f us/frame (%5.2f ns/alloc) | rIQR=%4.2f%%\n", ma, (ma * 1e3) / K_RECS, ra);
    printf("ABBA_SPEEDUP    : %5.2fx (rIQR=%4.2f%%) | heap_calls_per_frame: 128 -> 0\n", msp, rsp);
    printf("SINK=0x%08x\n", sink);
    return 0;
}
