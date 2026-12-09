# ---------------------------------------------------------------------
# Tests
#
#     cmake --build build && ctest --test-dir build --output-on-failure
#
# Fifteen binaries, split by what a failure would mean.
#
#   bsdf_test    a material is wrong. It links the material code and
#                nothing else -- no scene, no image, no renderer -- so it
#                cannot be broken by anything downstream of a material.
#
#   aperture_test  a lens opening is the wrong shape. Header-only, and it
#                touches nothing a material can reach, so it stays green
#                through any change to the BSDFs.
#
#   light_test   a point light dims by the wrong amount with distance, or
#                the default falloff is not exactly 1. It links the light
#                code and nothing else.
#
#   render_test  a picture is wrong. It runs the raytracer as a subprocess
#                and reads the PNG back, so it also covers the path loop,
#                the transform stack and the image writer.
#
#   bvh_test     the tree disagrees with the linear scan on some ray. It
#                links the geometry code and nothing above it, so a
#                failure is in the build or the traversal.
#
#   mesh_test    a mesh hands back the wrong (u, v). It links the geometry
#                code, like bvh_test, and reads small OBJs it writes itself.
#
#   gltf_test    a glTF file loads with a triangle in the wrong place, a
#                primitive that is not triangles loads at all, a camera or a
#                light comes back in the wrong place or units, or a material
#                becomes the wrong kind. It links the loader, the geometry
#                code and the materials, and writes its own .gltf.
#
#   quad_test    a quad is hit in the wrong place, reports the wrong (u, v),
#                turns its normal away from the ray, or samples directions
#                at a density other than the one it reports. It links the
#                geometry code and nothing above it.
#
#   sphere_test  a sphere is aimed at with a density other than the one it
#                reports, or a direction aimed at it misses it. It links the
#                geometry code and nothing above it.
#
#   framebuffer_test  a NaN or infinite sample got into a pixel's sum. It
#                links the framebuffer and the image it resolves into.
#
#   emitter_test a lamp glows from its back, or the list of shapes to aim at
#                is wrong: one is missing, or it is somewhere the scene
#                graph does not draw it. It links
#                the geometry code, the scene nodes and the materials, and
#                nothing that traces a path.
#
#   box_test     a box disagrees with the six quads it replaces: a hit, a
#                miss, or a different t or normal. It links the geometry
#                code and nothing above it.
#
#   medium_test  smoke stops rays at the wrong rate: more or fewer pass
#                through than Beer-Lambert says. It links the geometry
#                code and nothing above it.
#
#   bounds_test  a box is too small: some hit lands outside the Bounds() of
#                the primitive or node it came from. It links the geometry
#                code and the scene nodes, and nothing that shades.
#
#   texture_test a texture or the (u, v) it reads is wrong. It links the
#                texture code, the sRGB decode and lodepng, and nothing
#                that hits or shades, so a failure is in the lookup itself.
#
# doctest_discover_tests runs each binary once at build time and registers
# every test case it finds as its own CTest entry. No test name is written
# down twice, ctest runs them in parallel, and a failure names one case.
# ---------------------------------------------------------------------

include(${CMAKE_SOURCE_DIR}/third_party/doctest/cmake/doctest.cmake)

# The doctest-generated main(), in its own translation unit so the 300KB
# header is not recompiled with every edit to a test.
add_library(test_main STATIC support/main.cc)
target_include_directories(test_main SYSTEM PUBLIC ${CMAKE_SOURCE_DIR}/third_party)

# What both binaries need: that main, the renderer headers, and the test
# support headers next to this file.
add_library(test_support INTERFACE)
target_link_libraries(test_support INTERFACE test_main)
target_include_directories(test_support INTERFACE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR})

function(add_doctest_binary name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE test_support)
    if(MSVC)
        target_compile_options(${name} PRIVATE /W3)
    else()
        target_compile_options(${name} PRIVATE -Wall)
    endif()

    # Scene paths in the tests are relative to the repo root, the same way
    # you would type them on the command line. ADD_LABELS turns each test
    # suite into a ctest label, so one area can be run on its own:
    #
    #     ctest --test-dir build -L bsdf/metal
    doctest_discover_tests(${name}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        ADD_LABELS 1)

    # Every binary, for the label check at the end of this file.
    set_property(GLOBAL APPEND PROPERTY doctest_binaries ${name})
endfunction()

add_doctest_binary(bsdf_test
    bsdf_test.cc
    ${CMAKE_SOURCE_DIR}/src/scene/material.cc)

add_doctest_binary(aperture_test aperture_test.cc)

add_doctest_binary(light_test
    light_test.cc
    ${CMAKE_SOURCE_DIR}/src/scene/light.cc)

add_doctest_binary(texture_test
    texture_test.cc
    ${CMAKE_SOURCE_DIR}/src/scene/texture.cc
    ${CMAKE_SOURCE_DIR}/src/scene/perlin.cc
    ${CMAKE_SOURCE_DIR}/src/core/tone_map.cc)
target_link_libraries(texture_test PRIVATE lodepng)

add_doctest_binary(bvh_test
    bvh_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(mesh_test
    mesh_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(gltf_test
    gltf_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/gltf.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/scene/light.cc
    ${CMAKE_SOURCE_DIR}/src/scene/material.cc
    ${CMAKE_SOURCE_DIR}/src/scene/texture.cc
    ${CMAKE_SOURCE_DIR}/src/scene/perlin.cc
    ${CMAKE_SOURCE_DIR}/src/core/tone_map.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)
target_include_directories(gltf_test SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/third_party)
target_link_libraries(gltf_test PRIVATE lodepng)

add_doctest_binary(quad_test
    quad_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(sphere_test
    sphere_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(framebuffer_test
    framebuffer_test.cc
    ${CMAKE_SOURCE_DIR}/src/render/framebuffer.cc
    ${CMAKE_SOURCE_DIR}/src/core/image.cc
    ${CMAKE_SOURCE_DIR}/src/core/tone_map.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc)
target_link_libraries(framebuffer_test PRIVATE lodepng)

add_doctest_binary(image_test
    image_test.cc
    ${CMAKE_SOURCE_DIR}/src/core/image.cc
    ${CMAKE_SOURCE_DIR}/src/core/tone_map.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc)
target_link_libraries(image_test PRIVATE lodepng)

add_doctest_binary(emitter_test
    emitter_test.cc
    ${CMAKE_SOURCE_DIR}/src/scene/emitters.cc
    ${CMAKE_SOURCE_DIR}/src/scene/scene_node.cc
    ${CMAKE_SOURCE_DIR}/src/scene/geometry_node.cc
    ${CMAKE_SOURCE_DIR}/src/scene/material.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(box_test
    box_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(medium_test
    medium_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(bounds_test
    bounds_test.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/bvh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/mesh.cc
    ${CMAKE_SOURCE_DIR}/src/geometry/primitive.cc
    ${CMAKE_SOURCE_DIR}/src/scene/scene_node.cc
    ${CMAKE_SOURCE_DIR}/src/scene/geometry_node.cc
    ${CMAKE_SOURCE_DIR}/src/core/log.cc
    ${CMAKE_SOURCE_DIR}/src/math/polyroots.cc)

add_doctest_binary(render_test render_test.cc)
target_link_libraries(render_test PRIVATE lodepng)

# The renderer under test, by absolute path, so the tests never guess at a
# build layout or pick up a stale binary from elsewhere.
target_compile_definitions(render_test PRIVATE
    RAYTRACER_EXE="$<TARGET_FILE:raytracer>")
add_dependencies(render_test raytracer)

# After every binary is built and its tests registered, check that
# `ctest -L <suite>` finds each test case in that suite. Part of ALL, so a
# test name that loses its label fails the build rather than going
# missing from a filtered run. See support/check_labels.cmake.
get_property(doctest_binaries GLOBAL PROPERTY doctest_binaries)
set(doctest_executables)
foreach(binary IN LISTS doctest_binaries)
    list(APPEND doctest_executables $<TARGET_FILE:${binary}>)
endforeach()
# A plain ';' would split the -D into one argument per binary.
list(JOIN doctest_executables "$<SEMICOLON>" doctest_executables)
add_custom_target(check_test_labels ALL
    COMMAND ${CMAKE_COMMAND}
        -D CTEST=${CMAKE_CTEST_COMMAND}
        -D BUILD_DIR=${CMAKE_BINARY_DIR}
        -D BINARIES=${doctest_executables}
        -P ${CMAKE_CURRENT_SOURCE_DIR}/support/check_labels.cmake
    VERBATIM)
add_dependencies(check_test_labels ${doctest_binaries})
