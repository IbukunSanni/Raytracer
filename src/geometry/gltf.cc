#define CGLTF_IMPLEMENTATION
#include "geometry/gltf.h"

#include <cgltf/cgltf.h>

#include <cmath>
#include <glm/gtc/type_ptr.hpp>
#include <memory>

#include "core/log.h"
#include "scene/texture.h"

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

  const cgltf_accessor* normals =
      cgltf_find_accessor(&prim, cgltf_attribute_type_normal, 0);
  const int uv_set =
      prim.material != nullptr
          ? prim.material->pbr_metallic_roughness.base_color_texture.texcoord
          : 0;
  const cgltf_accessor* uvs =
      cgltf_find_accessor(&prim, cgltf_attribute_type_texcoord, uv_set);
  const glm::mat3 linear(world);
  const glm::mat3 normal_to_world = glm::transpose(glm::inverse(linear));

  const size_t base = out->vertices.size();
  for (cgltf_size i = 0; i < positions->count; ++i) {
    float p[3] = {0.0f, 0.0f, 0.0f};
    if (!cgltf_accessor_read_float(positions, i, p, 3)) {
      *error = where + ": could not read POSITION " + std::to_string(i);
      return false;
    }
    out->vertices.push_back(glm::vec3(world * glm::vec4(p[0], p[1], p[2], 1)));

    float n[3] = {0.0f, 0.0f, 0.0f};
    const bool has_normal =
        normals != nullptr && cgltf_accessor_read_float(normals, i, n, 3);
    out->normals.push_back(
        has_normal
            ? glm::normalize(normal_to_world * glm::vec3(n[0], n[1], n[2]))
            : glm::vec3(0.0f));

    // glTF's v runs down the image.
    float uv[2] = {0.0f, 1.0f};
    if (uvs != nullptr) cgltf_accessor_read_float(uvs, i, uv, 2);
    out->uvs.push_back(glm::vec2(uv[0], 1.0f - uv[1]));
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
  // A mirroring transform turns every triangle inside out; swap two corners.
  const bool mirrored = glm::determinant(linear) < 0.0f;
  for (cgltf_size k = 0; k < count; k += 3) {
    const size_t a = index(k), b = index(k + 1), c = index(k + 2);
    if (a >= out->vertices.size() || b >= out->vertices.size() ||
        c >= out->vertices.size()) {
      *error = where + ": index out of range";
      return false;
    }
    out->faces.push_back(mirrored ? Triangle(a, c, b) : Triangle(a, b, c));
  }
  return true;
}

// The base colour as a texture, or null when the file gives a flat colour or
// an image that cannot be read.
std::shared_ptr<Texture> BaseColorImage(const cgltf_material& material,
                                        const glm::vec3& tint,
                                        const std::string& where) {
  const cgltf_texture* texture =
      material.pbr_metallic_roughness.base_color_texture.texture;
  if (texture == nullptr) return nullptr;

  std::string error = "not embedded in the file";
  if (texture->image != nullptr && texture->image->buffer_view != nullptr) {
    const cgltf_buffer_view* view = texture->image->buffer_view;
    if (std::shared_ptr<Texture> image = ImageTexture::Decode(
            cgltf_buffer_view_data(view), view->size, tint, &error)) {
      return image;
    }
  }
  LOG_WARN(kGeom) << where << ": base colour image not read (" << error
                  << "); using the flat colour. Only PNG is supported";
  return nullptr;
}

Material* MakeMaterial(const cgltf_material* material,
                       const std::string& where) {
  // What Blender shows for a surface that was given no material.
  if (material == nullptr) return new LambertianMaterial(glm::vec3(0.8f));

  if (material->has_transmission &&
      material->transmission.transmission_factor > 0.5f) {
    return new DielectricMaterial(material->has_ior ? material->ior.ior : 1.5f);
  }

  const cgltf_pbr_metallic_roughness& pbr = material->pbr_metallic_roughness;
  const glm::vec3 color = glm::make_vec3(pbr.base_color_factor);
  // With a texture the factor is only its multiplier, usually 1, and says
  // nothing about how metallic the surface is.
  if (pbr.metallic_factor > 0.5f &&
      pbr.metallic_roughness_texture.texture == nullptr) {
    return new MetalMaterial(color, pbr.roughness_factor);
  }
  if (std::shared_ptr<Texture> image =
          BaseColorImage(*material, color, where)) {
    return new LambertianMaterial(std::move(image));
  }
  return new LambertianMaterial(color);
}

glm::vec3 Emission(const cgltf_material* material, const std::string& where) {
  if (material == nullptr) return glm::vec3(0.0f);
  if (material->emissive_texture.texture != nullptr) {
    LOG_WARN(kGeom) << where << ": emission textures are not read; it is dark";
    return glm::vec3(0.0f);
  }
  return glm::make_vec3(material->emissive_factor) *
         (material->has_emissive_strength
              ? material->emissive_strength.emissive_strength
              : 1.0f);
}

// `parts` holds one entry per material in the file, then one for none.
bool AppendNode(const cgltf_data& data, const cgltf_node& node,
                const std::string& path, std::vector<GltfTriangles>* parts,
                std::string* error) {
  if (node.mesh != nullptr) {
    glm::mat4 world;
    cgltf_node_transform_world(&node, glm::value_ptr(world));
    const std::string mesh_name =
        node.mesh->name != nullptr ? node.mesh->name : "(unnamed)";
    for (cgltf_size p = 0; p < node.mesh->primitives_count; ++p) {
      const std::string where =
          path + ": mesh " + mesh_name + ", primitive " + std::to_string(p);
      const cgltf_primitive& prim = node.mesh->primitives[p];
      const size_t part = prim.material != nullptr
                              ? cgltf_material_index(&data, prim.material)
                              : data.materials_count;
      if (!AppendPrimitive(prim, world, where, &(*parts)[part], error)) {
        return false;
      }
    }
  }
  for (cgltf_size c = 0; c < node.children_count; ++c) {
    if (!AppendNode(data, *node.children[c], path, parts, error)) return false;
  }
  return true;
}

void AppendLights(const cgltf_node& node, std::vector<Light>* out) {
  if (node.light != nullptr) {
    glm::mat4 world;
    cgltf_node_transform_world(&node, glm::value_ptr(world));
    const cgltf_light& source = *node.light;
    Light light;
    light.position = glm::vec3(world[3]);
    // A glTF light shines down its node's local -Z, whatever rotation the
    // exporter added to bring it there from the authoring tool's axes.
    light.direction = glm::normalize(-glm::vec3(world[2]));
    light.colour = glm::make_vec3(source.color) * source.intensity;
    bool known = true;
    switch (source.type) {
      case cgltf_light_type_directional:
        light.type = Light::Type::kDirectional;
        break;
      case cgltf_light_type_spot:
        light.type = Light::Type::kSpot;
        light.cos_inner = std::cos(source.spot_inner_cone_angle);
        light.cos_outer = std::cos(source.spot_outer_cone_angle);
        light.falloff[0] = 0.0;
        light.falloff[2] = 1.0;
        break;
      case cgltf_light_type_point:
        light.type = Light::Type::kPoint;
        light.falloff[0] = 0.0;
        light.falloff[2] = 1.0;
        break;
      default:
        known = false;  // an invalid type: skip it, but still visit children
        break;
    }
    if (known) out->push_back(light);
  }
  for (cgltf_size c = 0; c < node.children_count; ++c) {
    AppendLights(*node.children[c], out);
  }
}

const cgltf_node* FindCameraNode(const cgltf_node& node) {
  if (node.camera != nullptr) return &node;
  for (cgltf_size c = 0; c < node.children_count; ++c) {
    if (const cgltf_node* found = FindCameraNode(*node.children[c])) {
      return found;
    }
  }
  return nullptr;
}

using GltfData = std::unique_ptr<cgltf_data, void (*)(cgltf_data*)>;

// Parses, loads the buffers of and validates `path`, and finds the scene to
// walk: the default one, or the first when none is marked default.
bool OpenGltf(const std::string& path, GltfData* data,
              const cgltf_scene** scene, std::string* error) {
  cgltf_options options = {};
  cgltf_data* raw = nullptr;
  if (cgltf_parse_file(&options, path.c_str(), &raw) != cgltf_result_success) {
    *error = path + ": could not parse as glTF";
    return false;
  }
  data->reset(raw);

  if (cgltf_load_buffers(&options, raw, path.c_str()) != cgltf_result_success) {
    *error = path + ": could not load its buffers";
    return false;
  }
  if (cgltf_validate(raw) != cgltf_result_success) {
    *error = path + ": failed validation";
    return false;
  }

  *scene = raw->scene;
  if (*scene == nullptr && raw->scenes_count > 0) *scene = &raw->scenes[0];
  if (*scene == nullptr) {
    *error = path + ": has no scene";
    return false;
  }
  return true;
}

}  // namespace

bool LoadGltfTriangles(const std::string& path, std::vector<GltfTriangles>* out,
                       std::string* error) {
  GltfData data(nullptr, cgltf_free);
  const cgltf_scene* scene = nullptr;
  if (!OpenGltf(path, &data, &scene, error)) return false;

  std::vector<GltfTriangles> parts(data->materials_count + 1);
  for (cgltf_size n = 0; n < scene->nodes_count; ++n) {
    if (!AppendNode(*data, *scene->nodes[n], path, &parts, error)) return false;
  }

  for (size_t m = 0; m < parts.size(); ++m) {
    if (parts[m].faces.empty()) continue;
    const cgltf_material* material =
        m < data->materials_count ? &data->materials[m] : nullptr;
    const std::string where =
        path + ": material " +
        (material != nullptr && material->name != nullptr ? material->name
                                                          : "(unnamed)");
    parts[m].material = MakeMaterial(material, where);
    parts[m].emission = Emission(material, where);
    out->push_back(std::move(parts[m]));
  }
  return true;
}

bool LoadGltfLights(const std::string& path, std::vector<Light>* out,
                    std::string* error) {
  GltfData data(nullptr, cgltf_free);
  const cgltf_scene* scene = nullptr;
  if (!OpenGltf(path, &data, &scene, error)) return false;

  for (cgltf_size n = 0; n < scene->nodes_count; ++n) {
    AppendLights(*scene->nodes[n], out);
  }
  return true;
}

bool LoadGltfCamera(const std::string& path, GltfCamera* out,
                    std::string* error) {
  GltfData data(nullptr, cgltf_free);
  const cgltf_scene* scene = nullptr;
  if (!OpenGltf(path, &data, &scene, error)) return false;

  const cgltf_node* node = nullptr;
  for (cgltf_size n = 0; n < scene->nodes_count && node == nullptr; ++n) {
    node = FindCameraNode(*scene->nodes[n]);
  }
  if (node == nullptr) {
    *error = path + ": has no camera";
    return false;
  }
  const cgltf_camera& camera = *node->camera;
  if (camera.type != cgltf_camera_type_perspective) {
    *error = path + ": camera " +
             (camera.name != nullptr ? camera.name : "(unnamed)") +
             " is not perspective";
    return false;
  }

  glm::mat4 world;
  cgltf_node_transform_world(node, glm::value_ptr(world));
  out->eye = glm::vec3(world * glm::vec4(0, 0, 0, 1));
  out->view = glm::normalize(glm::vec3(world * glm::vec4(0, 0, -1, 0)));
  out->up = glm::normalize(glm::vec3(world * glm::vec4(0, 1, 0, 0)));
  out->fovy_degrees =
      glm::degrees(static_cast<double>(camera.data.perspective.yfov));
  return true;
}
