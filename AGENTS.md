# Source rules

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

The rules are those of the [Hard Hitter Tennis project](https://github.com/lemiur/hard-hitter-tennis-decomp/blob/main/AGENTS.md). The most important ones, and what is different here:

- **What counts:** every instruction and every address is the original's (`python tools/compare.py`), and `build/bin/rules` has no [match] finding. All functions match. One that no longer does leaves `src/` and goes to
  `notes/open/NAME.c`, with what differs and what was tried.
- **The European release** (https://github.com/lemiur/weakest-link-europe-decomp) is where this source started. Where the French one differs, the source follows what this release's instructions show. A comment has to be true for
  this release.
- **Names** are the recorded ones, odd spellings included. A few locals and inline functions of the movie player have no record; NOTES.md says where their names come from. The debug info also has the game's enumerations
  (`include/constants.h`): use their constants where the type is the enumeration, and only in files whose debug info has them. Other numbers stay numbers, unless a hardware manual names them.
- **A file without a name:** `code/unnamed/unit018.c` has only variables in the debug info. 018 is its place in the link order. Don't invent a better name without evidence.
- **Generated files:** `include/types.h`, `constants.h`, `functions.h`, `globals.h` and the lists in `config/`. Change `tools/extract.py`, not the files.
- **The compiler:** Sony's 2.9-991111 for every file, without any workaround: `-O0` for the game's own files, `-O2` for the ten of the movie player, `-G8` for all. Compile only through `tools/build.py`, `tools/compare.py` or
  `match`: they apply the settings of `config/toolchain.json`. NOTES.md has the evidence.
- **nu2** has no prototypes in the debug info. Those in `include/library.h` come from the calls; add what is missing the same way. A line of that file ends with the semicolon: the draft tool overlooks a prototype with a comment behind it.
  In `NuErrorProlog(file, line)("text")` the file and the line are the original's own.
- **Drafts** (`build/bin/draft NAME`) are a start, not a finished function: read them against `show.py NAME`, and settle every `??` and every `structure:` note. There are none for the movie player, which is optimised.
- **Macros of our own** are in `include/library.h`, marked as ours, and used only where compiling confirms them.
- **Empty tests (R17).** At `-O0` this compiler keeps an empty `if`, so the instructions prove it. `rules` accepts it where the function matches, and asks for the comment `// nothing under this test in the release` in the braces.
  The movie player proves nothing of the kind.
- **Odd forms** stand only where the original's code shows them, and a comment never excuses one. NOTES.md, "Odd forms", has the evidence for each:
  - R2, a global with another size in one file: only through `OTHER_TYPE` in `tools/extract.py`. SI_temp in abuse.c, begin_fade and Playing_Mpeg in ingame2.c.
  - R17, `if (0) { }` with empty braces: once, in FRONTEND_FrontEnd.
  - the cast to VARIPTR for the end of multi_scene_buffer: only in the calls of NuGScnRead.
  - R7, the local `isPaused` in readMpeg, which this debug info doesn't record.
- **`volatile` (R17):** a global or a member needs a `// volatile: <evidence>` note. Six variables of the movie player have one (`VOLATILE` and `VOLATILE_GLOBALS` in `tools/extract.py`). A `volatile` local is never allowed.
- **`do { } while (0)` outside a macro (R17):** nowhere in this game. `is_once_loop` in `tools/rules.c` would have the list.
- **Unused locals (R17)** are allowed when `show.py` lists them; say so in a comment.
- **Inline assembly (R18):** only where the original has instructions that C can't give (`sync.l`, `di`, `ei`), through the macros of `include/library.h`. No function has a block of its own.
- **Texts:** the game's are cp1252. `src/` is UTF-8, and the build converts it.
- **Layout:** four spaces, the function's brace on its own line, other braces on the same line, always braced. The original's layout is unknown.
- **C dialect:** gnu89, declarations at the top of a block.
- **Tools:** new ones in C. `tools/stabs.py` and `tools/statics.h` both read the debug info: change both. `tools/` comes from the Hard Hitter and Go Go Golf projects, so parts of it speak of those games.
