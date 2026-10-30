# Motion and colour-preserving coverage math

`a` is elapsed native XA-clock ticks since the accepted native judgment, about
60 ticks per second. `i` is particle index 0..5. All computations in the game
use integer/fixed-point arithmetic and the existing 4096-entry sine table.

## Eased outward motion

Let `p = min(a,32)`, `u = p/32` and `S(u) = 3*u^2 - 2*u^3`.

    r(a) = 32*S(u)
    S'(u) = 6*u*(1-u)

The radial speed is zero at the beginning and end of the outward movement.
The maximum radius is 32 native X pixels, reached after about 535 ms. The exact
integer radius used by the game is:

    r = floor(p*p*(48-p)/512)

Rotation continues while the shapes disappear:

    theta_i(a) = 2*pi*(i/6 + a/64)
    x_i = x0 + r*sin(theta_i)
    y_i = y0 + (r/2)*cos(theta_i)

The six starts are about 60 degrees apart. The rotation period is about 1.07 s.
The native implementation uses phase `(64*a + 682*i) & 4095`, so angular
positions are quantized slightly. X uses a >>12 sine product, and Y uses >>13.
The Y factor compensates approximately for the game's non-square pixels.
After a=32 the radius stays constant and the particles continue rotating.

## Fixed colour and shrinking coverage

The palette is constant, with one or two RGB channels at 255 and the others at
127. `C_i(a) = C_i(0)`. There is no RGB multiplication toward black. Native HUD
panels can still occlude/tint an effect behind them through their own blending.

Each particle has a different ending tick:

    L_i = 36 + 2*i
    d_i(a) = clamp(ceil((L_i-a)/4), 0, 3)

The pixel shape changes with d:

| d | Shape | Visible pixels |
|---|---|---|
| 3 | Rounded 4x3 dot, two overlapping rectangles | 8 |
| 2 | 2x2 dot | 4 |
| 1 | 1x1 dot | 1 |
| 0 | Not emitted | 0 |

Thus the area shrinks while the surviving pixels retain their bright colour.
This is a geometric/coverage fade, not continuous per-pixel alpha. Native pixel
resolution makes the size changes discrete. Their two-tick offsets spread the
endings roughly 33 ms apart: about 600, 633, 667, 700, 733 and 767 ms. Combined
coverage decreases in small steps instead of all six disappearing together.

## Timing-line height

The timing-line X position still comes directly from the native input lookup.
Only its height changes. Rounded to native pixels, the total height is:

    a < 24: H = 6 + round(sin(pi*a/16)*(24-a)/4)
    a >=24: H = round((48-a)/4)

The first part is a damped sine bounce that settles over about 400 ms. The second
part contracts the line over the following 400 ms. The source uses the native
sine table and shifts rather than floating-point sine. Six gradient segments
partition H with floor(H*j/6) boundaries. A segment can reach zero height near
the end, gradually reducing visible area without darkening its RGB endpoints.

Red/yellow ordinary inputs keep their shorter 15-tick lifetime. Their RGB is
also fixed; height is `3-floor(a/5)` until age 15, then they are hidden.

## Ordering and bounds

The native top ordering table contains exactly four entries. All timing
primitives use its existing back slot 3. They are emitted after their command
panel; the prepended list plays in reverse, so timing draws behind that panel.
The normal popups in slots 1/2 also draw above it. The regression suite checks
this exact linked-list order and guards the word after the four-entry table.
