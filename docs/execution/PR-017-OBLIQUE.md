# PR-017 follow-up · oblique instance bounds

The December 21 portfolio sweep covers one CPU regression for the merged
[import contract](../GLTF_IMPORT.md). Branch `sweep/dec21-omniweft` starts
at `afe4f40`. The draft records its head, run evidence and review state.

The native test and example pair an existing generated triangle with a
non-axis-aligned rotation. Its independent formula is
`(6 + 0.56x - 1.92y, 1 + 0.96x + 0.28y, 0)`. Only real vertices count.
An invalid transform must preserve the catalog before an equivalent rotation
can succeed. The retry has distinct GLB bytes and retains its own identity.

Run `cmake --preset linux-headless`, `cmake --build --preset linux-headless`
and `ctest --preset linux-headless`. The suite includes the seed-7 example.
No API, asset format, dependencies, renderer or license changes. No shared
ledger edits or remaining implementation work outside this branch. Review
the computed extrema and hosted results independently before merge. Physical
GPU qualification is outside this CPU contract. No merge is recorded here.

The first hosted evidence step caught the old exact native count. The
expanded suite reports 4,119 assertions, including 29 from this regression.
The local import CTest now passes the native executable to the evidence
checker and requires the same count as CI. Earlier retained evidence still
describes its original revision.
