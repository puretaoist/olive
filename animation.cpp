#include <cmath>
#include "thirdparty/gif.h"
#include "olive.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define WIDTH 800
#define HEIGHT 600
#define FRAMES 120
#define DELAY_CS 6
#define GRID_COUNT 10
#define GRID_PAD 0.5 / GRID_COUNT  //归一化
#define GRID_SIZE ((GRID_COUNT - 1) * GRID_PAD)
#define Z_START 0.25

static std::vector<std::uint32_t> pixels(WIDTH *HEIGHT);

int main()
{
    GifWriter writer = {};
    if (!GifBegin(&writer, "./example/anim.gif", WIDTH, HEIGHT, DELAY_CS))
        return -1;

    float angle = 0;
    for (int frame = 0; frame < FRAMES; ++frame)
    {
        angle += 0.25f * (float)M_PI * (DELAY_CS / 100.0f);
        float cosA = cosf(angle);
        float sinA = sinf(angle);

        olive_fill(pixels, WIDTH, HEIGHT, 0xFF181818);

        //原点
        float cx = 0.0f;
        float cz = Z_START + GRID_SIZE / 2;

        for (int ix = 0; ix < GRID_COUNT; ++ix)
            for (int iy = 0; iy < GRID_COUNT; ++iy)
                for (int iz = 0; iz < GRID_COUNT; ++iz)
                {
                    float x = ix * GRID_PAD - GRID_SIZE / 2;
                    float y = iy * GRID_PAD - GRID_SIZE / 2;
                    float z = iz * GRID_PAD + Z_START;

                    //当前点相对远点的偏移
                    float dx = x - cx;
                    float dz = z - cz;

                    //绕angle度得到的新点坐标，由旋转矩阵得出
                    float rx = dx * cosA + dz * sinA;
                    float rz = -dx * sinA + dz * cosA;
                    x = rx + cx;
                    z = rz + cz;

                    //小孔成像。原点为眼睛
                    //成像面为z=1 记作f 原点到当前点的距离乘t 使得z=1 t=f/z 其他坐标也做此处理
                    x /= z;
                    y /= z;
                    
                    std::uint32_t r = ix * 255 / GRID_COUNT;
                    std::uint32_t g = iy * 255 / GRID_COUNT;
                    std::uint32_t b = iz * 255 / GRID_COUNT;
                    std::uint32_t color = 0xFF000000 | (r << (0 * 8)) | (g << (1 * 8)) | (b << (2 * 8));
                    olive_fill_circle(pixels, WIDTH, HEIGHT,
                                      (int)((x + 1) / 2 * WIDTH),  //去归一化
                                      (int)((y + 1) / 2 * HEIGHT),
                                      5, color);
                                      
                    olive_text(pixels, WIDTH, HEIGHT, "minecraft", 20, 20, 4, olive_default_font(), 0xAAFFFFFF);
                }

        if (!GifWriteFrame(&writer, (const uint8_t *)pixels.data(), WIDTH, HEIGHT, DELAY_CS))
            return -1;
    }

    GifEnd(&writer);

    return 0;
}
