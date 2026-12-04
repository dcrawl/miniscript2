import subprocess, sys, time, statistics
bins = sys.argv[1].split(",")
files = sys.argv[2].split(",")
reps = int(sys.argv[3]) if len(sys.argv) > 3 else 5
res = {(b,f): [] for b in bins for f in files}
outs = {}
for r in range(reps):
    for f in files:
        for b in bins:
            t = time.perf_counter()
            p = subprocess.run([b, f], capture_output=True, text=True)
            res[(b,f)].append(time.perf_counter() - t)
            outs.setdefault(f, {})[b] = p.stdout.strip().splitlines()[-1:] 
print("%-20s" % "benchmark" + "".join("%14s" % b.split("/")[-1] for b in bins) + "   change")
for f in files:
    meds = [statistics.median(res[(b,f)]) for b in bins]
    same = len(set(tuple(v) for v in outs[f].values())) == 1
    print("%-20s" % f + "".join("%13.3fs" % m for m in meds) + "   %+.1f%%" % ((meds[-1]/meds[0]-1)*100) + ("" if same else "  OUTPUT DIFFERS"))
