# Omniweft

**An open-source, AI-centric world and game engine for Windows and Linux, with programmable control of objects, physics, meshes, voxels, and pixels.**

Omniweft treats a virtual world as structured data that people, game systems, and AI agents can inspect and change through the same interfaces. AI can compose a scene, sculpt terrain, modify geometry, paint textures, apply physical actions, and inspect the result. The engine validates and schedules those changes while simulation and rendering continue.

**Status: headless bootstrap, typed objects, Vulkan presentation, authenticated Python SDK and fixed-step scripted provider merged (PR-001 through PR-006).** The native runner provides a C++20 start/step/stop example and structural command validation with round-trip serialization. PR-003 adds bounded, synchronous create/transform/delete transactions, detached snapshots and complete rollback for in-memory root objects. Its Windows/Linux checks and actual merge are recorded in [the object execution handoff](docs/execution/PR-003-HANDOFF.md). PR-004 adds optional SDL3/Vulkan presentation with verified Windows hardware evidence and passing hosted Windows/Linux builds. PR-005 adds a native authenticated loopback host and separate typed Python SDK; its runtime-expiry correction, independent review and Windows/Linux checks passed. Its maintainer squash merge and all six post-merge checks are verified in [the SDK handoff](docs/execution/PR-005-HANDOFF.md). PR-006 adds a fixed 60 Hz owner and separate scripted provider through the public SDK, with independently verified Windows GPU presentation and passing Windows/Linux checks; its [handoff](docs/execution/PR-006-HANDOFF.md) records the actual merge. Physics and performance targets below remain planned; bounded native persistence is described below. See the runnable [bootstrap](examples/platform-bootstrap.md), [protocol](examples/protocol-reject_invalid.md) and [atomic object](examples/objects-atomic.md) examples.

PR-007 scoped capabilities and resource budgets are merged in [PR #11](https://github.com/xsparc/omniweft/pull/11), with the post-merge Windows SDK compatibility correction merged and verified in [PR #12](docs/execution/PR-007-COMPATIBILITY-HANDOFF.md). See [policy.denied_edits](examples/policy-denied_edits.md) and its [handoff](docs/execution/PR-007-HANDOFF.md).

PR-008 adds the verified [offline room showcase](examples/showcase-ai_blocks.md), integrated in PR #13 with Windows physical-GPU evidence and passing Windows/Linux hosted checks. See [its handoff](docs/execution/PR-008-HANDOFF.md).

PR-009 is merged with verified Windows/Linux checks for [native hierarchy and reparenting](examples/objects-hierarchy.md); its [handoff](docs/execution/PR-009-HANDOFF.md) records matching merge-tree and post-merge verification. Remote SDK hierarchy remains unsupported.

PR-010 adds merged, verified [native tag/AABB queries](examples/observe-semantic_query.md). Its [handoff](docs/execution/PR-010-HANDOFF.md) records verification and delivery status; remote SDK query support remains deferred.

PR-011 adds [concurrent proposals and retained retries](examples/agents-contention.md) merged with verified Windows/Linux checks through an explicit opt-in policy profile. See [its handoff](docs/execution/PR-011-HANDOFF.md).

## Start here

PR-019 adds [versioned native mesh deformation](examples/meshes-deform.md) in the
current draft: atomic selected-vertex edits, unchanged topology/source provenance,
recomputed instance bounds and independent geometry checks. It is not merged;
see the [handoff](docs/execution/PR-019-HANDOFF.md) for scope and verification.

| Document | Purpose |
| --- | --- |
| [Project brief](docs/PROJECT_BRIEF.md) | Product vision, scope, users, first release, success criteria |
| [Architecture](docs/ARCHITECTURE.md) | Runtime modules, data flow, stack and platform decisions |
| [World model](docs/WORLD_MODEL.md) | Objects, meshes, voxels, pixels, persistence and identity |
| [AI control protocol](docs/AI_CONTROL_PROTOCOL.md) | Observation, transactions, capabilities, concurrency and recovery |
| [Simulation and rendering](docs/SIMULATION_AND_RENDERING.md) | Physics, graphics, collision synchronization and frame budgets |
| [Editor and workflows](docs/EDITOR_AND_WORKFLOWS.md) | Human/AI interaction and an integrated demonstration |
| [Roadmap](docs/ROADMAP.md) | Dependency-ordered implementation PRs and release gates |
| [Ten feature proposals](docs/FEATURE_PROPOSALS.md) | Adopted bounded first slices and verification criteria |
| [Ten more feature proposals](docs/FEATURE_PROPOSALS_2.md) | Additional scene tools, interactive behavior and geometry ideas |
| [Ten further feature proposals](docs/FEATURE_PROPOSALS_3.md) | Additional geometry, animation and scene text ideas |
| [Fourth feature proposal batch](docs/FEATURE_PROPOSALS_4.md) | Procedural content, animation, audio and gameplay tools |
| [Examples](examples/README.md) | Feature-by-feature verification contracts |
| [Validation](docs/VALIDATION.md) | Windows/Linux CI, GPU evidence, replay and performance methodology |
| [Autonomous development](docs/AUTONOMOUS_DEVELOPMENT.md) | One-slice PR workflow, review and durable handoff |
| [Open source and licensing](docs/OPEN_SOURCE.md) | Apache-2.0 recommendation, governance and dependency policy |
| [Repository setup](docs/REPOSITORY_SETUP.md) | GitHub configuration and remaining implementation setup |
| [Decisions](docs/adr/README.md) | Architectural choices and reconsideration triggers |
| [Risks](docs/RISKS.md) | Feasibility boundaries and research work |
| [Sources](docs/SOURCES.md) | Primary sources informing the design |

## What “AI control” means

- **Objects:** create, query, move, compose and delete versioned entities and components.
- **Physics:** apply forces, impulses, constraints and approved parameter changes through a conventional solver.
- **Meshes:** edit bounded vertex/attribute selections and, later, topology with explicit revision changes.
- **Voxels:** query, fill, carve and paint sparse regions without creating a rigid body for every cell.
- **Pixels:** address exact texture texels; inspect view pixels; control approved compute and compositing operations.
- **World building:** convert a goal into a previewable, budgeted plan and a sequence of validated changes.

Pixel control means defined image coordinates and programmable bulk operations. A screen pixel belongs to a particular view and frame; it is not a permanent world entity. The design does not require one model call per pixel or put a language model inside the frame loop.

## First usable target

A local sandbox on Windows 11 x64 and Ubuntu 24.04 x64: a minimal editor, rigid bodies, basic physically based materials, editable static voxel terrain, mesh deformation, texture painting, a Python agent interface, and save/replay. All core examples work offline with a scripted AI provider. Cloud providers and downloadable models are optional.

Proposed stack: **C++20, CMake, SDL3, Vulkan 1.3, Jolt Physics and an out-of-process Python SDK**. PR-001 pins the toolchain and actual dependencies of the headless bootstrap. PR-004 pins optional SDL3/Vulkan-Headers sources and notices; Jolt remains deferred until its integration slice. See the [stack decision](docs/adr/0001-runtime-stack.md).

## Build and validate

Build the native shell using the platform-specific instructions in [platform.bootstrap](examples/platform-bootstrap.md). It requires the pinned tools in `toolchains/bootstrap.json`; the executable itself needs no GPU, Python interpreter, provider key or network.

For the optional renderer, use the build and independent verification commands in [render.world_cube](examples/render-world_cube.md); current limitations and evidence are recorded in [its handoff](docs/execution/PR-004-HANDOFF.md).

Planning validation separately requires Python 3.11 or newer and no third-party Python packages:

```sh
python tools/validate_plan.py
```

This checks local Markdown links, required repository files, the roadmap dependency graph, and example coverage. It does not build or validate an engine. Future build/run commands in the planning documents are explicitly marked as proposed.

For the authenticated local SDK candidate, see [sdk.move_cube](examples/sdk-move_cube.md), [SDK usage](sdk/python/README.md) and [its execution handoff](docs/execution/PR-005-HANDOFF.md).

## Contribute

Read [CONTRIBUTING.md](CONTRIBUTING.md), [AGENTS.md](AGENTS.md), and the [Code of Conduct](CODE_OF_CONDUCT.md). Start from an eligible item in the [roadmap](docs/ROADMAP.md). Each core feature ships with its corresponding runnable example, assertions, failure cases, and evidence in the same PR.

The project uses the [Apache License 2.0](LICENSE). First-party examples and documentation use the same license unless explicitly marked otherwise. Models, datasets and third-party assets retain their own licenses. See [THIRD_PARTY.md](THIRD_PARTY.md).

PR-012 merged with verified Windows/Linux post-merge checks for bounded native [authoring undo and redo](examples/world-undo_chain.md); integration and delivery checks are tracked in [its handoff](docs/execution/PR-012-HANDOFF.md).

PR-013 adds opt-in native [recorded command replay](examples/world-replay.md), merged with verified Windows/Linux post-merge checks. See [its handoff](docs/execution/PR-013-HANDOFF.md) for measured validation and scope.

PR-014 adds bounded native [crash-safe persistence and recovery](examples/world-crash_recovery.md), merged with verified Windows/Linux post-merge checks. See [its handoff](docs/execution/PR-014-HANDOFF.md) for measured validation and limits.

PR-015 merged bounded [provider lifecycle and cancellation](examples/agents-worker_failure.md) through an opt-in SDK supervisor, with verified Windows/Linux post-merge evidence. Its merged, verified [bounded follow-up](docs/execution/PR-015-RESTART-HANDOFF.md) corrects the outcome reported when restart first observes an expired ready proposal.

PR-016 merged in [PR #23](https://github.com/xsparc/omniweft/pull/23) with verified Windows/Linux post-merge evidence for a bounded native [asset Catalog and bundle round-trip](examples/assets-roundtrip.md). See [its handoff](docs/execution/PR-016-HANDOFF.md) for actual validation status; external World asset attachment remains deferred.

PR-017 merged in [PR #24](https://github.com/xsparc/omniweft/pull/24) with verified Windows/Linux post-merge evidence for bounded native [GLB mesh import](examples/meshes-import_gltf.md). Its [handoff](docs/execution/PR-017-HANDOFF.md) records actual implementation and validation status.

All forty feature proposals are [adopted for incremental implementation](docs/execution/FEATURE-IMPLEMENTATION.md). The first selected slice, FP-008, adds a native [asset retention inspector](examples/assets-explain_retention.md); its [handoff](docs/execution/FP-008-HANDOFF.md) records actual build, verification and integration status. Authorization alone does not establish a working feature.
