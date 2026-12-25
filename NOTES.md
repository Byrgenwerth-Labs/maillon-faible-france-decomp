# Notes

## Status, 2026-12-25

| | Functions | Bytes |
|---|---|---|
| in the game | 247 | 299,980 |
| of these the movie player, `-O2` | 94 | 15,016 |
| machine drafts, untouched, match | 144 of 153 | 200,184 |
| **finished, in `src/`** | **247** | **299,980 (100%)** |

- All 30 files and the header defs.h are complete, constants and variables included. `rules` has no [match] finding and 62 advisory ones: 47 of names that the debug info doesn't have, or has and we don't (R7), 9 of inline assembly
  (R18), 5 of R17 (four `volatile` and the `if (0)`) and one of a function's place in its file (R15).
- There are no drafts for the movie player. `??` marks 201 things in the others.
- Mistakes planted in the finished `src/` (`mutate -s src -n 2 -r 81`): 418 tried, 8 of them didn't compile, 405 were noticed and 5 not. Each of the 5 was read, and none is a hole: `while (2)` for `while (1)` in defMain and, in both rounds, in
  tabled_question_error; `sizeof(SS_backup_senddata)` for `sizeof(senddata)`, which has the same size, in SOUND_SIFTransfer; and two exchanged `case` labels with the same statement in insert_number.

## Odd forms

Each stands only where the instructions show it. They are the same in the French release.

1. **A declaration of its own in one file.** abuse.c uses SI_temp with 16 bits (`sh`, `lh`), though ingame.c defines an int. ingame2.c uses begin_fade and Playing_Mpeg with 32 bits (`sw`, `lw`), though ingame.c defines shorts.
   `OTHER_TYPE` in `tools/extract.py` lists the three. globals.h gives a file its own declaration when it defines ABUSE_C or INGAME2_C before its includes; without that the compiler rejects the second type. It has a consequence in the
   game: a store of begin_fade in ingame2.c also reaches the variable behind it. That place is marked `BUG:`.
2. **`(VARIPTR) (void *) &multi_scene_buffer[4106899]`** in the 40 calls of NuGScnRead in INIT_Init_Permanent_Structures: a cast to a union, which is GNU C. The original passes the union by value (`lui`, `addiu`, then
   `move a1,v0`). Of five forms only this one gives that.
3. **`if (0) { }`** in FRONTEND_FrontEnd: a jump to the next statement, with a line of its own and no `if` before it. A statement in the braces would leave its code. `rules` lists it as advisory.
4. **`volatile` in the movie player** for what its interrupt handlers change: `write` and `count` of VoBuf, and `isCountVblank`, `vblankCount`, `oddeven` and `handler_error` of disp.c. The debug info doesn't record `volatile`. The
   evidence stands at each declaration (`VOLATILE` and `VOLATILE_GLOBALS` in `tools/extract.py`). `frd` must stay plain: with a volatile one endDisplay no longer matches.
5. **The local `isPaused` in readMpeg.** It is 0 and never set, and this build doesn't record it. WarJetz, another PlayStation 2 game, has the same player unoptimised and records it, with the same loop condition. The compiler writes
   no record for it here either when this source is compiled with `-O2 -g`.
6. **Empty tests:** an `if` and an `else` in INGAME_InGame (ingame.c), and an `else` each in determine_question_validation and determine_answer_validation (weaklnk2.c) have the comment `nothing under this test in the release`. The original
   has the test of the first and the jump over each of the others, and they lead to the next statement.

## Names that aren't in this debug info

The movie player is optimised, and the compiler leaves no record of a local that it got rid of. So 33 locals have names from other games with the same player, whose debug info does record them: the eight of setImageTag (disp.c), such as
`dsax` and `xdir`, are those of [MTV Music Generator 2](https://github.com/lemiur/mtv-music-generator-2-europe-decomp), and the other 25 those of WarJetz. Three small inline functions left lines but no names: `IsPtsInRegion` (vibuf.c) is
called so in both games, and `DmaAddr` and `UncAddr` (header/defs.h) in WarJetz. That these were the names here, too, is likely but not proven. `rules` lists all of them as advisory (R7).

## The debug info

- **Source names.** The compiler was given preprocessed files, so the first record of each unit is a temporary name (`.i`). The real name comes from the first N_SOL record. One unit has none, only variables: `code/unnamed/unit018.c`, 018
  being its place in the link order.
- **Folders.** The game was compiled in `C:\TWL_PS2\test3`, with `code\` and `header/`. `game_source` in `tools/game.h` and in `tools/stabs.py` takes that prefix away.
- **nu2** left the names of its functions and all of its types, because the game's files include its headers. Its prototypes aren't recorded. `include/library.h` has those that the game needs, from the registers that the calls fill.

## The French release

[Le Maillon Faible](https://github.com/lemiur/maillon-faible-france-decomp) (SLES-50709, 7 December 2001) was compiled from a later state of the same files. It has 246 of the 247 functions, 226 of them with the same size, and 13 more.
Only LIGHT_CalculateStudioAmb is gone there. The movie player's ten files are the same in both.

## The compiler

Sony's 2.9-991111 with `-O0 -g -G8`. The same drafts with each release at hand:

| Release and flags | Drafts that match | That the first one misses |
|---|---|---|
| **2.9-991111, `-G8`** | **144** | |
| 2.9-991111-01, `-G8` | 131 | 0 |
| 2.9-991111a, `-G8` | 131 | 0 |
| 2.9-990721, `-G8` | 129 | 0 |
| 2.9-991111, `-G0` | 82 | 0 |

The movie player has `-O2`: all 94 functions of its ten files match with it. It looks like Sony's sample movie player, because its file and function names are the sample's.

`docs/idioms.md`, first section, says which C gives which instructions.

## Mistakes of the original

They are kept, and 19 places are marked: `grep -rn "BUG:" src`. Two that matter most:

- **SS_PlayStream, SS_PlaySoundFX and SS_PlaySoundFX_NOPAUSE** (SS_Sound.c) search ADPCM_FileNames for a name without a limit that fits: for an unknown name the search goes on behind the end of the list.
- **viBufAddDMA** (vibuf.c) doesn't give its semaphore back when the channel is stopped, so the next wait for it never returns.

## Not checked

- Nothing was run. What the game does on screen comes from reading the code.
- The prototypes in `library.h` were written from knowledge of the libraries, and nu2's from the calls. A match confirms the number of parameters and their kind, not more.
- Eight places in the source are marked `guess`: six about the commands of the sound driver (SS_Sound.c), one about Anne's animations (light.c) and one in viBufGetTs (vibuf.c).
- `match -l` lists 201 notes on structure in 40 functions: the recorded lines suggest another form of the source there. 186 of them are about braces, such as `else { if` for `else if`, or an early `return`. The bytes don't decide between the
  forms.
- The disc's other files weren't looked at.
