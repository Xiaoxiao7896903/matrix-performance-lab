#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TRIALS 5

/* Row-major storage: element (i,j) is at i*n+j. */
static void matmul_ijk(int n, const float *a, const float *b, float *c) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k)
                c[i*n+j] += a[i*n+k] * b[k*n+j];
}

static void matmul_ikj(int n, const float *a, const float *b, float *c) {
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                c[i*n+j] += a[i*n+k] * b[k*n+j];
}

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

static double measure(int n, const float *a, const float *b, float *c,
                       void (*fn)(int, const float *, const float *, float *)) {
    memset(c, 0, (size_t)n*n*sizeof(*c)); /* Reset outside timed section. */
    double start = now();
    fn(n, a, b, c);
    return (now() - start) * 1000.0;
}

static int compare_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

/* Independent known-answer test:
 * [[1,2],[3,4]] x [[5,6],[7,8]] = [[19,22],[43,50]]. */
static int test_known_answer(void) {
    const int n = 2;
    const float a[4] = {1, 2, 3, 4};
    const float b[4] = {5, 6, 7, 8};
    const float expected[4] = {19, 22, 43, 50};
    float c[4];
    int ok = 1;
    memset(c, 0, sizeof(c));
    matmul_ijk(n, a, b, c);
    for (int i = 0; i < 4; ++i)
        if (c[i] != expected[i]) ok = 0;
    memset(c, 0, sizeof(c));
    matmul_ikj(n, a, b, c);
    for (int i = 0; i < 4; ++i)
        if (c[i] != expected[i]) ok = 0;
    fprintf(stderr, "Known-answer 2x2 test: %s\n", ok ? "PASS" : "FAIL");
    return ok;
}

int main(void) {
    if (!test_known_answer()) return 3;
    int sizes[] = {64, 128, 256, 512};
    puts("n,trial,ijk_ms,ikj_ms,correct");
    for (size_t s = 0; s < sizeof(sizes)/sizeof(sizes[0]); ++s) {
        int n = sizes[s];
        size_t count = (size_t)n*n, bytes = count*sizeof(float);
        float *a = malloc(bytes), *b = malloc(bytes);
        float *c1 = malloc(bytes), *c2 = malloc(bytes);
        if (!a || !b || !c1 || !c2) {
            fprintf(stderr, "Allocation failed\n");
            free(a); free(b); free(c1); free(c2); return 1;
        }
        /* Small integer inputs stored as float: exact results at these sizes. */
        for (size_t i = 0; i < count; ++i) {
            a[i] = (float)((i*17 + 3) % 19) - 9.0f;
            b[i] = (float)((i*11 + 7) % 23) - 11.0f;
        }
        double t1[TRIALS], t2[TRIALS];
        /* Warm-up; trial order alternates to reduce ordering bias. */
        measure(n,a,b,c1,matmul_ijk); measure(n,a,b,c2,matmul_ikj);
        for (int t = 0; t < TRIALS; ++t) {
            if (t % 2 == 0) {
                t1[t] = measure(n,a,b,c1,matmul_ijk);
                t2[t] = measure(n,a,b,c2,matmul_ikj);
            } else {
                t2[t] = measure(n,a,b,c2,matmul_ikj);
                t1[t] = measure(n,a,b,c1,matmul_ijk);
            }
            int ok = 1;
            for (size_t i = 0; i < count; ++i)
                if (c1[i] != c2[i]) { ok = 0; break; }
            printf("%d,%d,%.6f,%.6f,%s\n",n,t+1,t1[t],t2[t],ok?"yes":"no");
            if (!ok) { free(a); free(b); free(c1); free(c2); return 2; }
        }
        qsort(t1,TRIALS,sizeof(double),compare_double);
        qsort(t2,TRIALS,sizeof(double),compare_double);
        fprintf(stderr,"N=%d: median ijk %.3f ms, ikj %.3f ms, speedup %.2fx\n",
                n,t1[TRIALS/2],t2[TRIALS/2],t1[TRIALS/2]/t2[TRIALS/2]);
        free(a); free(b); free(c1); free(c2);
    }
    return 0;
}
