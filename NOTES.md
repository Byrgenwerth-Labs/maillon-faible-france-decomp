# Notes

## Status, 2026-12-25

| | Functions | Bytes |
|---|---|---|
| in the game | 259 | 308,532 |
| of these the movie player, `-O2` | 94 | 15,016 |
| the finished European source, with this release's headers, matches | 220 | 97,932 |
| machine drafts, untouched, match | 156 of 165 | 214,536 |
| **finished, in `src/`** | **259** | **308,532 (100%)** |

- All 30 files and the header defs.h are complete, constants and variables included. `rules` has no [match] finding and 62 advisory ones, the same as for the European release: 47 of names that the debug info doesn't have, or has and we
  don't (R7), 9 of inline assembly (R18), 5 of R17 (four `volatile` and the `if (0)`) and one of a function's place in its file (R15).
- There are no drafts for the movie player. `??` marks 207 things in the others.
- Mistakes planted in the finished `src/` (`mutate -s src -n 2 -r 81`): 440 tried, 17 of them didn't compile, 420 were noticed and 3 not. All 3 are `while (2)` for `while (1)`, which gives the same code: once in defMain, and in both rounds
  in tabled_question_error.

## What differs from the European release

[The Weakest Link](https://github.com/lemiur/weakest-link-europe-decomp) (SLES-50503, 10 September 2001) was compiled three months earlier from the same files. 246 functions are in both, 226 of them with the same size.

- **New here (13):** LIGHT_BitsRGB, LIGHT_CharacterRGB, LIGHT_DetermineGameStatus, LIGHT_DetermineNewLightValues, LIGHT_HalfLightCharacter, LIGHT_HalfLightPod, LIGHT_LightBeamsCalcAnim, LIGHT_LightBeamsRGB, LIGHT_ReadScript,
  LIGHT_TopLightBeamsCalcAnim, LIGHT_TopLightBeamsRGB (light.c), FONT_WriteNumberStringFlash (font.c) and SS_CalculateVBOffset (SS_Sound.c). LIGHT_CalculateStudioAmb is gone.
- **Texts:** they are French, and most of them stand in one table, `game_text` of `code/unnamed/unit018.c`. The European release has them in the code.
- **The same in both:** the ten files of the movie player.

## Odd forms

Each stands only where the instructions show it. They are the same in the European release.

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

## The compiler

Sony's 2.9-991111 with `-O0 -g -G8`, and `-O2` for the ten files of the movie player: the settings of the European release. All 259 functions match with them. The European project's NOTES.md has the comparison with other releases of the
compiler.

`docs/idioms.md`, first section, says which C gives which instructions.

## Mistakes of the original

They are kept, and 16 places are marked: `grep -rn "BUG:" src`. Two that matter most:

- **SS_PlayStream, SS_PlaySoundFX and SS_PlaySoundFX_NOPAUSE** (SS_Sound.c) search ADPCM_FileNames for a name without a limit that fits: for an unknown name the search goes on behind the end of the list.
- **viBufAddDMA** (vibuf.c) doesn't give its semaphore back when the channel is stopped, so the next wait for it never returns.

## Not checked

- Nothing was run. What the game does on screen comes from reading the code.
- The prototypes in `library.h` were written from knowledge of the libraries, and nu2's from the calls. A match confirms the number of parameters and their kind, not more.
- Nine places in the source are marked `guess`: six about the commands of the sound driver (SS_Sound.c), and one each about Anne's animations (light.c), a narrow gap in numbers (font.c) and viBufGetTs (vibuf.c).
- `match -l` lists 193 notes on structure in 44 functions: the recorded lines suggest another form of the source there. 178 of them are about braces, such as `else { if` for `else if`, or an early `return`. The bytes don't decide between the
  forms.
- The disc's other files weren't looked at.
