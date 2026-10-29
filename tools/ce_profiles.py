"""Canonical names for CE build profiles, including historical receipts."""


def normalize_experiments(names):
    """The former Frida profile now contains the complete community additions."""
    return list(dict.fromkeys('community' if name == 'frida' else name for name in names))
