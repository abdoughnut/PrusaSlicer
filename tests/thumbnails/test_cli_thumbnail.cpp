#include <catch2/catch_test_macros.hpp>
#include <CLIThumbnailRenderer.hpp>
#include <algorithm>

using namespace Slic3r;

// Requires an offscreen OpenGL context.
TEST_CASE("CLI thumbnails keep flat faces evenly lit across sharp edges", "[.integration][thumbnails]")
{
    Model model;
    model.add_object("cube", "", make_cube(20, 20, 20))->add_instance();
    const ThumbnailsParams params{{Vec2d(128, 128)}, true, true, false, true};
    const auto images = CLIThumbnails::render_thumbnails(
        model, DynamicPrintConfig{}, params, std::string(TEST_DATA_DIR) + "/../../resources");
    REQUIRE(images.size() == 1);
    const auto &image = images.front();
    REQUIRE(image.is_valid());
    REQUIRE(image.width == 128);
    REQUIRE(image.height == 128);

    // Sample one vertical strip inside the left face, crossing its triangle diagonal.
    int darkest = 255, lightest = 0;
    for (int y = 36; y <= 64; ++y) {
        const auto *pixel = &image.pixels[4 * (y * image.width + 40)];
        REQUIRE(pixel[3] != 0);
        darkest = std::min(darkest, int(pixel[0]));
        lightest = std::max(lightest, int(pixel[0]));
    }
    CHECK(lightest - darkest <= 2);
}
