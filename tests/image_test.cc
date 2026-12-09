// The PFM writer: exact header, bottom row first, values unclamped.

#include <doctest/doctest.h>

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "core/image.h"

namespace {

std::vector<char> ReadBytes(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return std::vector<char>(std::istreambuf_iterator<char>(in), {});
}

// The little-endian float starting at `offset`.
float FloatAt(const std::vector<char>& bytes, size_t offset) {
  uint32_t bits = 0;
  for (int b = 0; b < 4; ++b) {
    bits |= static_cast<uint32_t>(static_cast<unsigned char>(bytes[offset + b]))
            << (8 * b);
  }
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

}  // namespace

TEST_SUITE("image/pfm") {
  TEST_CASE("image/pfm: header, bottom row first, radiance above 1 kept") {
    Image image(2, 2);
    image(0, 0, 0) = 0.25;  // top left
    image(1, 0, 0) = 15.0;  // top right, a lamp
    image(0, 1, 0) = 0.5;   // bottom left
    image(1, 1, 0) = 1.0;   // bottom right
    image(1, 0, 1) = -2.0;
    image(0, 1, 2) = 0.125;

    const std::string path = "tests/out/image_test/two_by_two.pfm";
    std::filesystem::remove_all("tests/out/image_test");
    REQUIRE(image.SavePfm(path));  // creates the folder

    const std::vector<char> bytes = ReadBytes(path);
    const std::string header = "PF\n2 2\n-1.0\n";
    REQUIRE(bytes.size() == header.size() + 2 * 2 * 3 * 4);
    CHECK(std::string(bytes.begin(), bytes.begin() + header.size()) == header);

    // Channel c of column x in stored row r; row 0 is the bottom.
    auto at = [&](int x, int r, int c) {
      return FloatAt(bytes, header.size() + 4 * (3 * (2 * r + x) + c));
    };
    CHECK(at(0, 0, 0) == 0.5f);
    CHECK(at(1, 0, 0) == 1.0f);
    CHECK(at(0, 0, 2) == 0.125f);
    CHECK(at(0, 1, 0) == 0.25f);
    CHECK(at(1, 1, 0) == 15.0f);
    CHECK(at(1, 1, 1) == -2.0f);
    CHECK(at(0, 1, 1) == 0.0f);
  }
}  // TEST_SUITE image/pfm
