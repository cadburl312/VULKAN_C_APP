#define _CRT_SECURE_NO_WARNINGS
#include "FontGenerator.h"
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <vector>
#include <iostream>
#include "FontAtlas.h"




std::vector<unsigned char> ttf_buffer;

FontAtlas fontGenerator::generateFont()
{
	FontAtlas atlas;
	
	FILE* f = fopen("c:/windows/fonts/times.ttf", "rb");
	fseek(f, 0, SEEK_END);
	size_t f_size = ftell(f);
	fseek(f, 0, SEEK_SET);
	int width = 512;
	int height = 512;
	atlas.bitmap.resize(width * height);
	ttf_buffer.resize(f_size);

	fread(ttf_buffer.data(), 1, f_size, f);
	stbtt_BakeFontBitmap(ttf_buffer.data(), 0, 32.0, atlas.bitmap.data(), 512, 512, 32, 96, atlas.cdata.data());

	return atlas;
}
