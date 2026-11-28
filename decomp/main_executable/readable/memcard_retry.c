/*
 * memcard_retry.c -- the memory-card retry wrappers of the Main Executable (MemCard_ProbeRetry 80023D90,
 * MemCard_SaveRetry 80023E3C). CE's Title and Options code calls both (the OPTIONS save path, 800A25E0 / 800A26CC).
 *
 * DECOMPILED 2026-11-27 from the USA bytes, every instruction (decompilation batch 10, group M3), and PROVEN by
 * tools/prove_exe.py (tools/proof_units/exe_m3.py) beside the USA executable (BAG2CE 0), the CE prelink executable
 * (BAG2CE 1) and the disc's executable (BAG2CE 1, BAG2CE_LINKED 1). CE did not change their bytes (no CE block here).
 * The callees are memcard_save.c's MemCard_Probe 80023814 (0 ok, 1 unformatted, 2 no card; other values are
 * transient) and MemCard_Save 800239CC (0 ok).
 */
typedef unsigned int u32;

int MemCard_Probe(int port);                /* 80023814 */
int MemCard_Save(int port);                 /* 800239CC */

/* 80023D90 MemCard_ProbeRetry (Confirmed): up to six probes while the result is not 0, 1 or 2 (unsigned: -1 retries);
 * returns the last result. */
int MemCard_ProbeRetry(int port)
{
    int tries = 1, r;

    for (;;) {
        r = MemCard_Probe(port);
        if ((u32)r < 3)
            return r;
        if (!(tries++ < 6))
            return r;
    }
}

/* 80023E3C MemCard_SaveRetry (Confirmed by its body: MemCard_Save up to six times until it returns 0): returns 0 or
 * the last failure. */
int MemCard_SaveRetry(int port)
{
    int tries = 1, r;

    for (;;) {
        r = MemCard_Save(port);
        if (r == 0)
            return 0;
        if (!(tries++ < 6))
            return r;
    }
}
