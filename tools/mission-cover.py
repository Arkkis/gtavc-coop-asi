#!/usr/bin/env python3
"""tools/mission-cover.py <scenario>... -- which mission scenarios the suite keeps: the fewest (by run time) whose passing runs together
run every script command that has a co-op rule (an OP_ name the plugin's code uses: vc/, shared/vc/, core/shared/), the mission_fail_*
and mission_select mechanic scenarios always. Reads the host logs of a traced run:
  ASI_HENV=COOP_SCRIPTTRACE=1 core/tools/asi-scn.sh -j 4 <every mission scenario, tools/missions/spare/*.sh too>
then prints the kept ones, and per command the kept scenarios that run it ('-': no passing mission runs it). The rest belong in
tools/missions/spare/ (throw-away: core/tools/asi-scn.sh tools/missions/spare/<file>.sh); a scenario a SYNC-VC.md item names stays."""
import collections, glob, os, re, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
scn = os.path.join(root, "gameasivc", "scn")

def rule_ops():
	"""opcode -> name, for each OP_ name the co-op code uses"""
	op = {m.group(1): int(m.group(2), 16) for m in re.finditer(r"(OP_\w+)\s*=\s*0x([0-9A-Fa-f]+)", open(os.path.join(root, "vc", "engine", "opcodes.h")).read())}
	used = set()
	for f in glob.glob(os.path.join(root, "vc", "*")) + glob.glob(os.path.join(root, "shared", "vc", "*")) + glob.glob(os.path.join(root, "core", "shared", "*")):
		if os.path.isfile(f) and "opcodes" not in f and "cooptest" not in f: used |= set(re.findall(r"\bOP_[A-Z0-9_]+\b", open(f, errors="ignore").read()))
	return {op[n]: n for n in used if n in op}

def median_secs():
	t = collections.defaultdict(list)
	for l in open(os.path.join(scn, "times.tsv")):
		p = l.rstrip("\n").split("\t")
		try: t[p[1]].append(float(p[2]))
		except (IndexError, ValueError): pass
	return {n: sorted(v)[len(v) // 2] for n, v in t.items()}

def main(names):
	rule = rule_ops()
	secs = median_secs()
	pat = re.compile(rb"\[COOP\] script \S+ +ip \d+ op ([0-9A-F]{3}) ")
	ops, passed = {}, []
	for n in names:
		out, log = os.path.join(scn, n + ".out"), os.path.join(scn, n + ".host.log")
		if not os.path.exists(out) or not os.path.exists(log): continue
		if open(out).read().strip().split("\n")[-1].split()[0] != "PASS": continue
		ops[n] = {int(m.group(1), 16) for m in pat.finditer(open(log, "rb").read())} & set(rule)
		if ops[n]: passed.append(n)
	if not passed: sys.exit("no passing traced run (ASI_HENV=COOP_SCRIPTTRACE=1)")
	keep = [n for n in passed if re.match(r"mission_(fail_|select$)", n)]
	need = set().union(*ops.values()) - set().union(set(), *(ops[n] for n in keep))
	while need:
		best = max(passed, key=lambda n: (len(ops[n] & need) / secs.get(n, 300), len(ops[n] & need)))
		keep.append(best)
		need -= ops[best]
	print("keep %d of %d passing (%d s of %d s): %s" % (len(keep), len(passed), sum(secs.get(n, 300) for n in keep), sum(secs.get(n, 300) for n in passed), " ".join(keep)))
	print("not passing or not traced:", " ".join(n for n in names if n not in passed) or "-")
	for o in sorted(rule):
		print("%03X\t%s\t%s" % (o, rule[o], " ".join(n for n in keep if o in ops[n]) or "-"))

if __name__ == "__main__":
	if len(sys.argv) < 2: sys.exit(__doc__)
	main(sys.argv[1:])
