// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "omniweft/gltf.hpp"
#include <nlohmann/json.hpp>
#include <bit>

namespace ow::examples {
// Locally generated indexed triangles. No external asset or provider input.
inline assets::Bytes mesh_edit_fixture(bool high_scale = false) {
  using Json = nlohmann::json;
  const Json primitive = {{"attributes", {{"POSITION", 0}}}, {"indices", 1}};
  Json doc = {{"asset", {{"version", "2.0"}}},
    {"buffers", Json::array({{{"byteLength", 42}}})},
    {"bufferViews", Json::array({{{"buffer", 0}, {"byteLength", 36}},
      {{"buffer", 0}, {"byteOffset", 36}, {"byteLength", 6}}})},
    {"accessors", Json::array({{{"bufferView", 0}, {"componentType", 5126}, {"count", 3}, {"type", "VEC3"},
      {"min", {-1,0,0}}, {"max", {1,2,0}}},
      {{"bufferView", 1}, {"componentType", 5123}, {"count", 3}, {"type", "SCALAR"}}})},
    {"meshes", Json::array({{{"primitives", Json::array({primitive, primitive})}}})},
    {"nodes", Json::array({{{"translation", {4,1,0}}, {"scale", {2,1,1}}, {"children", {1}}},
      {{"mesh", 0}, {"translation", {1,0,0}}, {"rotation", {0,0,1,0}}},
      {{"mesh", 0}, {"translation", {100,0,0}}}})},
    {"scenes", Json::array({{{"nodes", {0}}}})}, {"scene", 0}};
  if (high_scale) doc["nodes"] = Json::array({
    {{"scale", {1000,1,1}}, {"children", {1}}},
    {{"scale", {1000,1,1}}, {"children", {2}}},
    {{"scale", {1000,1,1}}, {"mesh", 0}}});
  const auto u32 = [](assets::Bytes& bytes, std::uint32_t value) {
    for (unsigned i = 0; i < 4; ++i) bytes.push_back(static_cast<std::uint8_t>(value >> (8*i)));
  };
  assets::Bytes bin;
  for (float v : {-1.F,0.F,0.F,1.F,0.F,0.F,0.F,2.F,0.F}) u32(bin, std::bit_cast<std::uint32_t>(v));
  for (const auto v : {0,0,1,0,2,0,0,0}) bin.push_back(static_cast<std::uint8_t>(v));
  auto text = doc.dump(); while (text.size() % 4) text += ' ';
  assets::Bytes out;
  u32(out, 0x46546c67); u32(out, 2); u32(out, static_cast<std::uint32_t>(28 + text.size() + bin.size()));
  u32(out, static_cast<std::uint32_t>(text.size())); u32(out, 0x4e4f534a);
  out.insert(out.end(), text.begin(), text.end());
  u32(out, static_cast<std::uint32_t>(bin.size())); u32(out, 0x004e4942);
  out.insert(out.end(), bin.begin(), bin.end()); return out;
}
} // namespace ow::examples
