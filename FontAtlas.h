#pragma once


#include <vector>
#include <array>
#include "stb_truetype.h"

struct FontAtlas
{
    std::vector<unsigned char> bitmap;
    std::array<stbtt_bakedchar, 96> cdata;
};