# meshes.deform

Merged in [PR #33](https://github.com/xsparc/omniweft/pull/33).
Work item: **PR-019 — Versioned mesh vertex edits**. Dependencies: PR-017.
Validation lanes: cpu. See the [plan](../docs/execution/PR-019-PLAN.md) and
[handoff](../docs/execution/PR-019-HANDOFF.md).

Build the normal headless preset, then use a fresh output directory:

```sh
build/linux-headless/omniweft_examples --example meshes.deform --headless --seed 7 --verify --output artifacts/meshes.deform
python tests/mesh_edit_oracle.py --executable build/linux-headless/omniweft_examples --evidence artifacts/mesh-edit
```

On Windows use `build/windows-headless/omniweft_examples.exe`. The example writes
its generated `input.glb` and `result.json`. `--verify` checks literal positive
and recovery geometry/revisions, unchanged fields and atomic rejected batches.
The separate Python oracle independently encodes the source GLB and expected
positions, indices, local bounds, instance bounds, selected-scene bounds and
receipts. It rejects eleven deliberately corrupted outputs. Reusing an output
directory fails without overwriting earlier evidence.

The fixture has two primitives and two mesh instances, one outside the selected
scene. Deform vertices 0 and 2 of primitive 0; primitive 1 and all topology remain
unchanged. Recompute every instance's bounds, but aggregate only selected nodes.
Reject stale content/topology revisions, invalid elements, NaN and duplicate
addresses, then restore vertex 0 through an ordinary valid command. Native tests
also cover oversized inputs, invalid source identity, batch caps, infinities,
coordinate limits, detached snapshots, equal-value edits and transformed-bound
overflow after staging, followed by recovery.

## Native API

`ow::gltf::MeshEditor` constructs from original GLB bytes plus source/license
provenance. Its private state is reachable only through typed `EditVertices`
commands and detached `snapshot()` copies. Each command supplies the original
source asset ID, current content revision and topology revision 1, then 1–256
unique `(mesh, primitive, vertex)` addresses and absolute positions. Coordinates
are finite and within ±1,000,000 metres; transformed points retain the importer's
1e12 bound. An accepted batch advances content revision once. A rejected batch
preserves all geometry, bounds and revisions. Access must be serialized by the
native owner; revision numbers do not grant remote capabilities.

The initial profile contains positions and triangle indices, so there are no
normal/UV arrays to invalidate. Edits preserve indices and permit degenerate
triangles just as import does. Topology changes, normals, renderer/collider
publication, remote SDK endpoints, persistent edited assets and undo are outside
this slice. `source_asset` continues to identify original provenance, never a
content hash of the deformed geometry. There is no save-format migration.

Revert the draft to roll back. Do not mark PR-019 done until required hosted
checks, independent review and maintainer merge are complete.

## Original acceptance contract

Edit a selected vertex set and verify exact intended positions, recomputed bounds and unchanged untargeted data.

Stale topology revision, NaN and out-of-range elements reject the whole edit.

Implement only the named behavior, its public contract, corresponding runnable example and directly required tests/docs. Split the item before execution if it cannot be reviewed as one behavior.

Record exact candidate SHA, commands, environment, seed, assertions, results, artifact hashes and limitations using docs/templates/EVIDENCE.md.

Revert the PR; preserve source fixtures and earlier save data. Any persistent schema change needs a versioned migration and recovery fixture before merge.

## Cross-primitive recovery check

The [native recovery matrix](../docs/execution/PR-019-RECOVERY.md) exercises
all orderings of a six-vertex edit across two primitives sharing the same
source accessor. Run the mesh CTests alongside the example to check atomic
rollback and restoration of both transformed instances.
