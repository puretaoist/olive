#include <cmath>
#include "thirdparty/gif.h"
#include "olive.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define WIDTH 800
#define HEIGHT 600
#define FRAMES 60
#define DELAY_CS 5  // 每帧 0.04s = 25fps
#define GRID_COUNT 10
#define GRID_PAD 0.5/GRID_COUNT
#define GRID_SIZE ((GRID_COUNT - 1) * GRID_PAD)

static std::vector<std::uint32_t> pixels(WIDTH * HEIGHT);

int main() {
    GifWriter writer = {};
    if (!GifBegin(&writer, "./example/anim.gif", WIDTH, HEIGHT, DELAY_CS))
        return -1;

    float angle = 0;
    for (int frame = 0; frame < FRAMES; ++frame) {
        angle += 0.25f * (float)M_PI * (DELAY_CS / 100.0f);
        float cosA = cosf(angle);
        float sinA = sinf(angle);

        olive_fill(pixels, WIDTH, HEIGHT, 0xFF181818);

        for (int ix = 0; ix < GRID_COUNT; ++ix)
            for (int iy = 0; iy < GRID_COUNT; ++iy)
                for (int iz = 0; iz < GRID_COUNT; ++iz) {
                    float x = ix * GRID_PAD - GRID_SIZE / 2;
                    float y = iy * GRID_PAD - GRID_SIZE / 2;
                    float z = iz * GRID_PAD + 0.25;

                    float cx = 0.0f;
                    float cz = 0.25 + GRID_SIZE / 2;

                    float dx = x - cx;
                    float dz = z - cz;

                    float rx = dx * cosA + dz * sinA;
                    float rz = -dx * sinA + dz * cosA;
                    x = rx + cx;
                    z = rz + cz;

                    x /= z;
                    y /= z;
                    std::uint32_t r = ix * 255 / GRID_COUNT;
                    std::uint32_t g = iy * 255 / GRID_COUNT;
                    std::uint32_t b = iz * 255 / GRID_COUNT;
                    std::uint32_t color = 0xFF000000 | (r << (0 * 8)) | (g << (1 * 8)) | (b << (2 * 8));
                    olive_fill_circle(pixels, WIDTH, HEIGHT,
                                      (int)((x + 1) / 2 * WIDTH),
                                      (int)((y + 1) / 2 * HEIGHT),
                                      5, color);
                }

        // olive 像素内存布局即 RGBA 字节序，直接传给 gif.h
        if (!GifWriteFrame(&writer, (const uint8_t *)pixels.data(), WIDTH, HEIGHT, DELAY_CS))
            return -1;
    }

    GifEnd(&writer);

    return 0;
}
