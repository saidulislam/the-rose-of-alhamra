"""Compare matched TrimUI timing logs from the Rose QA runner, using the standard library."""
import argparse
from math import isfinite
from pathlib import Path
from statistics import mean
import re

def read(path, frames):
    lines = Path(path).read_text().splitlines()
    timing, poses = [], []
    for line in lines:
        if line.startswith("ms "):
            _, tick, scene, value = line.split()
            value = float(value)
            if int(tick) != len(timing) or not isfinite(value) or value <= 0:
                raise ValueError(f"{path} invalid timing row {line}")
            timing.append((int(scene), value))
        if line.startswith("pose "):
            poses.append(tuple(map(int, line.split()[1:])))
    ends = [line for line in lines if line.startswith("end frames=")]
    if len(timing) != frames or len(ends) != 1 or not re.fullmatch(
            rf"end frames={frames} wins=\d+ GL=0", ends[0]):
        raise ValueError(f"{path} incomplete run or GL error")
    if [p[0] for p in poses] != list(range(0, frames, 2)):
        raise ValueError(f"{path} missing pose samples")
    return timing, poses, ends, lines[0]

def report(values, budget):
    values = sorted(values)
    def pct(q):
        i = q * (len(values)-1)
        j = int(i)
        return round(values[j] + (i-j)*(values[min(j+1,len(values)-1)]-values[j]), 2)
    return dict(samples=len(values), fps=round(1000/mean(values),2),
                median_ms=pct(.5), p95_ms=pct(.95), p99_ms=pct(.99),
                over_budget=sum(v>budget for v in values))

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("baseline")
    p.add_argument("candidate")
    p.add_argument("--frames", type=int, required=True)
    p.add_argument("--warmup", type=int, default=8)
    p.add_argument("--target", type=float, default=30)
    a = p.parse_args()
    if not 0 <= a.warmup < a.frames or not isfinite(a.target) or a.target <= 0:
        p.error("invalid frame count, warmup or target")
    old, new = (read(path,a.frames) for path in (a.baseline,a.candidate))
    if old[1:] != new[1:] or [i for i,v in old[0]] != [i for i,v in new[0]]:
        p.error("renderer, result, poses, inputs or scene timing differ")
    print(old[3], "matched poses", len(old[1]), "target fps",a.target)
    for scene in sorted(set(i for i,v in old[0][a.warmup:])):
        for name, run in (("baseline",old),("candidate",new)):
            values = [v for i,v in run[0][a.warmup:] if i==scene]
            print(scene,name,report(values,1000/a.target))
if __name__=="__main__":
    try:
        main()
    except (OSError, ValueError, IndexError) as exc:
        raise SystemExit(str(exc))
