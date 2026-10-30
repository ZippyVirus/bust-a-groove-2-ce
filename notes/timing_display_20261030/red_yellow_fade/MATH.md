# Red/yellow hold and fade

The ordinary marker is a fixed 2 by 3 native-pixel rectangle at its input-derived X and gauge Y. Its geometry does not change during its lifetime.

Let a be elapsed native XA clock ticks since this input or accepted result:

- a = 0..8: channel level L = 255.
- a = 9..23: L = 16(24-a), decreasing from 240 to 16.
- a >= 24: emit no marker packet.

Red RGB is (L,0,0); yellow is (L,L,0). This fades brightness using opaque PS1 tiles, rather than fractional alpha. The source hue stays red or yellow, with no bottom-to-top clipping. At roughly 60 ticks per second, the hold lasts 150 ms and the remaining fade 250 ms. Render frames can skip ages; age advances by elapsed XA clock ticks, not by draw calls.

The recent-input age now saturates at 24 rather than 15, so the new fade reaches its end. Award age still saturates at 48 for JUST. A new final input still replaces prior feedback immediately.

The rainbow and six particles retain their accepted equations and geometry. An exact regression reference records 36 GPU packet/state cases from the accepted implementation before this edit, for both sides, PARTIAL/FULL modes and ages 0,2,8,16,24,32,38,44,48.
