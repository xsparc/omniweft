// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "omniweft/gltf.hpp"

namespace ow::gltf {
struct VertexEdit {
  std::uint32_t mesh = 0, primitive = 0, vertex = 0;
  Vec3 position{};
};
struct EditVertices {
  assets::AssetId source_asset;
  std::uint64_t expected_revision = 0, topology_revision = 1;
  std::vector<VertexEdit> edits;
};
struct EditReceipt {
  bool committed = false;
  std::uint64_t revision = 0;
  std::string code;
};
struct EditedScene {
  std::uint64_t revision = 0, topology_revision = 1;
  Scene scene;
  bool operator==(const EditedScene&) const = default;
};

// Single-owner, volatile native editor. Construction revalidates original GLB
// bytes through the profile-1 importer; failure throws assets::Failure.
// Ordinary construction/snapshot allocation failure may throw std::bad_alloc.
// Commands and revisions are scoped to this live editor, not remote authority.
// Snapshots are detached. source_asset identifies original provenance only.
// 1..256 unique addresses per command; finite positions within +/-1e6 metres.
// Topology stays at revision 1. Every accepted command advances content once.
// Rejection leaves all state unchanged, including bounds and both revisions.
class MeshEditor final {
 public:
  MeshEditor(const assets::Bytes& glb, std::string source, std::string license);
  MeshEditor(const MeshEditor&) = delete;
  MeshEditor& operator=(const MeshEditor&) = delete;
  EditedScene snapshot() const;
  EditReceipt apply(const EditVertices&);
 private:
  EditedScene state_;
};
} // namespace ow::gltf
