#ifndef TINY_URL_CODEC_H
#define TINY_URL_CODEC_H

/* Turns long addresses into short ones and back. Release it with tiny_url_free. */
typedef struct TinyUrl TinyUrl;

TinyUrl *tiny_url_create(void);
/* Returns a short address for long_url; the caller frees it. */
char *tiny_url_encode(TinyUrl *t, const char *long_url);
/* Returns the long address for one that tiny_url_encode returned; it belongs to t. */
const char *tiny_url_decode(const TinyUrl *t, const char *short_url);
void tiny_url_free(TinyUrl *t);

#endif
