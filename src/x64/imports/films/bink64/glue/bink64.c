/* bink64.c - calls FFmpeg's unmodified bink.c / binkaudio.c directly, without the rest of libavcodec. The few library functions they need (frames, packets, log) are here in their smallest form.
 * LGPL 2.1 or later, like FFmpeg (../COPYING.LGPLv2.1). */
#define BINK64_BUILD
#include "bink64.h"
#include <stdatomic.h>
#include <string.h>
#include "config.h"
#include "libavutil/channel_layout.h"
#include "libavutil/frame.h"
#include "libavutil/imgutils.h"
#include "libavutil/log.h"
#include "libavutil/mem.h"
#include "libavutil/cpu.h"
#include "libavcodec/avcodec.h"
#include "libavcodec/codec_internal.h"
#include "libavcodec/decode.h"
#include "libavcodec/internal.h"
#include "libavcodec/packet_internal.h"

extern const FFCodec ff_bink_decoder, ff_binkaudio_rdft_decoder, ff_binkaudio_dct_decoder;

/* ---- what the decoders ask for. frame->opaque = counted block of memory that holds all planes */
typedef struct Block { int32_t refs; int32_t pad[15]; } Block;   /* 64 bytes as on Windows */
static void block_free(void* p) { Block* b = p; if (b && --b->refs == 0) av_free(b); }
void av_log(void* a, int level, const char* fmt, ...) { (void)a; (void)level; (void)fmt; }
void avpriv_request_sample(void* a, const char* fmt, ...) { (void)a; (void)fmt; }
struct AVBPrint; void av_bprint_init(struct AVBPrint* b, unsigned n, unsigned m) { (void)b; (void)n; (void)m; }   /* tx.c: only texts for the log */
void av_bprintf(struct AVBPrint* b, const char* fmt, ...) { (void)b; (void)fmt; }
const void* const ff_tx_codelet_list_double_c[1] = { 0 }; const void* const ff_tx_codelet_list_int32_c[1] = { 0 };   /* only single precision transforms */
int av_get_cpu_flags(void) { return 0; }
size_t av_cpu_max_align(void) { return 64; }
AVFrame* av_frame_alloc(void) { return av_mallocz(sizeof(AVFrame)); }
void av_frame_unref(AVFrame* f) { if (f) { block_free(f->opaque); memset(f, 0, sizeof *f); } }
void av_frame_free(AVFrame** f) { if (f && *f) { av_frame_unref(*f); av_freep(f); } }
int av_frame_ref(AVFrame* d, const AVFrame* s) { *d = *s; if (d->opaque) ((Block*)d->opaque)->refs++; if (s->extended_data == s->data) d->extended_data = d->data; return 0; }
int av_frame_replace(AVFrame* d, const AVFrame* s) { if (d->opaque == s->opaque) return 0; av_frame_unref(d); return av_frame_ref(d, s); }
void av_packet_unref(AVPacket* p) { memset(p, 0, sizeof *p); }
int av_image_check_size(unsigned w, unsigned h, int off, void* ctx) { (void)off; (void)ctx; return w > 0 && h > 0 && w <= 7680 && h <= 4800 ? 0 : AVERROR(EINVAL); }
void av_channel_layout_uninit(AVChannelLayout* l) { memset(l, 0, sizeof *l); }
void av_channel_layout_default(AVChannelLayout* l, int n) { memset(l, 0, sizeof *l); l->order = AV_CHANNEL_ORDER_UNSPEC; l->nb_channels = n; }
int ff_get_buffer(AVCodecContext* c, AVFrame* f, int flags) {
    Block* b; uint8_t* p; int i; (void)flags; av_frame_unref(f);
    if (c->codec->type == AVMEDIA_TYPE_VIDEO) {
        const int w = FFALIGN(c->width, 16), h = FFALIGN(c->height, 16), s = FFALIGN(w, 64), cs = FFALIGN(w / 2, 64), alpha = c->pix_fmt == AV_PIX_FMT_YUVA420P; const size_t y = (size_t)s * h, u = (size_t)cs * (h / 2);
        if (!(b = av_mallocz(sizeof *b + y * (1 + alpha) + 2 * u + 64))) return AVERROR(ENOMEM); p = (uint8_t*)(b + 1);
        f->data[0] = p; f->data[1] = p + y; f->data[2] = p + y + u; f->linesize[0] = s; f->linesize[1] = f->linesize[2] = cs; if (alpha) { f->data[3] = p + y + 2 * u; f->linesize[3] = s; } f->width = c->width; f->height = c->height; f->format = c->pix_fmt;
    } else {
        const size_t one = FFALIGN(((size_t)f->nb_samples + 16384) * 4, 64), n = c->ch_layout.nb_channels; if (n > AV_NUM_DATA_POINTERS || !(b = av_mallocz(sizeof *b + n * one))) return AVERROR(ENOMEM);
        for (i = 0; i < (int)n; i++) f->data[i] = (uint8_t*)(b + 1) + i * one;
    }
    b->refs = 1; f->opaque = b; f->extended_data = f->data; return 0;
}
int ff_reget_buffer(AVCodecContext* c, AVFrame* f, int flags) { (void)c; (void)f; (void)flags; return AVERROR(ENOSYS); }   /* only for version b, which bink64_video_open refuses */
int ff_decode_get_packet(AVCodecContext* c, AVPacket* p) { AVPacket* q = c->opaque; if (!q->data) return AVERROR(EAGAIN); *p = *q; q->data = NULL; q->size = 0; return 0; }

/* ---- the interface */
typedef struct Any { AVCodecContext c; AVCodecInternal in; AVPacket pkt, wait; AVFrame* f; const FFCodec* k; uint8_t extra[4 + 64]; } Any;
struct Bink64Video { Any a; }; struct Bink64Audio { Any a; };
static void any_close(Any* a) { if (!a) return; if (a->k && a->c.priv_data) a->k->close(&a->c); av_freep(&a->c.priv_data); av_frame_free(&a->f); av_free(a); }
static Any* any_open(const FFCodec* k, Any* a) {
    a->k = k; a->c.codec = &k->p; a->c.codec_id = k->p.id; a->c.codec_type = k->p.type; a->c.internal = &a->in; a->in.in_pkt = &a->pkt; a->c.opaque = &a->wait; a->c.extradata = a->extra; a->c.extradata_size = 4;
    a->f = av_frame_alloc(); a->c.priv_data = av_mallocz(k->priv_data_size); if (!a->f || !a->c.priv_data || k->init(&a->c) < 0) { any_close(a); return NULL; } return a;
}
Bink64Video* bink64_video_open(int w, int h, uint32_t cc, uint32_t flags) {
    Any* a; const int v = cc >> 24; if ((cc & 0xFFFFFF) != 0x4B4942 || !(v == 'f' || v == 'g' || v == 'h' || v == 'i' || v == 'k') || !(a = av_mallocz(sizeof *a))) return NULL;
    a->c.width = a->c.coded_width = w; a->c.height = a->c.coded_height = h; a->c.codec_tag = cc; memcpy(a->extra, &flags, 4); return (Bink64Video*)any_open(&ff_bink_decoder, a);
}
int bink64_video_decode(Bink64Video* v, const uint8_t* d, int n, const uint8_t* pl[4], int st[4]) {
    Any* a = &v->a; int got = 0, r, i; AVPacket p; memset(&p, 0, sizeof p); p.data = (uint8_t*)d; p.size = n; av_frame_unref(a->f); r = a->k->cb.decode(&a->c, a->f, &got, &p); if (r < 0 || !got) return r < 0 ? r : -1; for (i = 0; i < 4; i++) { pl[i] = a->f->data[i]; st[i] = a->f->linesize[i]; } return 0;
}
void bink64_video_close(Bink64Video* v) { any_close((Any*)v); }
Bink64Audio* bink64_audio_open(int rate, int ch, int dct, uint32_t cc) { Any* a; if (rate < 1 || rate > 192000 || ch < 1 || ch > 2 || !(a = av_mallocz(sizeof *a))) return NULL; a->c.sample_rate = rate; a->c.ch_layout.nb_channels = ch; memcpy(a->extra, &cc, 4); return (Bink64Audio*)any_open(dct ? &ff_binkaudio_dct_decoder : &ff_binkaudio_rdft_decoder, a); }
int bink64_audio_decode(Bink64Audio* v, const uint8_t* d, int n, float* out, int max) {
    Any* a = &v->a; int done = 0, i, c, r; const int ch = a->c.ch_layout.nb_channels; if (n < 4) return 0; a->wait.data = (uint8_t*)d; a->wait.size = n;
    for (;;) {
        av_frame_unref(a->f); r = a->k->cb.receive_frame(&a->c, a->f); if (r == AVERROR(EAGAIN)) return done; if (r < 0 || done + a->f->nb_samples > max) { a->k->flush(&a->c); a->pkt.data = NULL; a->wait.data = NULL; return -1; }
        if (a->c.sample_fmt == AV_SAMPLE_FMT_FLT) memcpy(out + (size_t)done * ch, a->f->data[0], (size_t)a->f->nb_samples * ch * 4); else for (c = 0; c < ch; c++) for (i = 0; i < a->f->nb_samples; i++) out[(size_t)(done + i) * ch + c] = ((const float*)a->f->data[c])[i];
        done += a->f->nb_samples;
    }
}
void bink64_audio_flush(Bink64Audio* v) { v->a.k->flush(&v->a.c); v->a.pkt.data = NULL; v->a.wait.data = NULL; }
void bink64_audio_close(Bink64Audio* v) { any_close((Any*)v); }
