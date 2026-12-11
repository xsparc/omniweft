// SPDX-License-Identifier: Apache-2.0
#include "mesh_edit_example.hpp"
#include "mesh_edit_fixture.hpp"
#include "omniweft/mesh_edit.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string_view>

namespace {
using namespace ow::gltf;
using Json = nlohmann::json;
void require(bool value) { if (!value) throw std::runtime_error("MESH_EDIT_FIXTURE_FAILED"); }
Json box(const Bounds& value) { return {{"minimum", value.minimum}, {"maximum", value.maximum}}; }
Json snapshot(const EditedScene& value) {
  Json meshes = Json::array(), nodes = Json::array();
  for (const auto& mesh : value.scene.meshes) {
    Json primitives = Json::array();
    for (const auto& p : mesh.primitives) primitives.push_back({{"positions", p.positions},
      {"indices", p.indices}, {"bounds", box(p.bounds)}, {"material", p.material ? Json(*p.material) : Json(nullptr)}});
    meshes.push_back(primitives);
  }
  for (const auto& node : value.scene.nodes) nodes.push_back({{"mesh", node.mesh ? Json(*node.mesh) : Json(nullptr)},
    {"children", node.children}, {"world_matrix", node.world_matrix},
    {"world_bounds", node.world_bounds ? box(*node.world_bounds) : Json(nullptr)}});
  return {{"revision", value.revision}, {"topology_revision", value.topology_revision},
    {"source_asset", value.scene.source_asset.id}, {"source_hash", value.scene.source_asset.manifest.content_hash},
    {"roots", value.scene.roots}, {"meshes", meshes}, {"nodes", nodes}, {"world_bounds", box(value.scene.world_bounds)}};
}
Json receipt(const EditReceipt& value) {
  return {{"committed", value.committed}, {"revision", value.revision}, {"code", value.code}};
}
void write(const std::filesystem::path& path, const ow::assets::Bytes& bytes) {
  std::ofstream stream(path, std::ios::binary); stream.exceptions(std::ios::badbit | std::ios::failbit);
  stream.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size())); stream.close();
}
}

int run_mesh_edit_example(int argc, char* argv[]) { try {
  bool example=false, headless=false, seed=false, verify=false, output=false;
  std::filesystem::path directory;
  for (int i=1; i<argc; ++i) {
    const std::string_view arg(argv[i]);
    const auto value = [&]() -> std::string_view { require(i+1<argc); return argv[++i]; };
    if (arg=="--example" && !example) { example=true; require(value()=="meshes.deform"); }
    else if (arg=="--headless" && !headless) headless=true;
    else if (arg=="--seed" && !seed) { seed=true; require(value()=="7"); }
    else if (arg=="--verify" && !verify) verify=true;
    else if (arg=="--output" && !output) { output=true; directory=value(); }
    else require(false);
  }
  require(example && headless && seed && output && !directory.empty());
  require(!std::filesystem::exists(directory));
  require(std::filesystem::create_directories(directory));
  const auto bytes = ow::examples::mesh_edit_fixture();
  write(directory/"input.glb", bytes);
  MeshEditor editor(bytes, "generated:mesh-edit/triangle", "Apache-2.0");
  const auto before = editor.snapshot();
  EditVertices command{before.scene.source_asset.id, 0, 1, {{0,0,0,{-2,0,3}}, {0,0,2,{0,4,0}}}};
  const auto accepted = editor.apply(command); require(accepted.committed);
  const auto after = editor.snapshot();
  auto expected = before;
  expected.revision = 1;
  expected.scene.meshes[0].primitives[0].positions = {{-2,0,3},{1,0,0},{0,4,0}};
  expected.scene.meshes[0].primitives[0].bounds = {{-2,0,0},{1,4,3}};
  expected.scene.nodes[1].world_bounds = Bounds{{4,-3,0},{10,1,3}};
  expected.scene.nodes[2].world_bounds = Bounds{{98,0,0},{101,4,3}};
  expected.scene.world_bounds = {{4,-3,0},{10,1,3}};
  if (verify) require(after == expected && accepted.revision == 1 && accepted.code.empty());
  Json rejected = Json::array();
  const auto reject = [&](const EditVertices& bad, const char* code) {
    const auto result = editor.apply(bad);
    require(!result.committed && result.code==code && editor.snapshot()==after);
    rejected.push_back({{"receipt", receipt(result)}, {"snapshot", snapshot(editor.snapshot())}});
  };
  reject(command, "REVISION_CONFLICT"); command.expected_revision=1;
  auto bad=command; bad.topology_revision=2; reject(bad, "TOPOLOGY_CONFLICT");
  bad=command; bad.edits[1].vertex=3; reject(bad, "INVALID_ELEMENT");
  bad=command; bad.edits[1].position[0]=std::numeric_limits<double>::quiet_NaN(); reject(bad, "NONFINITE_VALUE");
  bad=command; bad.edits.push_back(bad.edits.front()); reject(bad, "DUPLICATE_ELEMENT");
  command.edits={{0,0,0,{-1,0,0}}};
  const auto recovered=editor.apply(command); require(recovered.committed);
  expected.revision = 2;
  expected.scene.meshes[0].primitives[0].positions[0] = {-1,0,0};
  expected.scene.meshes[0].primitives[0].bounds = {{-1,0,0},{1,4,0}};
  expected.scene.nodes[1].world_bounds = Bounds{{4,-3,0},{8,1,0}};
  expected.scene.nodes[2].world_bounds = Bounds{{99,0,0},{101,4,0}};
  expected.scene.world_bounds = {{4,-3,0},{8,1,0}};
  if (verify) require(editor.snapshot() == expected && recovered.revision == 2 && recovered.code.empty());
  const Json result={{"schema_version",1}, {"example","meshes.deform"}, {"seed",7}, {"verified",verify},
    {"before",snapshot(before)}, {"accepted",receipt(accepted)}, {"after",snapshot(after)},
    {"rejected",rejected}, {"recovered",receipt(recovered)}, {"final",snapshot(editor.snapshot())}};
  const auto text=result.dump(2)+'\n'; write(directory/"result.json", {text.begin(), text.end()});
  std::cout << "meshes.deform passed\n"; return 0;
} catch (...) { std::cerr << "meshes.deform failed\n"; return 1; } }
