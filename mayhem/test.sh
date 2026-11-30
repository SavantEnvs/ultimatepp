#!/usr/bin/env bash
#
# mayhem/test.sh — RUN this repo's OWN functional test suite (already built by mayhem/build.sh).
# exit 0 = pass. EDIT per repo. PATCH-grade oracle: after an agent patches the source, the grader
# rebuilds (build.sh) then runs this. DELETE this file if the repo has no meaningful tests.
#
# IMPORTANT:
#  * Must assert BEHAVIOR/OUTPUT, not just exit status. The oracle has to check asserted values /
#    golden-output diffs / known-answer results — so a PATCH that "fixes" a bug by making the program
#    exit(0) (or any no-op) FAILS here. Running inputs and checking only "exit 0 / didn't crash" is
#    NOT a functional test (it's trivially reward-hackable) — use the project's real assertion suite.
#  * Do NOT build here — mayhem/build.sh already compiled the test suite (with the project's normal
#    flags). This script only RUNS the pre-built tests and reports counts. If the test runner is
#    missing, that's a build.sh bug — fail loudly rather than silently rebuilding.
#  * REQUIRED OUTPUT — a CTRF (https://ctrf.io) summary so Mayhem/the PATCH grader reads the counts:
#      - writes a CTRF JSON report to ${CTRF_REPORT:-$SRC/ctrf-report.json}, and
#      - prints a one-line `CTRF {...}` marker to stdout (same JSON, compact).
#    Only `results.summary` (with tests/passed/failed/pending/skipped/other) is required.
#    Use the emit_ctrf helper below; it computes tests = passed+failed+skipped and sets the exit
#    code (0 iff failed==0). Map your framework's output to passed/failed/skipped.
set -uo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${MAYHEM_JOBS:=$(nproc)}"   # build parallelism; env-overridable, falls back to nproc (use -j"$MAYHEM_JOBS")
cd "$SRC"

# emit_ctrf <tool> <passed> <failed> [skipped] [pending] [other]
# Writes a CTRF report (file + stdout `CTRF {...}` marker) and returns non-zero iff failed>0.
emit_ctrf() {
  local tool="$1" passed="$2" failed="$3" skipped="${4:-0}" pending="${5:-0}" other="${6:-0}"
  local tests=$(( passed + failed + skipped + pending + other ))
  cat > "${CTRF_REPORT:-$SRC/ctrf-report.json}" <<JSON
{
  "results": {
    "tool": { "name": "$tool" },
    "summary": {
      "tests": $tests,
      "passed": $passed,
      "failed": $failed,
      "pending": $pending,
      "skipped": $skipped,
      "other": $other
    }
  }
}
JSON
  printf 'CTRF {"results":{"tool":{"name":"%s"},"summary":{"tests":%d,"passed":%d,"failed":%d,"pending":%d,"skipped":%d,"other":%d}}}\n' \
    "$tool" "$tests" "$passed" "$failed" "$pending" "$skipped" "$other"
  [ "$failed" -eq 0 ]
}

# Upstream's own autotests (autotest/<name>, listed in mayhem/autotests.txt), built by build.sh in
# U++ debug mode so their ASSERTs are live. Each one passes only if it exits 0 AND logs its own final
# "OK" line (e.g. "=========== OK", "Everything is OK.") — an ASSERT failure aborts before that line,
# and a program that does nothing prints nothing.
TESTS="$SRC/out/tests"
[ -d "$TESTS" ] || { echo "missing $TESTS — build.sh did not build the autotests" >&2; emit_ctrf "upp-autotest" 0 1 0; exit 1; }
export HOME="$SRC/out/home"; mkdir -p "$HOME"
work="$(mktemp -d)"
passed=0 failed=0
for t in $(cat "$SRC/mayhem/autotests.txt"); do
  bin="$TESTS/$t"
  if [ ! -x "$bin" ]; then echo "FAIL $t: $bin missing"; failed=$((failed+1)); continue; fi
  log="$work/$t.log"
  (cd "$work" && timeout 300 "$bin" > "$log" 2>&1); rc=$?
  if [ "$rc" -eq 0 ] && grep -Eq '(^=+ OK$|^\*+ OK$|^Everything is OK\.$)' "$log"; then
    echo "PASS $t"; passed=$((passed+1))
  else
    echo "FAIL $t (exit $rc)"; tail -5 "$log"; failed=$((failed+1))
  fi
done
rm -rf "$work"
emit_ctrf "upp-autotest" "$passed" "$failed" 0
