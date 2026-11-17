import sys
sys.path.insert(0, __file__.rsplit('\\', 1)[0] if '\\' in __file__ else __file__.rsplit('/', 1)[0])
from edit_util import sub

A = 'decomp/robo1/overlay/robo1_attack.c'
sub(A, '''    case 3:
        S.active = 0;
        if (slot_busy(S.voice[0]) && slot_id(S.voice[0]) == SFX_RINGS)
            Sfx_StopSlot(S.voice[0]);
        break;
    }
}''', '''    case 3:
        S.active = 0;
        /* BAG1 (801DAF88) stops only the rings: its dodge always falls in phase 1. NEW CE 2026-11-16 (user report
         * "When an opponent parries Robo Z's 1st groove attack, the sound effect continues playing over and over"):
         * a reflected volley is judged a bar after the parry, in phase 2 or 3, when the looping cylinder hum
         * (SFX_CYLINDER) or sparks crackle (SFX_SPARKS) already plays, and update_draw (their only stops) never runs
         * again once inactive. stop_sounds() stops each slot only while it still holds that sound, so BAG1's
         * phase-1 dodge stops the same one slot as before. */
        stop_sounds();
        break;
    }
}''')
sub(A, '''    S.calls = 0;
    S.reflected = 0;
    S.R.armed = 0;
}''', '''    S.calls = 0;
    S.reflected = 0;
    S.R.armed = 0;
    stop_sounds();                                /* NEW CE 2026-11-16: no looping sound outlives the effect */
}''')
print('ok')
