# Command-mode mapping recommendation

Research/design only, 2026-10-28. No game bytes or mapping settings changed.

Later implementation update: Controller Remap now saves separate P1/P2
shoulder layouts with version 2 and no Default dropdown entry. Reset to Default
is the only UI operation that restores native bindings. The two-byte shared
storage discussion below describes the earlier implementation; +0x92/+0x93 of
the serialized save tail now hold P2. Per-mode overrides and additional physical
Triangle/Square source rows remain a design recommendation, not implemented.
See `notes/controller_remap_players_20261028/HANDOFF.md`.

## Verified inputs

Live Ghidra Main 8004EDAC..8004EDCB:

* Final/judgement mask by command configuration: 006A, 00FA, F060.
* Preliminary accepted-input mask at 8004EDB4: F06A, F0FA, F060.
* Normal/Mix action sequences at 8004EDBC/C0: 0008 (R1), 0002 (R2).
* Easy action sequences at 8004EDC4/C8: 0020 (Circle), 0040 (Cross).

PadJudge_ReadBar 80011C3C, preliminary recognizer 80011758, and final
recognizer 80011A04 apply the active side's command mode from
8005FBBC+side. Normal/Mix/Easy configuration indices 0/1/2 are corroborated
by the saved Heat command-list export: config 0 has arrows and Circle/Cross;
config 1 adds Triangle/Square; config 2 contains arrows only. Masks exclude
Triangle (0010) and Square (0080) in configurations 0 and 2 and include them
in configuration 1. This filtering is global to the recognizer, not a
character-specific preference.

Thus Triangle/Square can be extra physical mapping sources in Normal and
Easy. They are required native dance inputs in Mix. Circle/Cross remain
required dance inputs in Normal/Mix and action inputs in Easy. The shared
shoulder implementation already resolves Jammer/Dodge by each side's mode.

## Recommendation: shared defaults with per-mode overrides

Use one shared shoulder layout as the default, with optional Normal, Mix and
Easy override profiles. Initialize every override to inherit shared settings.
Do not require the player to configure the same four shoulders three times.

Normal and Easy profiles additionally expose Triangle and Square as optional
sources, defaulting to native/unused. Mix keeps them assigned to its dance
inputs. Full face-button reassignment in Mix would require a complete binding
system, prompt translation and reachability checks, outside auxiliary remapping.

Mappings store logical actions. Jammer and Dodge resolve through the active
mode. A shared profile offers the actions valid across modes: Jammer, Dodge,
four dance directions, Default and Unused. Mode-specific dance face targets
are exposed on the appropriate per-mode page: Circle/Cross in Normal and all
four in Mix. Easy has no face-button dance targets. Avoid offering an output
that the recognizer ignores, or silently turning a requested dance face input
into Easy's attack/dodge action. Existing raw-face shared settings would need
an explicit migration policy before this design is implemented.

UI: PROFILE = SHARED / NORMAL / MIX / EASY. Mode profiles offer USE SHARED
SHOULDERS, enabled by default; disabling it copies the shared layout so the
player edits a complete starting point. Triangle/Square rows appear in Normal
and Easy; in Mix they can be shown as fixed DANCE INPUT or omitted. Preserve
the existing retail icons, native popup animations, confirm/cancel behavior,
and unchanged raw menu controls.

Resolve the profile independently for each side in VS, because the two
players can select different command modes. Per-player saved layouts are a
separate optional feature, not necessary to implement per-mode resolution.

The current two saved bytes are fully occupied by the four shared shoulder
nibbles. Overrides and extra sources need additional versioned save storage
and migration. Do not borrow character flags, pool bytes or ranking storage.

This is a design recommendation. A strict single profile is simpler but
cannot express useful spare-face-button mappings independently by mode.
Three independent mandatory profiles add repeated setup and accidental drift;
inheritance keeps the default predictable while allowing deliberate exceptions.
