# Ending subtitles: how they are drawn, and English options

> 2026-11-05: option 3 (hybrid) is implemented: English script -> CE MS Gothic ending font -> text pages,
> with re-laid sprite records and a CE bank-load schedule. See `notes/ending_english_20261105/HANDOFF.md`
> and `decomp/endings/README.md`.

2026-10-16. Research only (no patch). Static analysis plus TIM extraction; one page was
checked by eye (Heat 314/2).

## Finding: the subtitles are pre-drawn images

- No text script exists. Neither disc (exe or any BUST2.BIN item, compressed ones included)
  contains the dialogue as Shift-JIS, nor "FAMILY TV" / "DANCING HEROES". Overlay #3 never
  calls the resident font routine `0x8001F970`.
- Each character's texture banks (table `0x80099C24`, loaded by `0x80091F50`) hold 4bpp
  256x256 "text pages": 16 rows of 16 px, white text with a dark outline, one 16-colour
  palette; lines wrap mid-phrase across rows. Heat: subtitle pages 314/2, 315/0, 316/0,
  317/0, 318/0 (314/0 fire frames, 314/1 smoke, 319 face art). The English lines already
  shown (FAMILY TV PROGRAM!, DANCING HEROES!, JAMES SUNEOKA-!, BUST A MOVE!!) are drawn into
  the same pages.
- A slot-3 event (12 bytes; +4 x, +6 y, +8 type 4 = image, +9 image index, +0xA blend)
  draws image N of the character's list (`0x8009A1A0[character]`; entry = {rect group,
  count}). Each rect (16 bytes: descriptor, u, v, w, h, x/y offset) becomes one sprite;
  a line is 1-3 rects (e.g. Heat image 0 = 208x16 at u0 v0 of 314/2; image 20 = 48+256+48 px).
  Draw loop `0x800934F0-0x80093624`.
- Size: about 437 lines / 695 rects for 11 characters (Pander's list Unknown), about 48
  pages. Intro (~6) and outro (~7) lines repeat in every character's pages.
- The same files are byte-identical on the JPN disc, except USA 384 (Kitty-N bank 2).

## English options

1. Redraw the pages (feasible, no code): replace each text page with an English image of the
   same size, depth and palette; TIM sizes stay identical so no archive entry moves. Each
   English line must fit its rect widths, unless the rect records (plain overlay data) are
   regenerated.
2. Runtime text script with the game's font (possible, riskier): hook the type-4 image
   branch, look up (character, image) -> string, draw with `0x8001F970`. Needs new code
   space; the font page (VRAM 896,0) must survive the ending's texture loads (not checked);
   the fonts are small and ASCII-only (8x8 has lowercase); the lists live in four overlays.
3. Hybrid (recommended): keep an English text script as the source and have a build tool
   render it into the text pages (and regenerate rect records) offline. Editable like (2),
   no runtime code or VRAM risk like (1).

Scratch evidence from the research (not in the repo): extracted PNGs of Heat's pages and
contact sheets of all characters' banks, plus the parsing scripts.
