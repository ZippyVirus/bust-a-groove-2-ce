/*
 * lzb.h -- NEW CE (2026-11-27): in-place backward LZSS for BUST2.BIN entries. Not retail logic.
 * Shared by the PS1 loader (archive_dir.c) and the host encoder/tests (tools/lzb/lzb_host.c).
 *
 * Stored entry (all little-endian), read into the start of the caller's buffer:
 *     u32 magic 'LZB1' | u32 raw | u32 stream | raw bytes | stream bytes        (header 12 bytes)
 * The entry decodes to `size` bytes (the directory's size): bytes [0, raw) are the raw prefix, the rest comes
 * from the stream, which is read BACKWARD from its last byte while the output is written backward from `size`.
 * Tokens, in the order the decoder meets them: a control byte (bit 0 first; 1 = match), then per bit either
 * one literal byte, or a match: byte A, byte B (read in that order); distance = ((A & 0xF0) << 4 | B) + 1
 * (1..4096), length = (A & 15) + 3 (3..17), or 18 + the next byte when A & 15 == 15 (18..273). A match copies
 * from `distance` bytes ABOVE the write position (already decoded output).
 * In-place rule: the encoder picks `raw` so the write position never passes below the read position;
 * Lzb_Decode first moves the prefix to the buffer start (it then no longer overlaps the stream).
 */
#ifndef LZB_H
#define LZB_H
#define LZB_MAGIC 0x31425A4C              /* "LZB1" */
#define LZB_HEADER 12

static inline unsigned lzb_rd32(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

/* buf holds the stored entry at its start and has room for `size` bytes. Returns 0, or -1 if not an LZB entry. */
static inline int Lzb_Decode(unsigned char *buf, unsigned size)
{
    unsigned raw, stream, i;
    unsigned char *in, *end, *out;
    if (lzb_rd32(buf) != LZB_MAGIC)
        return -1;
    raw = lzb_rd32(buf + 4);
    stream = lzb_rd32(buf + 8);
    for (i = 0; i < raw; i++)                     /* prefix to its place: the header is consumed */
        buf[i] = buf[LZB_HEADER + i];
    end = buf + LZB_HEADER + raw;                 /* the stream's first byte */
    in = end + stream;                            /* one past its last byte */
    out = buf + size;
    while (in > end) {
        unsigned ctl = *--in, bit;
        for (bit = 0; bit < 8 && in > end; bit++, ctl >>= 1) {
            if (!(ctl & 1)) {
                *--out = *--in;
            } else {
                unsigned a = *--in, b = *--in, len = (a & 15) + 3, dist = ((a & 0xF0) << 4 | b) + 1;
                unsigned char *src;
                if ((a & 15) == 15)
                    len = 18 + *--in;
                src = out + dist;
                while (len--)
                    *--out = *--src;
            }
        }
    }
    return 0;
}
#endif
