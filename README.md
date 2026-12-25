# Le Maillon Faible decompilation (France)

A byte-matching decompilation of **Le Maillon Faible (France)**, the French release of The Weakest Link, PlayStation 2, SLES-50709, 7 December 2001. The executable has debug info in stabs, so types, names, source files and lines are the originals.
Its source started as that of the finished European release, compiled three months earlier from the same files: https://github.com/lemiur/weakest-link-europe-decomp.

The game's own code was built unoptimised, and the ten files of its movie player with `-O2`. Traveller's Tales' library nu2 has names only, and isn't part of this project.

**Progress: done.** All 259 functions of the game's own code (308,532 bytes, 30 files) compile to the original's bytes, with all constants and variables.

NOTES.md says how the compiler was found, which odd forms the source has and why, and what isn't known.

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts that stand in its code are here, because the
source doesn't match without them: the menus, what the show says, its contestants, and in `frontend.c` the credits. They belong to their owners. This is an unofficial project, not connected with the game's
developer or publishers, nor with the television show.

## Setup

1. Put the disc's `SLES_507.09` in `orig/`. SHA-1: `048ec68d62468fabca76400e70ff099a27ac43bf`. With the European `SLES_505.03` beside it (The Weakest Link, SHA-1 `40dacd9cdbaa986c3a478d5e21f44dbb46d78ead`), `near` can compare the two; nothing else needs it.
2. Get `ee-gcc2.9-991111` from [decompme/compilers](https://github.com/decompme/compilers), in a folder of its name under `~/ps2-compilers`. For another place, change "compilers" in `config/toolchain.json`,
   or set `HH_COMPILERS` in both Windows and WSL. It is a Linux program. The scripts are written for Windows and run it in WSL; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 2,129 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `python tools/compare.py` must say `259 of 259 functions match`, and `wsl.exe -e build/bin/rules` must report 0 [match] findings.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

## Working on a function

```
python tools/show.py insert_number                      # prototype, locals, original source lines and instructions with names
python tools/show.py weaklnk2.c                         # a file's variables and functions, in order
python tools/compare.py --todo 20                       # the smallest functions still to do
python tools/compare.py                                 # the gate: build what changed and compare everything
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/draft insert_number                           # a first draft in C; also FILE.c, or all -o DIR
build/bin/match insert_number                           # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match code/weaklnk2.c                         # one line for each function in the file
build/bin/near insert_number                            # near-twins in this game, and in the releases of tools/near.conf
build/bin/rules                                         # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- Below a MATCH, `structure:` means that the bytes are right but the original was written in another form. Settle those that show another structure, such as an `else` or a value in a declaration, before a function is finished.
  Missing braces and line breaks are layout.
- `DECLARE` lines are about variables: size, contents, static or not. `CONSTANTS` lines, only from `compare.py`, are about the constants of a file as a whole.
- In a draft, `??` marks something it doesn't express. `bash tools/draft_measure.sh`, from Git Bash, drafts everything and prints the score: 156 of the drafts match untouched.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` is the number of files that are compiled at once.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares
the same static variables. It must also pass the [match] rules (`rules`); until then it is MATCH-PENDING.

## Compiler

| | |
|---|---|
| Compiler, assembler | Sony `ee-gcc 2.9-991111`, C, without any workaround |
| Flags | `-O0 -g -G8`; assembler `-g -G8` |
| the movie player: SS_MPEG.c, read.c, readbuf.c, audiodec.c, vibuf.c, videodec.c, vobuf.c, disp.c, util.c, strfile.c | `-O2` in place of `-O0` ("optimised" in `config/toolchain.json`) |

NOTES.md, "The compiler", has the evidence.

## Layout

| Path | |
|---|---|
| `src/code/`, `src/header/` | the decompiled C, in the original's folders. `code/unnamed/unit018.c` is a file of tables whose name isn't recorded |
| `include/types.h`, `constants.h`, `functions.h`, `globals.h` | generated from the debug info; don't edit |
| `include/library.h` | the library functions that the game calls, nu2's and Sony's, and our macros. Written by hand |
| `config/` | the compiler settings, and generated lists of functions, variables and symbols |
| `tools/` | extraction, build, comparison, drafts and the rule checker. `tools/game.h` and the top of `tools/stabs.py` have what is particular to this game |
| `docs/idioms.md` | which C gives which instructions |
| `NOTES.md`, `AGENTS.md` | what is known and what isn't; the source rules |

## Is the comparison to be trusted?

`build/bin/mutate` plants a mistake in the matching functions and compares again. Two rounds (`mutate -s src -n 2 -r 81`) planted 440 mistakes in the finished source (2026-12-25), and 423 of them compiled. 420 were noticed. The other 3 stand in 2 places, and none is a hole, because `while (2)` compiles to the same code
as `while (1)`.

The self-tests of the tools are in [Hard Hitter Tennis](https://github.com/lemiur/hard-hitter-tennis-decomp), where the tools come from.

## Not done yet

- The game was never run for this project. What the comments say about it comes from reading the code.
- There is no link step: functions are compared one by one, and no complete executable is built.
- nu2, Sony's libraries and the programs of the vector units are not covered.
- 33 locals of the movie player and three of its small inline functions have names from other games with the same player, because this one's debug info doesn't list them. NOTES.md says which games.
