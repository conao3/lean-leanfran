# CI execution time

One measured opportunity in ci.yml:34, job changes. All times exclude queue wait.
The worker-count fixture at maint/test-run-parallel.sh:35 holds each marker for
0.5 s. Four commands at 2, 1 and 3 workers, then two at JOBS=1, occupy
2 + 4 + 2 + 2 waves. Cutting the hold to 0.1 s removes 4.0 scheduled seconds
per run. This affects every PR and master run of this job.

VM experiment, seconds, original vs shorter hold, paired median saving 4.172326705 s.
Ran bash -c with the script path as $0 and only the count string substituted in
memory. A Linux child subreaper waited for orphans in both arms.

| Original | Shorter | Exit codes |
| ---: | ---: | --- |
|6.339100083|2.127597922|1 / 0|
|6.187104520|2.014777815|0 / 0|
|6.089848776|2.050683759|0 / 1|
|6.174703488|1.962254170|0 / 0|
|6.027939754|1.950023695|0 / 0|

All ten passed the job-count assertions. Both failures were in the later
interruption check (A2). Without the subreaper five more pairs all reached
that check and failed there. The 30 s child is an intentional victim and
stays untouched. For production prefer a bounded marker barrier that releases
each wave when all expected workers arrive. Short sleeps can undercount on
busy hosts. Verify with oversubscription and an intentionally wrong worker
limit before accepting. The measured delta applies to the shorter hold only,
with no guarantee of a pipeline wall-time reduction.

## Workflow inventory

| File | Jobs with timeout / job definitions | Concurrency | Cache or reuse |
| --- | --- | --- | --- |
| ci.yml | 35/35 | PR/ref | Lake, Nix, Zig |
| ci-macos.yml | 1/1 | ref | Lake |
| verify-rust.yml | 1/1 | ref | Nix, Lake, Aeneas |
| publish-dart.yml | 1/1 | yes | no actions/cache |
| publish.yml | 19/19 | yes | no actions/cache |
| release.yml | 10/10 | yes | Lake build artifact, Lake and Nix caches |
| release-binaries.yml | 2/2 | absent | no actions/cache |

No literal --max-jobs 1. Linux skips an exact compiler cache hit when both
executables exist. The separate Nix derivation tests packaging, so dropping
it would lose coverage. No measured seconds assigned to absent caches or
overlapping binary releases. No workflow or action reference changes.
