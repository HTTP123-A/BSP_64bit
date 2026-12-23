/* bink64.h - C interface of bink64.dll: the Bink 1 video and Bink audio decoders of FFmpeg 8.1, nothing else. No files, no window, no sound output: the caller gives packets, gets pictures and samples.
 * LGPL 2.1 or later, like FFmpeg (../COPYING.LGPLv2.1). One object = one thread at a time. */
#ifndef BINK64_H
#define BINK64_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#if !defined(_WIN32)
#ifndef BINK64_API
#define BINK64_API __attribute__((visibility("default")))   /* Linux: libbink64.so */
#endif
#elif defined(BINK64_BUILD)
#define BINK64_API __declspec(dllexport)
#elif !defined(BINK64_API)
#define BINK64_API __declspec(dllimport)
#endif
#define BINK64_PADDING 64   /* every packet must be followed by this many readable bytes */
typedef struct Bink64Video Bink64Video; typedef struct Bink64Audio Bink64Audio;
BINK64_API Bink64Video* bink64_video_open(int width, int height, uint32_t fourcc /* first 4 bytes of the file */, uint32_t flags /* video flags of the file head */);   /* 0: cannot be decoded */
BINK64_API int  bink64_video_decode(Bink64Video*, const uint8_t* data, int size, const uint8_t* plane[4], int stride[4]);   /* 0 = good; Y, U, V, alpha (or null); valid until the next call */
BINK64_API void bink64_video_close(Bink64Video*);
BINK64_API Bink64Audio* bink64_audio_open(int rate, int channels, int dct /* 0: RDFT kind */, uint32_t fourcc);
BINK64_API int  bink64_audio_decode(Bink64Audio*, const uint8_t* data, int size, float* out /* interleaved, -1..1 */, int max_frames);   /* whole packet; sample frames, < 0 = broken packet */
BINK64_API void bink64_audio_flush(Bink64Audio*);   /* after a jump */
BINK64_API void bink64_audio_close(Bink64Audio*);
#ifdef __cplusplus
}
#endif
#endif
