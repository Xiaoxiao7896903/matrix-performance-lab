import csv
import statistics
from collections import defaultdict
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

root = Path(__file__).resolve().parent
out = root / 'results'
rows = defaultdict(lambda: ([], []))
with (out / 'raw.csv').open(newline='') as f:
    for r in csv.DictReader(f):
        if r['correct'] != 'yes':
            raise ValueError('Incorrect result; do not compare performance')
        a, b = rows[int(r['n'])]
        a.append(float(r['ijk_ms']))
        b.append(float(r['ikj_ms']))
ns = sorted(rows)
if not ns or any(len(rows[n][0]) != 5 for n in ns):
    raise ValueError('Expected five valid trials per matrix size')
base = [statistics.median(rows[n][0]) for n in ns]
opt = [statistics.median(rows[n][1]) for n in ns]
with (out / 'summary.csv').open('w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['n','ijk_median_ms','ikj_median_ms','speedup'])
    for n, a, b in zip(ns, base, opt):
        w.writerow([n, f'{a:.6f}', f'{b:.6f}', f'{a/b:.4f}'])
plt.plot(ns, base, 'o-', label='i-j-k')
plt.plot(ns, opt, 's-', label='i-k-j')
plt.yscale('log')
plt.xticks(ns)
plt.xlabel('Matrix dimension N (N x N)')
plt.ylabel('Median runtime (ms, log scale)')
plt.title('CPU matrix multiplication benchmark')
plt.grid(True, alpha=.25)
plt.legend()
plt.tight_layout()
plt.savefig(out / 'runtime.png', dpi=180)
