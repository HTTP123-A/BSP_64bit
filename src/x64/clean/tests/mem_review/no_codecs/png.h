// png.h - the few names of libpng that d3d9/picture.h needs to compile: the pictures of pictures_test.cpp are DDS and TGA, no PNG is read
#pragma once
#include <cstdint>
struct png_image { void* opaque; uint32_t version, width, height, format; }; struct png_color; typedef png_image* png_imagep; typedef const void* png_const_voidp; typedef const png_color* png_const_colorp; typedef int32_t png_int_32;
constexpr uint32_t PNG_IMAGE_VERSION = 1, PNG_FORMAT_BGRA = 0x13;
