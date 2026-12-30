// SPDX-License-Identifier: Apache-2.0
#include "omniweft/mesh_edit.hpp"
#include "../src/mesh_edit_fixture.hpp"
#include <algorithm>
#include <array>
#include <iostream>
#include <limits>

namespace {
using namespace ow::gltf;
void check(bool value, const char* label) { if (!value) throw std::runtime_error(label); }
// Both primitives use the same original POSITION accessor. They must remain
// independently addressable in every ordering of one atomic command.
void permutation_recovery() {
  const auto bytes = ow::examples::mesh_edit_fixture();
  MeshEditor editor(bytes, "generated:mesh-edit/permutations", "Apache-2.0");
  const auto initial = editor.snapshot();
  const std::array<VertexEdit, 6> edits{{
    {0,0,0,{-3,1,2}}, {0,0,1,{1,-1,0}}, {0,0,2,{0,4,1}},
    {0,1,0,{2,2,-3}}, {0,1,1,{5,0,0}}, {0,1,2,{0,0,1}}
  }};
  auto target = initial;
  auto& primitives = target.scene.meshes[0].primitives;
  primitives[0].positions = {{-3,1,2},{1,-1,0},{0,4,1}};
  primitives[1].positions = {{2,2,-3},{5,0,0},{0,0,1}};
  primitives[0].bounds = {{-3,-1,0},{1,4,2}};
  primitives[1].bounds = {{0,0,-3},{5,2,1}};
  target.scene.nodes[1].world_bounds = Bounds{{-4,-3,-3},{12,2,2}};
  target.scene.nodes[2].world_bounds = Bounds{{97,-1,-3},{105,4,2}};
  target.scene.world_bounds = {{-4,-3,-3},{12,2,2}};
  std::array<unsigned, 6> order{0,1,2,3,4,5};
  auto restored = initial;
  unsigned count = 0;
  do {
    EditVertices batch{initial.scene.source_asset.id, restored.revision, 1, {}};
    for (auto index : order) batch.edits.push_back(edits[index]);
    auto invalid = batch;
    invalid.edits[order.front()] = invalid.edits[(order.front() + 1U) % order.size()];
    const auto rejected = editor.apply(invalid);
    check(!rejected.committed && rejected.code == "DUPLICATE_ELEMENT"
          && rejected.revision == restored.revision && editor.snapshot() == restored,
          "duplicate across primitive batch rolls back");
    target.revision = restored.revision + 1;
    const auto applied = editor.apply(batch);
    check(applied.committed && applied.revision == target.revision
          && editor.snapshot() == target, "permutation preserves exact instance geometry");
    const auto stale = editor.apply(batch);
    check(!stale.committed && stale.code == "REVISION_CONFLICT"
          && stale.revision == target.revision && editor.snapshot() == target, "stale retry");
    std::reverse(batch.edits.begin(), batch.edits.end());
    for (auto& edit : batch.edits)
      edit.position = initial.scene.meshes[0].primitives[edit.primitive].positions[edit.vertex];
    batch.expected_revision = target.revision;
    restored.revision = target.revision + 1;
    const auto undone = editor.apply(batch);
    check(undone.committed && undone.revision == restored.revision
          && editor.snapshot() == restored, "reverse batch restores all geometry");
    ++count;
  } while (std::next_permutation(order.begin(), order.end()));
  check(count == 720 && restored.revision == 1440, "all permutations exercised");
}

void run() {
  permutation_recovery();
  const auto bytes = ow::examples::mesh_edit_fixture(), original = bytes;
  MeshEditor editor(bytes, "generated:mesh-edit/triangle", "Apache-2.0");
  const auto before = editor.snapshot();
  EditVertices command{before.scene.source_asset.id, 0, 1, {{0,0,0,{-2,0,3}}, {0,0,2,{0,4,0}}}};
  const auto accepted = editor.apply(command);
  check(accepted.committed && accepted.revision == 1 && accepted.code.empty(), "accepted once");
  const auto after = editor.snapshot();
  check(after.topology_revision == 1 && bytes == original, "source and topology unchanged");
  check(after.scene.meshes[0].primitives[0].positions == std::vector<Vec3>{{-2,0,3},{1,0,0},{0,4,0}}, "positions");
  check(after.scene.meshes[0].primitives[0].bounds == Bounds{{-2,0,0},{1,4,3}}, "local bounds");
  check(after.scene.nodes[1].world_bounds == Bounds{{4,-3,0},{10,1,3}}, "selected instance bounds");
  check(after.scene.nodes[2].world_bounds == Bounds{{98,0,0},{101,4,3}}, "unselected instance bounds");
  check(after.scene.world_bounds == Bounds{{4,-3,0},{10,1,3}}, "selected scene bounds");
  auto expected = before;
  expected.revision = 1;
  expected.scene.meshes[0].primitives[0].positions = {{-2,0,3},{1,0,0},{0,4,0}};
  expected.scene.meshes[0].primitives[0].bounds = {{-2,0,0},{1,4,3}};
  expected.scene.nodes[1].world_bounds = Bounds{{4,-3,0},{10,1,3}};
  expected.scene.nodes[2].world_bounds = Bounds{{98,0,0},{101,4,3}};
  expected.scene.world_bounds = {{4,-3,0},{10,1,3}};
  check(after == expected, "all untargeted data unchanged");
  const auto reject = [&](EditVertices bad, const char* code) {
    const auto old = editor.snapshot(); const auto result = editor.apply(bad);
    check(!result.committed && result.code == code && result.revision == old.revision, "rejection receipt");
    check(editor.snapshot() == old, "atomic rejection");
  };
  reject(command, "REVISION_CONFLICT");
  command.expected_revision = 1;
  auto bad = command; bad.source_asset = "wrong"; reject(bad, "ASSET_CONFLICT");
  bad = command; bad.topology_revision = 2; reject(bad, "TOPOLOGY_CONFLICT");
  for (unsigned dimension = 0; dimension < 3; ++dimension) {
    bad = command;
    if (dimension == 0) bad.edits[1].mesh = 1;
    if (dimension == 1) bad.edits[1].primitive = 2;
    if (dimension == 2) bad.edits[1].vertex = 3;
    reject(bad, "INVALID_ELEMENT");
  }
  for (double value : {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()}) {
    bad = command; bad.edits[1].position[1] = value; reject(bad, "NONFINITE_VALUE");
  }
  bad = command; bad.edits[1].position[1] = 1000001; reject(bad, "POSITION_OUT_OF_RANGE");
  bad = command; bad.edits.push_back(bad.edits.front()); reject(bad, "DUPLICATE_ELEMENT");
  bad = command; bad.edits.clear(); reject(bad, "BUDGET_EXCEEDED");
  bad = command; bad.edits.resize(257); reject(bad, "BUDGET_EXCEEDED");
  auto detached = editor.snapshot(); detached.scene.meshes.clear();
  check(editor.snapshot() == after, "detached snapshots");
  command.edits = {{0,0,0,{-1,0,0}}};
  check(editor.apply(command).committed, "recovery succeeds");
  check(editor.snapshot().scene.world_bounds == Bounds{{4,-3,0},{8,1,0}}, "bounds shrink after recovery");
  command.expected_revision = 2;
  check(editor.apply(command).revision == 3, "equal-value command advances once");
  check(before.scene.meshes[0].primitives[0].positions[0] == Vec3{-1,0,0}, "prior snapshot preserved");
  try { MeshEditor invalid({}, "generated:test", "Apache-2.0"); check(false, "invalid construction accepted"); }
  catch (const ow::assets::Failure&) {}
  try { MeshEditor oversized(ow::assets::Bytes(65537), "generated:test", "Apache-2.0"); check(false, "oversized construction accepted"); }
  catch (const ow::assets::Failure& error) { check(std::string_view(error.code()) == "BUDGET_EXCEEDED", "constructor cap"); }
  MeshEditor scaled(ow::examples::mesh_edit_fixture(true), "generated:high-scale", "Apache-2.0");
  const auto scaled_before = scaled.snapshot();
  EditVertices overflow{scaled_before.scene.source_asset.id, 0, 1, {{0,0,0,{-2,0,0}}, {0,0,1,{1000000,0,0}}}};
  const auto failed = scaled.apply(overflow);
  check(!failed.committed && failed.code == "INVALID_TRANSFORM" && failed.revision == 0, "derived-bound rejection");
  check(scaled.snapshot() == scaled_before, "rollback after staging and derived work");
  overflow.edits[1].position = {2,0,0};
  check(scaled.apply(overflow).committed, "derived-bound recovery");
  check(scaled.snapshot().scene.world_bounds == Bounds{{-2e9,0,0},{2e9,2,0}}, "recovered scaled bounds");
}
}
int main() { try { run(); std::cout << "mesh edit tests passed\n"; return 0; }
catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; } }
