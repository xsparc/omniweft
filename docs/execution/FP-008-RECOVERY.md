# FP-008 collection recovery follow-up

## Plan and acceptance

Extend the merged PR-016 and FP-008 native tests on
`steward/dec13-retention-recovery`. Derive removals from two independent
three-bit masks. A shared blob survives either of its manifests being
rooted. Exercise stale rejection after the history command even for empty
roots. Check both the repeated no-op and same-Catalog reimport by complete
snapshot and canonical export. No mutation implementation, permission, API,
save format, dependency or runtime defaults change.

## Handoff

The native fixture and Python evidence oracle count 64 groups of 20 checks
plus one completeness assertion. The pre-existing allocation-dependent
range retains its original width. Review the exact revision and command
results in the draft. Run CTest, planning and mutation checks on the final
revision before integration. Hardware and physical persistence are outside
this in-memory test. Revert the fixture and oracle together to roll back.
Status remains pending independent review and integration.
