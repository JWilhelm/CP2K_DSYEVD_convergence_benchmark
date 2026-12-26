# Usage (in the repository): table.py : table of all crystals from outputs/, energies in Ha
import glob, os, re
def run(d):
    if not os.path.exists(d + '/r.out'): return 'missing', 0
    s = open(d + '/r.out', errors='replace').read()
    e = re.findall(r'ENERGY\| Total FORCE_EVAL.*?(-?\d+\.\d+)\s*$', s, re.M)
    n = max([float(x) for x in re.findall(r'(\d+\.\d+) s', open(d + '/r.err', errors='replace').read())], default=0.0)
    if 'PROGRAM ENDED AT' in s and e: return '%.9f' % float(e[-1]), n
    return ('stops' if 'diagonalization with dsyevd failed' in s else 'OTHER ERROR'), n
print('| Crystal | Current CP2K master, 2 x 8 | This pull request, 2 x 8 | 1 x 8 | 2 x 4 | Time of DSYEVD, current CP2K master, 1 x 8 (s) | Time of DSYEV, this pull request, 1 x 8 (s) | Largest difference |')
print('|---|---|---|---|---|---|---|---|')
ok = {}; largest = 0
names = sorted(os.path.basename(f).split('_')[0] for f in glob.glob('inputs/*_admm-tzp_k6_a0.inp') if not os.path.basename(f).startswith('PBE'))
for c in names:
    m = run(f'outputs/master/2x8/{c}'); p = [run(f'outputs/pull_request/{l}/{c}') for l in ('2x8', '1x8', '2x4')]
    t = run(f'outputs/master/1x8/{c}')
    e = [float(x[0]) for x in [m, t] + p if x[0][0] == '-']; d = max(e) - min(e); largest = max(largest, d)
    print(f'| {c} | {m[0]} | ' + ' | '.join(x[0] for x in p) + f' | {t[1]:.3f} | {p[1][1]:.3f} | {d:.0e} |')
    for k, x in zip(('master 2x8', 'pr 2x8', 'pr 1x8', 'pr 2x4'), [m] + p): ok[k] = ok.get(k, 0) + (x[0][0] == '-')
print(f'\nRuns that finish: current CP2K master {ok["master 2x8"]} of {len(names)} (2 x 8); this pull request ' + ', '.join(f'{ok["pr " + l]} of {len(names)} ({l.replace("x", " x ")})' for l in ('2x8', '1x8', '2x4')) + f'. Largest energy difference between the runs of one crystal: {largest:.0e} Ha.')
