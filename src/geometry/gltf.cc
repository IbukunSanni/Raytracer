#define CGLTF_IMPLEMENTATION
#include "geometry/gltf.h"

#include <cgltf/cgltf.h>

#include <glm/gtc/type_ptr.hpp>
#include <memory>

namespace {

const char* PrimitiveTypeName(cgltf_primitive_type type) {
  switch (type) {
    case cgltf_primitive_type_points:
      return "points";
    case cgltf_primitive_type_lines:
      return "lines";
    case cgltf_primitive_type_line_loop:
      return "line_loop";
    case cgltf_primitive_type_line_strip:
      return "line_strip";
    case cgltf_primitive_type_triangles:
      return "triangles";
    case cgltf_primitive_type_triangle_strip:
      return "triangle_strip";
    case cgltf_primitive_type_triangle_fan:
      return "triangle_fan";
    default:
      return "unknown";
  }
}

// Appends one triangle-list primitive, its positions moved by `world`.
bool AppendPrimitive(const cgltf_primitive& prim, const glm::mat4& world,
                     const std::string& where, GltfTriangles* out,
                     std::string* error) {
  if (prim.type != cgltf_primitive_type_triangles) {
    *error = where + ": primitive mode is " + PrimitiveTypeName(prim.type) +
             ", only triangles are read";
    return false;
  }
  const cgltf_accessor* positions =
      cgltf_find_accessor(&prim, cgltf_attribute_type_position, 0);
  if (positions == nullptr) {
    *error = where + ": primitive has no POSITION";
    return false;
  }

  const size_t base = out->vertices.size();
  for (cgltf_size i = 0; i < positions->count; ++i) {
    float p[3] = {0.0f, 0.0f, 0.0f};
    if (!cgltf_accessor_read_float(positions, i, p, 3)) {
      *error = where + ": could not read POSITION " + std::to_string(i);
      return false;
    }
    out->vertices.push_back(glm::vec3(world * glm::vec4(p[0], p[1], p[2], 1)));
  }

  // Without indices, every three vertices in order are one triangle.
  const cgltf_size count =
      prim.indices != nullptr ? prim.indices->count : positions->count;
  if (count % 3 != 0) {
    *error = where + ": " + std::to_string(count) +
             " indices is not a whole number of triangles";
    return false;
  }
  auto index = [&](cgltf_size k) -> size_t {
    const size_t local = prim.indices != nullptr
                             ? cgltf_accessor_read_index(prim.indices, k)
                             : k;
    return base + local;
  };
  for (cgltf_size k = 0; k < count; k += 3) {
    const size_t a = index(k), b = index(k + 1), c = index(k + 2);
    if (a >= out->vertices.size() || b >= out->vertices.size() ||
        c >= out->vertices.size()) {
      *error = where + ": index out of range";
      return false;
    }
    out->faces.push_back(Triangle(a, b, c));
  }
  return true;
}

bool AppendNode(const cgltf_node& node, const std::string& path,
                GltfTriangles* out, std::string* error) {
  if (node.mesh != nullptr) {
    glm::mat4 world;
    cgltf_node_transform_world(&node, glm::value_ptr(world));
    const std::string mesh_name =
        node.mesh->name != nullptr ? node.mesh->name : "(unnamed)";
    for (cgltf_size p = 0; p < node.mesh->primitives_count; ++p) {
      const std::string where =
          path + ": mesh " + mesh_name + ", primitive " + std::to_string(p);
      if (!AppendPrimitive(node.mesh->primitives[p], world, where, out,
                           error)) {
        return false;
      }
    }
  }
  for (cgltf_size c = 0; c < node.children_count; ++c) {
    if (!AppendNode(*node.children[c], path, out, error)) return false;
  }
  return true;
}

}  // namespace

bool LoadGltfTriangles(const std::string& path, GltfTriangles* out,
                       std::string* error) {
  cgltf_options options = {};
  cgltf_data* raw = nullptr;
  if (cgltf_parse_file(&options, path.c_str(), &raw) != cgltf_result_success) {
    *error = path + ": could not parse as glTF";
    return false;
  }
  std::unique_ptr<cgltf_data, void (*)(cgltf_data*)> data(raw, cgltf_free);

  if (cgltf_load_buffers(&options, data.get(), path.c_str()) !=
      cgltf_result_success) {
    *error = path + ": could not load its buffers";
    return false;
  }
  if (cgltf_validate(data.get()) != cgltf_result_success) {
    *error = path + ": failed validation";
    return false;
  }

  const cgltf_scene* scene = data->scene;
  if (scene == nullptr && data->scenes_count > 0) scene = &data->scenes[0];
  if (scene == nullptr) {
    *error = path + ": has no scene";
    return false;
  }

  for (cgltf_size n = 0; n < scene->nodes_count; ++n) {
    if (!AppendNode(*scene->nodes[n], path, out, error)) return false;
  }
  return true;
}
