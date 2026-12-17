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

- Date / environment:
- What I implemented or modified:
- Correctness check:
- Results and speedup (baseline median / alternative median):
- Explanation and limitations:
- What I would try next:

This starter is not a completed student achievement or a claim of hardware acceleration.
