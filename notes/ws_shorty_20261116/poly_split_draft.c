/* poly_split.c -- NEW CE CODE (2026-11-17), not original game logic.
 *
 * CE_PolySplit_Bands: with WIDESCREEN on, draw the parts of GPU-oversized polygons that fall in the edge bands.
 *
 * The PS1 GPU drops a triangle whose vertices span more than 1023 pixels across or 511 down (a quad is two
 * triangles, v0 v1 v2 and v1 v2 v3, each tested on its own). Retail never splits polygons (the 32 mesh renderers
 * 80036230..8003804C only cull back faces), so near stage walls taller than 511 pixels are simply not drawn. At 4:3
 * those polygons lay outside the picture or were missing there too; with WIDESCREEN on the wider view brings some of
 * them into the edge bands (buffer x 0..63 and 448..511), where the ground behind shows through ("green wedges" in
 * Shorty's tunnel, notes/ws_shorty_20261116/HANDOFF.md).
 *
 * Runs once a frame after the stage objects are queued (the stage's post-draw hook). Walks this frame's main ordering
 * table; for every polygon command with a dropped triangle that has no vertex at the GTE's +-1024 clamp and that
 * reaches an edge band, it queues, right after the polygon's own packet:
 *   a drawing-area packet limited to that band, the triangle split into GPU-sized pieces (only pieces that reach the
 *   band), and, after the last band, a packet restoring the frame's drawing area.
 * The 4:3 part of the picture is therefore exactly retail (a dropped polygon stays missing there, as in retail: some
 * of them would cover the whole picture), and only the bands gain what the GPU would have drawn without its size
 * limit. Pieces are triangles of the same kind (the quad bit cleared): same texture page, CLUT, semi-transparency
 * and shading; vertex positions, texture coordinates and colours of split points are edge midpoints.
 * Packet memory comes from g_PrimNext (this frame's 0x4B80-byte buffer; it stops when the buffer would overflow).
 *
 * Addresses are Studio (pre-relink) addresses; the build's relinker moves the lui groups that name globals.
 * Only .text is installed: no initialised data, no library calls.
 */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define WS_SAVE     (*(volatile u8 *)0x8004F6E1)     /* g_Save + 0x91, bit 7 = WIDESCREEN */
#define PRIM_NEXT   (*(u32 * volatile *)0x80052E10)  /* g_PrimNext */
#define PARITY      (*(volatile s32 *)0x8005E7C8)    /* g_FrameParity */
#define ORDER_TABLE (*(u32 * volatile *)0x8006EE88)  /* g_OrderingTable: 0x1001 entries from [-1], head [0xFFF] */
#define DRAW_ENV    0x8005E6D0                       /* g_DrawEnv[2], 0x5C each; clip RECT at +0 */
#define PRIM_BUF    0x80080BA8                       /* two 0x4B80-byte packet buffers */
#define PRIM_SIZE   0x4B80
#define BAND        64                               /* edge band width in buffer pixels */
#define POOL        20                               /* vertices: 4 of the polygon + split points */
#define STACK       8                                /* triangles waiting */

typedef struct {
    u32 *next, *limit;      /* packet allocator; limit keeps 3 words for the drawing-area restore */
    u32 *prev;              /* packet the next one is linked after */
    u32 code, clut, tpage;  /* triangle GP0 code (quad bit cleared), high halves of the first two texture words */
    s32 x0, x1, h;          /* band (buffer x x0..x1) and picture height */
    s32 n;                  /* vertices in the pool */
    s32 x[POOL], y[POOL];   /* screen position */
    u32 u[POOL], v[POOL];   /* texture coordinates */
    u32 c[POOL];            /* colour (low 24 bits) */
} Ctx;

/* One packet of n words linked after k->prev (or 0 when the buffer is full). */
static u32 *queue(Ctx *k, u32 n)
{
    u32 *p = k->next;
    if (p + n + 1 > k->limit)
        return 0;
    k->next = p + n + 1;
    p[0] = (n << 24) | (k->prev[0] & 0xFFFFFF);
    k->prev[0] = (k->prev[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    k->prev = p;
    return p + 1;
}

/* Bounding box of pool triangle (a, b, c): box[0..3] = x min, x max, y min, y max. */
static void bounds(const Ctx *k, int a, int b, int c, s32 *box)
{
    int t[3], i;
    t[0] = a; t[1] = b; t[2] = c;
    box[0] = box[1] = k->x[a];
    box[2] = box[3] = k->y[a];
    for (i = 1; i < 3; i++) {
        s32 x = k->x[t[i]], y = k->y[t[i]];
        if (x < box[0]) box[0] = x;
        if (x > box[1]) box[1] = x;
        if (y < box[2]) box[2] = y;
        if (y > box[3]) box[3] = y;
    }
}

/* Which edge bands (1 left, 2 right) a triangle the GPU drops reaches; 0 when the GPU draws it, or when a vertex
 * sits at the GTE's +-1024 clamp (its true position is unknown). */
static u32 dropped(const Ctx *k, int a, int b, int c)
{
    s32 box[4];
    bounds(k, a, b, c, box);
    if (box[1] - box[0] <= 1023 && box[3] - box[2] <= 511)
        return 0;
    if (box[0] == -1024 || box[1] == 1023 || box[2] == -1024 || box[3] == 1023)
        return 0;
    return (box[0] < BAND) | (box[1] >= 512 - BAND) << 1;
}

static s32 iabs(s32 a) { return a < 0 ? -a : a; }

/* Edge length with y counted double (the GPU allows half as much height as width). */
static s32 edge(const Ctx *k, int a, int b)
{
    s32 dx = iabs(k->x[a] - k->x[b]), dy = 2 * iabs(k->y[a] - k->y[b]);
    return dx > dy ? dx : dy;
}

/* Split pool triangle (a, b, c) by bisecting its longest edge until each piece fits the GPU; queue the pieces
 * that reach the band. Stops quietly when the pool, the stack or the packet buffer is full. */
static void split(Ctx *k, int a, int b, int c)
{
    u8 st[STACK][3];
    int sp = 1;
    k->n = 4;
    st[0][0] = a; st[0][1] = b; st[0][2] = c;
    while (sp) {
        u8 *t = st[--sp];
        s32 box[4];
        int i, m;
        bounds(k, t[0], t[1], t[2], box);
        if (box[1] < k->x0 || box[0] > k->x1 || box[3] < 0 || box[2] >= k->h)
            continue;                                   /* nothing of it in the band */
        if (box[1] - box[0] <= 1023 && box[3] - box[2] <= 511) {
            u32 tex = k->code & 4, shade = k->code & 0x10, *w;
            w = queue(k, 4 + (tex ? 3 : 0) + (shade ? 2 : 0));
            if (!w)
                return;
            *w++ = k->code << 24 | k->c[t[0]];
            for (i = 0; i < 3; i++) {
                int j = t[i];
                if (shade && i)
                    *w++ = k->c[j];
                *w++ = (k->x[j] & 0xFFFF) | k->y[j] << 16;
                if (tex)
                    *w++ = k->u[j] | k->v[j] << 8 | (i == 0 ? k->clut : i == 1 ? k->tpage : 0) << 16;
            }
            continue;
        }
        if (sp + 2 > STACK || k->n >= POOL)
            continue;
        /* rotate so that t[0]-t[1] is the longest edge and t[2] the opposite vertex */
        {
            s32 e0 = edge(k, t[1], t[2]), e1 = edge(k, t[0], t[2]), e2 = edge(k, t[0], t[1]);
            if (e0 >= e1 && e0 >= e2) { i = t[0]; t[0] = t[1]; t[1] = t[2]; t[2] = i; }
            else if (e1 > e2) { i = t[1]; t[1] = t[2]; t[2] = i; }
        }
        m = k->n++;
        k->x[m] = (k->x[t[0]] + k->x[t[1]]) >> 1;
        k->y[m] = (k->y[t[0]] + k->y[t[1]]) >> 1;
        k->u[m] = (k->u[t[0]] + k->u[t[1]]) >> 1;
        k->v[m] = (k->v[t[0]] + k->v[t[1]]) >> 1;
        k->c[m] = ((k->c[t[0]] & 0xFEFEFE) >> 1) + ((k->c[t[1]] & 0xFEFEFE) >> 1);
        st[sp + 1][0] = m; st[sp + 1][1] = t[1]; st[sp + 1][2] = t[2];   /* (m, t1, t2) */
        t[1] = m;                                                        /* this slot: (t0, m, t2) */
        sp += 2;
    }
}

/* Drawing-area packet: buffer x x0..x1, the whole picture height of the env's clip. */
static void area(Ctx *k, const s16 *clip, s32 x0, s32 x1)
{
    u32 *a = queue(k, 2);
    a[0] = 0xE3000000 | ((clip[0] + x0) & 0x3FF) | (clip[1] & 0x3FF) << 10;
    a[1] = 0xE4000000 | ((clip[0] + x1) & 0x3FF) | ((clip[1] + clip[3] - 1) & 0x3FF) << 10;
}

void CE_PolySplit_Bands(void)
{
    Ctx k;
    s16 *clip;
    u32 *p;
    s32 par;

    if (!(WS_SAVE & 0x80))
        return;
    par = PARITY;
    clip = (s16 *)(DRAW_ENV + (par ^ 1) * 0x5C);        /* the env this OT is drawn with */
    k.next = PRIM_NEXT;
    k.limit = (u32 *)(PRIM_BUF + PRIM_SIZE + par * PRIM_SIZE) - 3;
    k.h = clip[3];

    for (p = ORDER_TABLE + 0xFFF;;) {
        u32 tag = p[0], *w = p + 1, *end = w + (tag >> 24), *after = p;
        while (w < end) {
            u32 c = w[0] >> 24, quad, tex, shade, size, v, any, *s;
            if ((c & 0xE0) != 0x20)
                break;                                  /* not a polygon: leave the rest of the packet */
            quad = c & 8; tex = c & 4; shade = c & 0x10;
            size = 1 + (quad ? 4 : 3) * (tex ? 2 : 1) + (shade ? (quad ? 3 : 2) : 0);
            if (w + size > end)
                break;
            s = w + 1;
            for (v = 0; v < (quad ? 4u : 3u); v++) {
                k.c[v] = (v && shade ? *s++ : w[0]) & 0xFFFFFF;
                k.x[v] = (s16)*s; k.y[v] = (s32)*s >> 16; s++;
                if (tex) { k.u[v] = *s & 0xFF; k.v[v] = (*s >> 8) & 0xFF; s++; }
            }
            any = dropped(&k, 0, 1, 2);
            if (quad)
                any |= dropped(&k, 1, 2, 3) << 2;      /* bits 2/3: the quad's second triangle */
            if (any) {
                u32 b;
                k.prev = after;
                k.code = c & ~8u;
                k.clut = w[2] >> 16;
                k.tpage = w[shade ? 5 : 4] >> 16;
                for (b = 1; b <= 2; b++) {
                    if (!(any & (b | b << 2)))
                        continue;
                    k.x0 = b == 1 ? 0 : 512 - BAND;
                    k.x1 = k.x0 + BAND - 1;
                    if (k.next + 3 > k.limit)
                        break;
                    area(&k, clip, k.x0, k.x1);         /* drawing area = this band */
                    if (any & b)
                        split(&k, 0, 1, 2);
                    if (any & b << 2)
                        split(&k, 1, 2, 3);
                }
                if (k.prev != after) {                  /* restore the frame's drawing area (reserved words) */
                    k.limit += 3;
                    area(&k, clip, 0, clip[2] - 1);
                    k.limit -= 3;
                }
                after = k.prev;
            }
            w += size;
        }
        tag &= 0xFFFFFF;
        if (tag == 0xFFFFFF)
            break;
        p = (u32 *)(0x80000000 | tag);
    }
    PRIM_NEXT = k.next;
}
