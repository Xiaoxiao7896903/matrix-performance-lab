# Matrix multiplication performance lab

A CPU-only introductory AI systems experiment. Compare two implementations of the same matrix multiplication, not different AI models or hardware. Starter code supplied for learning; students should understand, modify, execute and document their own work.

## Run in GitHub Codespaces (Linux)

```bash
mkdir -p results
gcc --version > results/environment.txt
lscpu >> results/environment.txt
uname -a >> results/environment.txt
printf '\nBuild: gcc -O2 -std=c11 benchmark.c -o benchmark\n' >> results/environment.txt
gcc -O2 -std=c11 benchmark.c -o benchmark
./benchmark > results/raw.csv 2> results/console.txt
cat results/console.txt
python3 -m venv .venv
source .venv/bin/activate
python -m pip install matplotlib
python plot.py
```

Inspect `results/raw.csv`, `summary.csv`, `runtime.png`, `environment.txt`, and `console.txt`. Do not commit the virtual environment or executable. Stop the Codespace after saving/committing work.

## Student tasks

1. Explain both loop orders. Trace a 2x2 example by hand. Add a small independently known test (e.g. [[1,2],[3,4]] x [[5,6],[7,8]] = [[19,22],[43,50]]).
2. Run the experiment yourself. The same deterministic inputs and compiler settings are used for both versions. Five trials, one warm-up, alternating order, median runtime. Initialization/reset excluded from timing. Each trial compares results; this is not a substitute for the independent known test.
3. Record CPU, compiler, flags, date, and results; explain any unexpected outcomes. Cloud CPU timings can fluctuate. Do not claim a fixed speedup or direct GPU/NPU results.
4. Explain row-major storage and locality: in i-j-k, B is traversed down a column in the inner loop; in i-k-j, B and C are traversed along rows. The changed access pattern may improve cache locality and compiler vectorization, without reducing asymptotic arithmetic complexity. No cache-miss measurements are made by this starter.
5. Optional: test a different compiler flag in a separate labeled run, or add a blocked version. Keep conditions comparable.

## Report (fill with actual observations)

- Date / environment: 2026-12-17 (UTC), Linux x86_64, Intel(R) Core(TM) i9-14900HX (16 logical CPUs), gcc 14.2.0, compile flag `gcc -O2 -std=c11 benchmark.c -o benchmark`; details saved in `results/environment.txt`.
- What I implemented or modified: 修复了 `benchmark.c` 中 `now()` 后多余的字符；新增独立已知答案测试 `test_known_answer()`，对 i-j-k 和 i-k-j 两种实现分别用 2x2 矩阵 [[1,2],[3,4]] x [[5,6],[7,8]] 验证输出 [[19,22],[43,50]]。手工推算：C[0][0]=1x5+2x7=19，C[0][1]=1x6+2x8=22，C[1][0]=3x5+4x7=43，C[1][1]=3x6+4x8=50。i-j-k 为外层 i、中层 j、内层 k；i-k-j 为外层 i、中层 k、内层 j，两者数学上等价，仅循环顺序不同。
- Correctness check: 独立 2x2 已知答案测试对两种实现均通过（PASS）；每次试验逐元素比较 i-j-k 与 i-k-j 的完整结果，所有矩阵规模（64/128/256/512）的 5 次试验均为 `correct=yes`。
- Results and speedup (baseline median / alternative median):
  | N | i-j-k 中位数 (ms) | i-k-j 中位数 (ms) | 加速比 |
  |---|---|---|---|
  | 64 | 0.071 | 0.093 | 0.77x |
  | 128 | 1.012 | 0.865 | 1.17x |
  | 256 | 8.850 | 6.522 | 1.36x |
  | 512 | 83.828 | 43.645 | 1.92x |
- Explanation and limitations: 普通二维数组按行优先存储。i-j-k 的内层循环沿 k 遍历 B 的列，访问 `B[k*n+j]` 时地址跨步为 n，空间局部性差，容易造成缓存未命中；i-k-j 的内层循环沿 j 遍历 B 和 C 的行，地址连续，空间局部性和编译器向量化机会更好。两种实现的渐近复杂度均为 O(n^3)，并没有减少计算量，改变的是访存模式。本次未直接测量缓存未命中率，缓存解释是基于理论的分析而非直接实验证据；小规模 N=64 时 i-k-j 反而略慢（0.77x），可能与循环开销、编译器优化和计时波动有关；云端/本机负载和 CPU 状态会使计时结果波动，不应据此声称固定加速比或 GPU/NPU 加速。
- What I would try next: 尝试矩阵转置（B^T 后按行访问）、分块矩阵乘法（Tiling）以提升缓存复用，并使用 `perf` 等工具测量缓存未命中率；在条件一致的前提下对比 `-O3`/`-march=native` 等编译选项，或尝试 OpenMP 并行化。

This starter is not a completed student achievement or a claim of hardware acceleration.
