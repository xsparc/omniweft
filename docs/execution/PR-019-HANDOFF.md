# PR-019 handoff

State: in review in [draft PR #33](https://github.com/xsparc/omniweft/pull/33); not merged. Authorized by the 9 December 2026 complete portfolio
sweep and the existing adopted roadmap. Branch `feat/versioned-mesh-edits`, base
`84e678f1593e40dd0d44ee0e73a64b3438b3aa5f`. The associated draft PR records its
current head and hosted checks. PR-017 is integrated; PR-018 materials requires a
separate GPU behavior, while this dependency-ready slice advances native editing.

The [example](../../examples/meshes-deform.md) and
[plan](PR-019-PLAN.md) describe the complete typed edit contract. Core changes are
the private `MeshEditor`, its detached snapshots and atomic staging in the glTF
module. The example, native regressions and independent Python oracle exercise
selected/unselected instances, unchanged data, rejection and recovery. Existing
source GLBs, catalog behavior, remote authority and saved formats are unchanged.

Independent technical review found an input copy before its size guard, missing
post-staging rollback coverage, and insufficient standalone `--verify` assertions.
All three were corrected: pre-copy size rejection, a large inherited-scale
rollback/recovery fixture, and complete literal positive/recovery comparisons.
Technical review does not impersonate a maintainer's GitHub approval.

Local verification passed all 54 CTests in 114.01 seconds, planning validation
for 39 work items, and 37 planning/export tests with one existing symlink skip.
All seven configured protocol/object/SDK/agent/policy mutation and failure gates
passed. The independent oracle also rejects eleven corrupted outputs. A first
SDK mutation attempt omitted newly added, then-untracked files from its isolated
clone; staging the complete source fixed that setup failure without changing a
gate. Current hosted evidence is recorded in the draft PR.
Native compilation uses the pinned CMake/Ninja toolchain and accepted local MSVC
alternate, with warnings as errors. Planning and public-evidence tests remain
the native governance gates; a foreign OpenSteward registry is not invented.
OpenSteward direction evidence is in the dated
[research brief](../research/2026-12-09-mesh-edit.json).

The local CTest launcher initially lost empty inherited Git configuration values
between child processes. Offline verification uses a process-local
`GIT_CONFIG_COUNT=0`; no repository/global Git setting is changed. This workaround
does not apply to push or any other authenticated operation. No GPU evidence is
claimed for this CPU-only API. Hosted Windows/Linux checks and retained manifest
bindings must pass before review is complete. Maintainer review and merge remain
pending; no release or deployment is part of this draft.

The first hosted candidate passed Linux native/renderer and both planning jobs.
Both Windows jobs stopped before compilation because the runner's 14.44 toolset
now reports MSVC 19.44.35230. The exact observed servicing version is added to the
existing reviewed alternates in `toolchains/bootstrap.json`; compiler equality,
strict warnings, CTests and retained-evidence gates remain required. See
[native failure](https://github.com/xsparc/omniweft/actions/runs/48305953782) and
[renderer failure](https://github.com/xsparc/omniweft/actions/runs/48305953924).
Qualification of that alternate requires passing the new candidate's full hosted
jobs. No local compiler installation or global toolchain was changed.
