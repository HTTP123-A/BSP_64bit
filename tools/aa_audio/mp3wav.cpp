// mp3wav.cpp - AAMIX_1222: decode an MP3 (the Midway reference sound track) to a 48 kHz stereo 16-bit WAV with miniaudio
// mp3 -> wav (float32 -> 16 bit, 48 kHz stereo) with miniaudio's decoder
#include "miniaudio.h"
#include <cstdio>
#include <vector>
int main(int c, char** v) {
    ma_decoder_config dc = ma_decoder_config_init(ma_format_f32, 2, 48000); ma_decoder d;
    if (ma_decoder_init_file(v[1], &dc, &d) != MA_SUCCESS) { printf("decode fail\n"); return 1; }
    ma_encoder_config ec = ma_encoder_config_init(ma_encoding_format_wav, ma_format_s16, 2, 48000); ma_encoder e;
    if (ma_encoder_init_file(v[2], &ec, &e) != MA_SUCCESS) { printf("enc fail\n"); return 1; }
    std::vector<float> b(4096 * 2); std::vector<short> s(4096 * 2); ma_uint64 got, tot = 0;
    while (ma_decoder_read_pcm_frames(&d, b.data(), 4096, &got) == MA_SUCCESS && got) { for (size_t i = 0; i < got * 2; ++i) { float x = b[i] > 1 ? 1 : b[i] < -1 ? -1 : b[i]; s[i] = (short)(x * 32767); } ma_encoder_write_pcm_frames(&e, s.data(), got, nullptr); tot += got; }
    ma_encoder_uninit(&e); printf("frames %llu (%.1f s)\n", tot, tot / 48000.0); return 0;
}
