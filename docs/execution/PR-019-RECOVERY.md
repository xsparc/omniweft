# PR-019 cross-primitive recovery

## Slice plan

The merged vertex editor accepts multiple primitive addresses in one batch.
Test order independence and recovery when two primitives share source
accessors. Exercise all 720 permutations of six addresses. Check an explicit
reference scene, reject a duplicate wherever it appears, retry at the same
revision and restore all original positions in reverse order. A stale retry
must preserve the committed snapshot. This covers the single-owner CPU
contract in ADR-0002 and ADR-0003. No engine, save, SDK or API changes.

## Handoff

Run the headless build and `ctest --test-dir <build> -R mesh --output-on-failure`.
The existing `meshes.deform` example and its independent geometry oracle
remain the integration lane. The new native regression has its own literal
expected bounds for both instances. Complete review and check the draft's
verification record before merging. Revert this test and guide together
to roll back. This exercise does not require rendering or physical collision.

## Verification record

The Windows build passed 54 CTests, including all six mesh tests. The planning
validator covered 39 items. Governance ran 37 tests with one platform skip,
and all seven mutation and failure checks passed. Independent source review
confirmed both transforms, the 720 orderings and 1,440 accepted revisions.
The README and example now link the earlier merged PR. Hosted checks and
maintainer review are recorded separately in the draft.
