"""Rebuild the figure from recorded course timings. No Slurm jobs are submitted."""
import csv
from collections import defaultdict
from pathlib import Path
from statistics import median

import matplotlib.pyplot as plt

folder = Path(__file__).parent
samples = defaultdict(dict)
with (folder / "timings.csv").open() as source:
    for system, width, mode, version, processes, threads, run, seconds in list(csv.reader(source))[1:]:
        key = system, int(width), mode, version, int(processes), int(threads)
        assert run not in samples[key] and float(seconds) > 0
        samples[key][run] = float(seconds) * 1000

sizes = [512, 1024, 2048, 4096]
counts = [1, 2, 4, 8]
configs = [('Sequential', 1, 1)] + [('Parallel', p, t) for p in counts for t in counts]
expected = {(s, w, m, *config) for s in ('ISU', 'Expanse') for w in sizes
            for m in ('grey', 'blur', 'edges', 'all') for config in configs}
assert set(samples) == expected
assert all(set(group) == set('12345') for group in samples.values())

fig, axes = plt.subplots(1, 2, figsize=(11, 4.8), layout='constrained')
for ax, system in zip(axes, ['Expanse', 'ISU']):
    ax.set_title(system if system == 'Expanse' else 'ISU Linux server', loc='left', weight='bold', pad=12)
    ax.set_xticks(counts, [str(p) for p in counts])
    ax.set_xlabel('MPI processes  ·  8 threads per process', labelpad=10)
    ax.set_ylabel('Filter time (ms)')
    ax.spines[:].set_visible(False)
    ax.grid(axis='y', color='#dce4ed')
    ax.set_axisbelow(True)
    ax.set_xlim(.45, 8.6)
    for size, color in [(2048, '#ba4a18'), (4096, '#006e75')]:
        groups = [samples[system, size, 'all', 'Parallel', p, 8].values() for p in counts]
        y = [median(g) for g in groups]
        ax.fill_between(counts, [min(g) for g in groups], [max(g) for g in groups], color=color, alpha=.16)
        ax.plot(counts, y, 'o-', linewidth=2.4, color=color, label=f'{size} × {size}')
        print(system, size, [round(t, 2) for t in y])
    ax.set_ylim(bottom=0)
    ax.legend(frameon=False)
fig.savefig(folder / 'scaling.png', dpi=160, metadata={'Software': 'Matplotlib'})
