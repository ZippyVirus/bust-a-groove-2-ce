/*
 * lzb_host.c -- NEW CE (2026-11-27): host encoder and in-place verifier for the LZB format
 * (decomp/main_executable/c_build/lzb.h, decoded on the PS1 by archive_dir.c). Built by tools/lzb.py.
 *
 *   lzb_host encode IN OUT   writes the stored entry and prints "0 raw stream stored"; prints "3 0 0 n" and writes
 *                            nothing when it would not save a whole sector
 *   lzb_host batch LIST      the same for every "IN OUT" line of LIST, one result line each
 *   lzb_host verify STORED ORIGINAL
 *                            decodes STORED in place in a buffer of the PS1 read's size (ORIGINAL's sectors x 2048,
 *                            the tail junk), exactly as Archive_PollRead does, and compares; exit 0 when identical
 *
 * Encoder: LZSS over the REVERSED data (the decoder writes backward), window 4096, lengths 3..273, hash chains with
 * one step of lazy matching. The raw prefix is the smallest that keeps the in-place rule (see lzb.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../decomp/main_executable/c_build/lzb.h"

#define WIN 4096
#define MAXLEN 273
#define HASH (1 << 15)
#define CHAIN 256

static unsigned char *load(const char *p, long *n)
{
    FILE *f = fopen(p, "rb");
    unsigned char *b;
    if (!f) { perror(p); exit(2); }
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc(*n + 1);
    if (fread(b, 1, *n, f) != (size_t)*n) { perror(p); exit(2); }
    fclose(f);
    return b;
}

typedef struct { int len, dist; } Match;
static int head[HASH], *prev;
static unsigned h3(const unsigned char *p) { return ((p[0] << 10) ^ (p[1] << 5) ^ p[2]) & (HASH - 1); }

static Match find(const unsigned char *r, long n, long k)
{
    Match m = {0, 0};
    int c, tries = CHAIN;
    if (k + 3 > n) return m;
    for (c = head[h3(r + k)]; c >= 0 && k - c <= WIN && tries--; c = prev[c]) {
        int l = 0, max = (int)(n - k < MAXLEN ? n - k : MAXLEN);
        while (l < max && r[c + l] == r[k + l]) l++;
        if (l > m.len) { m.len = l; m.dist = (int)(k - c); if (l == max) break; }
    }
    return m;
}

static void insert(const unsigned char *r, long n, long k)
{
    if (k + 3 <= n) { unsigned h = h3(r + k); prev[k] = head[h]; head[h] = (int)k; }
}

static int encode_file(const char *inpath, const char *outpath)
{
    long n, i, k = 0;
    unsigned char *src = load(inpath, &n), *r = malloc(n + 1), *T = malloc(n * 2 + 64);
    long tl = 0, ctlpos = -1, produced = 0, ntok = 0;
    long *tok_n = malloc(sizeof(long) * (n + 1)), *tok_L = malloc(sizeof(long) * (n + 1));
    long long *tok_min = malloc(sizeof(long long) * (n + 1)), runmin = 1LL << 60;
    int bits = 8;
    for (i = 0; i < n; i++) r[i] = src[n - 1 - i];
    prev = malloc(sizeof(int) * (n + 1));
    for (i = 0; i < HASH; i++) head[i] = -1;
    while (k < n) {
        Match m = find(r, n, k);
        insert(r, n, k);
        if (m.len >= 3 && k + 1 < n && find(r, n, k + 1).len > m.len + 1)
            m.len = 0;                                /* lazy: a better match starts at the next byte */
        if (bits == 8) { ctlpos = tl; T[tl++] = 0; bits = 0; }
        if (m.len >= 3) {
            int d = m.dist - 1, l = m.len;
            for (i = 1; i < l; i++) insert(r, n, k + i);
            T[ctlpos] |= (unsigned char)(1 << bits);
            T[tl++] = (unsigned char)(((d >> 4) & 0xF0) | (l >= 18 ? 15 : l - 3));
            T[tl++] = (unsigned char)(d & 0xFF);
            if (l >= 18) T[tl++] = (unsigned char)(l - 18);
            produced += l;
            k += l;
        } else {
            T[tl++] = r[k];
            produced += 1;
            k += 1;
        }
        bits++;
        /* bytes consumed minus bytes produced at this token's last write: the binding moment */
        if (tl - produced < runmin) runmin = tl - produced;
        tok_n[ntok] = produced; tok_L[ntok] = tl; tok_min[ntok] = runmin; ntok++;
    }
    /* Best cut t (the first n_t bytes of the reversed data are coded, the rest is the raw prefix): minimise
     * stored = 12 + (n - n_t) + L_t. A write of output byte w (1-based) lands at raw + n_t - w; it is safe when it
     * lands below the stream (n_t - w < 12: the old header/prefix room) or at/above the read position, i.e.
     * c_e - w_e >= 12 + L_t - n_t. Only writes with w <= n_t - 12 are constrained: the tokens up to the last one ending
     * there (prefix minimum) and, for a token that straddles it, its write at w = n_t - 12. */
    long best_t = -1, best = n, j = -1;
    for (i = 0; i < ntok; i++) {
        long limit = tok_n[i] - LZB_HEADER, need = LZB_HEADER + tok_L[i] - tok_n[i];
        long long have = 1LL << 60;
        while (j + 1 < ntok && tok_n[j + 1] <= limit) j++;
        if (j >= 0) have = tok_min[j];
        if (j + 1 <= i && limit > (j >= 0 ? tok_n[j] : 0)) {
            long long v = tok_L[j + 1] - limit;      /* the straddling token's last constrained write */
            if (v < have) have = v;
        }
        if (have >= need) {
            long stored = LZB_HEADER + (n - tok_n[i]) + tok_L[i];
            if (stored < best) { best = stored; best_t = i; }
        }
    }
    int rc = 0;
    if (best_t < 0 || (best + 2047) / 2048 >= (n + 2047) / 2048) {
        printf("3 0 0 %ld\n", n);
        rc = 3;
    } else {
        long L = tok_L[best_t], raw = n - tok_n[best_t];
        FILE *f = fopen(outpath, "wb");
        unsigned hdr[3] = {LZB_MAGIC, (unsigned)raw, (unsigned)L};
        fwrite(hdr, 4, 3, f);                         /* little-endian host */
        fwrite(src, 1, raw, f);
        for (i = L - 1; i >= 0; i--) fputc(T[i], f);  /* stored reversed: the decoder reads it backward */
        fclose(f);
        printf("0 %ld %ld %ld\n", raw, L, LZB_HEADER + raw + L);
    }
    free(src); free(r); free(T); free(tok_n); free(tok_L); free(tok_min); free(prev);
    return rc;
}

int main(int argc, char **argv)
{
    if (argc == 3 && !strcmp(argv[1], "batch")) {
        FILE *f = fopen(argv[2], "r");
        char a[1024], b[1024];
        if (!f) { perror(argv[2]); return 2; }
        while (fscanf(f, "%1023s %1023s", a, b) == 2) {
            encode_file(a, b);
            fflush(stdout);
        }
        fclose(f);
        return 0;
    }
    if (argc == 4 && !strcmp(argv[1], "encode"))
        return encode_file(argv[2], argv[3]);
    if (argc == 3 && !strcmp(argv[1], "decodebatch")) {   /* lines "STORED SIZE OUT": decode each in place */
        FILE *f = fopen(argv[2], "r");
        char a[1024], b[1024];
        long size;
        if (!f) { perror(argv[2]); return 2; }
        while (fscanf(f, "%1023s %ld %1023s", a, &size, b) == 3) {
            long sn;
            unsigned char *s = load(a, &sn), *buf = calloc(1, (size > sn ? size : sn) + 16);
            FILE *o;
            memcpy(buf, s, sn);
            if (Lzb_Decode(buf, (unsigned)size)) { fprintf(stderr, "%s: not LZB\n", a); return 1; }
            o = fopen(b, "wb");
            fwrite(buf, 1, size, o);
            fclose(o);
            free(s); free(buf);
        }
        fclose(f);
        return 0;
    }
    if (argc == 4 && !strcmp(argv[1], "verify")) {
        long sn, on, cap, i;
        unsigned char *s = load(argv[2], &sn), *o = load(argv[3], &on), *buf;
        cap = (on + 2047) / 2048 * 2048;
        if (sn > cap) { printf("stored larger than the read\n"); return 1; }
        buf = malloc(cap);
        for (i = 0; i < cap; i++) buf[i] = (unsigned char)(i * 131 + 7);   /* the rest of the read: junk */
        memcpy(buf, s, sn);
        if (Lzb_Decode(buf, (unsigned)on) || memcmp(buf, o, on)) { printf("MISMATCH\n"); return 1; }
        printf("ok\n");
        return 0;
    }
    fprintf(stderr, "usage: lzb_host encode IN OUT | batch LIST | verify STORED ORIGINAL\n");
    return 2;
}
