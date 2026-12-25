// jpeglib.h - the few names of libjpeg that d3d9/picture.h needs to compile: no JPG is read by pictures_test.cpp
#pragma once
#include <cstddef>
struct jpeg_common_struct; typedef jpeg_common_struct* j_common_ptr; struct jpeg_error_mgr { void (*error_exit)(j_common_ptr); void (*emit_message)(j_common_ptr, int); }; struct jpeg_common_struct { jpeg_error_mgr* err; };
enum J_COLOR_SPACE { JCS_CMYK = 4, JCS_EXT_BGRA = 13 }; enum { JDCT_ISLOW, JPEG_HEADER_OK = 1, JPEG_LIB_VERSION = 80, TRUE = 1 }; typedef unsigned char* JSAMPROW;
struct jpeg_decompress_struct { jpeg_error_mgr* err; int num_components, dct_method; J_COLOR_SPACE out_color_space; unsigned output_width, output_height, output_scanline; }; typedef jpeg_decompress_struct* j_decompress_ptr;
extern "C" { jpeg_error_mgr* jpeg_std_error(jpeg_error_mgr*); void jpeg_CreateDecompress(j_decompress_ptr, int, size_t); void jpeg_mem_src(j_decompress_ptr, unsigned char*, unsigned long); int jpeg_read_header(j_decompress_ptr, int);
int jpeg_start_decompress(j_decompress_ptr); unsigned jpeg_read_scanlines(j_decompress_ptr, JSAMPROW*, unsigned); int jpeg_finish_decompress(j_decompress_ptr); void jpeg_destroy_decompress(j_decompress_ptr); }
