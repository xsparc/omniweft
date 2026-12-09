# PR-019: atomic vertex deformation

The 9 December 2026 portfolio mandate adopts this dependency-ready slice from
the existing roadmap. PR-017 is merged. Branch `feat/versioned-mesh-edits` starts
at `84e678f1593e40dd0d44ee0e73a64b3438b3aa5f`.

Implement one native, single-owner editor initialized through the bounded GLB
importer. Typed commands replace up to 256 explicitly addressed positions.
Source asset identity, expected edit revision and topology revision bind each
command. Reject the entire batch on stale references, duplicate addresses,
invalid indices, nonfinite coordinates or transformed-bound overflow. Stage a
detached scene and publish it only after all derived bounds succeed. Returned
snapshots are copies; source GLB/catalog data and earlier snapshots stay intact.

Topology and indices never change. Revision 1 identifies the initial topology;
successful edits advance the content revision once, including equal-value edits.
The original asset identity denotes provenance, not a hash of edited geometry.
This volatile native API does not introduce a persistent format, remote SDK
authority, renderer/collider publication, undo or topology editing. Those remain
separate roadmap items. Caller serialization is required.

The `meshes.deform` example imports a generated triangle, deforms it, exercises
stale/invalid batches and recovers. A separate Python oracle checks literal
positions, untouched fields and local/transformed bounds from its JSON output.
Native tests add multi-instance/selection cases and detached-state regressions.
Windows/Linux CPU lanes are required; GPU is not applicable. Run strict native
build/CTest, planning/provenance/public-source checks and oracle corruption tests.
Obtain independent source/evidence review before final handoff. No new dependency
or third-party asset is needed; generated fixtures use Apache-2.0. Revert the PR
to roll back; there is no saved-data migration.
