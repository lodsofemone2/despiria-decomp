/* sound.h -- sound effect ids and notes (hand-written; NOTES.md "Sound").
 * No sound-module struct is traced yet: its state lives in BSS words listed in
 * config/data_symbols.csv (module "sound") and the SDK driver structures (ac.h / am.h,
 * cri_adxt.h for BGM). Prototypes are in functions.h under "sound". */
#ifndef DESPIRIA_SOUND_H
#define DESPIRIA_SOUND_H

#include "types.h"

#define SE_CURSOR       0x80 /* (a) NOTES.md */
#define SE_CONFIRM      0x81 /* (a) */
#define SE_CANCEL       0x82 /* (a) */
#define SE_BUZZER       0x83 /* (a) decomp-notes-synth.md: "Memory full" / map item missing */
#define SE_BATTLE_START 0x85 /* (a) */

#endif /* DESPIRIA_SOUND_H */
