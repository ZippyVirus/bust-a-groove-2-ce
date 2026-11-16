/*
 * pose_blend.c -- Pose_BlendMatrix 80012140 with its helpers Pose_LerpRow 800120CC and Pose_NormalizeRow 800122E0
 * (main executable; hand-written GTE assembly in retail).
 *
 * DECOMPILED from the retail USA bytes 2026-11-16 (notes/widescreen_perf_20261115, third session). Readable
 * representation; not built into the disc. Retail logic. In CE 800120CC-800123E7 is replaced by
 * tools/stage_speed/joint_blend.S (new code: the same GTE commands, operands and register writes in the same order,
 * so the same matrices, scratchpad bytes and GTE state; tools/test_stage_speed.py with tools/gte_model.py).
 *
 * Blends `count` rotation matrices between two poses: rows 1 and 2 are interpolated, re-orthogonalised with two
 * cross products and every row normalised. Every frame blends both dancers' keyframes (60 joints in a Comet match);
 * a clip change adds a crossfade (up to 122), which makes those frames the heavy ones
 * (runtime/blend_survey.py).
 */

typedef short s16;
typedef int s32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;      /* PsyQ; t[0] == 0x80000000 marks "no pose" */

#define SCRATCH ((s16 *)0x1F800000)
extern s16 g_RsqrtTable[];                  /* 80010000: 1/sqrt in 4.12 by the top bits of a squared length */

/* GTE operations used (PsyQ names): IR0/IR = mtc2 8..11, MAC = mfc2 25..27, D1..D3 = R11, R22, R33 */

/* 800120CC: out = (a * t + b * u) >> 12 on the GTE (GPF sf=1, then GPL sf=1); the result is stored as 3 halfwords */
static void Pose_LerpRow(const s16 a[3], const s16 b[3], s32 t, s32 u, s16 out[3])
{
    s32 i;
    for (i = 0; i < 3; i++)
        out[i] = (s16)((((a[i] * t) >> 12 << 12) + b[i] * u) >> 12);     /* GPF then GPL, MAC truncated to 16 */
}

/* 800122E0: v * rsqrt(|v|^2) with the table's precision; v is read as 16-bit (IR) */
static void Pose_NormalizeRow(s32 v[3])
{
    s32 sq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];   /* SQR sf=0 lm=1 (squares of 16-bit values) */
    s32 lz = Gte_LeadingBits(sq) & ~1;                  /* LZCS/LZCR */
    s32 shift = (31 - lz) >> 1;
    s32 n = lz >= 24 ? sq << (lz - 24) : sq >> (24 - lz);      /* 64..127 for a normal length */
    s32 r = g_RsqrtTable[n - 64];                       /* 80010000 + (n - 64) * 2 (reads below the table for 0) */
    v[0] = ((s16)v[0] * r) >> shift;                    /* GPF sf=0 with IR0 = r */
    v[1] = ((s16)v[1] * r) >> shift;
    v[2] = ((s16)v[2] * r) >> shift;
}

/* 80012140 */
void Pose_BlendMatrix(const MATRIX *a, const MATRIX *b, MATRIX *out, s32 t, s32 count)
{
    for (; count > 0; count--, a++, b++, out++) {
        s16 *r1 = &SCRATCH[3], *r2 = &SCRATCH[6];       /* 1F800006, 1F80000C */
        s32 x[3], y[3], z[3];

        if (a->t[0] == (s32)0x80000000)
            continue;
        Pose_LerpRow(a->m[1], b->m[1], t, 0x1000 - t, r1);
        Pose_LerpRow(a->m[2], b->m[2], t, 0x1000 - t, r2);
        /* OP sf=1 with the GTE's rotation diagonal set to row 1 (the caller's R11/R22/R33 saved and restored):
         * x = r1 x r2 >> 12, kept in the GTE's V0 (VXY0 = x[0], VZ0 = x[1], VXY1 = x[2]); then z = x x r1 >> 12 */
        Gte_Cross(r1, r2, x);
        Gte_Cross(x, r1, z);
        y[0] = r1[0]; y[1] = r1[1]; y[2] = r1[2];
        Pose_NormalizeRow(y);
        out->m[1][0] = y[0]; out->m[1][1] = y[1]; out->m[1][2] = y[2];
        Pose_NormalizeRow(z);
        out->m[2][0] = z[0]; out->m[2][1] = z[1]; out->m[2][2] = z[2];
        Pose_NormalizeRow(x);                           /* x read back from VXY0 / VZ0 / VXY1 */
        out->m[0][0] = x[0]; out->m[0][1] = x[1]; out->m[0][2] = x[2];
    }
}
