#ifndef OLIVE_H
#define OLIVE_H

#include <cstddef>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <fstream>
#include <array>

#ifndef OLIVE_AA
#define OLIVE_AA 2
#endif

void sort_triangle_points_by_y(int &x1, int &y1,
                               int &x2, int &y2,
                               int &x3, int &y3);

typedef enum 
{
    COMP_RED=0,
    COMP_GREEN,
    COMP_BLUE,
    COMP_ALPHA,
    COUNT_COMPS,
} Comp_Index;

struct Font;
inline void unpack_rgba32(std::uint32_t c,std::uint8_t comp[COUNT_COMPS]){
    for (size_t i = 0; i < COUNT_COMPS;++i){
        comp[i] = c & 0xFF;
        c >>= 8;
    }
}

inline std::uint32_t pack_rgba32(std::uint8_t comp[COUNT_COMPS]){
    std::uint32_t result = 0;
    for (size_t i = 0; i < COUNT_COMPS;++i){
        result |= comp[i] << (8 * i);
    }
    return result;
}
inline std::uint8_t olive_mix_comps(std::uint16_t c1,std::uint16_t c2,std::uint16_t a){
    return c1 + (c2 - c1) * a / 255;
}

std::uint32_t olive_mix_color(std::uint32_t c1, std::uint32_t c2);

void olive_fill(std::vector<std::uint32_t> &pixels, size_t width, size_t height, std::uint32_t color);

void olive_fill_rect(std::vector<std::uint32_t> &pixels, size_t pixels_width, size_t pixels_height,
                     int x0, int y0, size_t w, size_t h,
                     std::uint32_t color);

void olive_draw_line(std::vector<std::uint32_t> &pixels, size_t pixels_width, size_t pixels_height,
                     int x1, int y1,
                     int x2, int y2,
                     std::uint32_t color);

void olive_fill_circle(std::vector<std::uint32_t> &pixels, size_t pixels_width, size_t pixels_height,
                       int cx, int cy, int r,
                       std::uint32_t color);

void olive_fill_triangle(std::vector<std::uint32_t> &pixels, size_t pixels_width, size_t pixels_height,
                         int x1, int y1,
                         int x2, int y2,
                         int x3, int y3,
                         std::uint32_t color);

const Font &olive_default_font();

void olive_text(std::vector<std::uint32_t> &pixels, size_t width, size_t height, 
                const std::string &text,
                int x0, int y0, 
                size_t size, const Font &font, std::uint32_t color);

int olive_save_into_ppm_file(const std::vector<std::uint32_t> &pixels, size_t width, size_t height, const std::string &filename);

int olive_save_into_png_file(const std::vector<std::uint32_t> &pixels, size_t width, size_t height, const std::string &filename);

#endif // OLIVE_H