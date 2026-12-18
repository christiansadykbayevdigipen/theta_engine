---
name: theta-engine
description: How to work in theta_engine, an old C11 game engine (OpenGL, GLFW, cglm) with legacy code. Use before discussing a feature, bug or refactor, or reading, changing, building or adding to any code under theta/, sandbox/ or lambda/. Covers the rule that no file is touched without a go-ahead (code words "build it", "fix it", "refactor it", "comment it"), marking AI-written code, scope limits, code quality rules (no over-engineering, no magic numbers, early returns, no chained ternaries), matching the codebase's style, the naming/logging/comment style guide, the object pattern, project layout and how to build.
---

# theta_engine

A C11 game engine started as a DigiPen CS230 project. The code is old and not
written to current standards. Treat it as legacy: understand it before changing
it, and change as little as possible.

## Never touch a file without a code word

The user dictates by voice: prompts arrive in pieces, with pauses, and ideas
change mid-thought. A message that describes a feature, bug or cleanup is never
a go-ahead, however complete it sounds. Think of it like git: the user stacks
up commits, then says "push". Discussion is the commits; the code word is the
push.

No file in the repo is touched without an explicit go-ahead. Every change to
code waits for one of four code words:

| Code word | Unlocks |
|---|---|
| **build it** | Writing the new feature that was discussed. |
| **fix it** | Fixing the bugs or problems that were listed. |
| **refactor it** | Restructuring the code that was discussed. |
| **comment it** | Writing comments for the user's code that was named (no code changes). |

Any other file (assets, docs) changes only when the user explicitly tells you
to change it.

**What counts as code:** any file that isn't completely plain text or
markdown. That includes CMake files, build scripts, shaders, and config files
such as `.vscode/*.json` and `.gitmodules`. They need a code word, and the AI
notice rules below apply to them, using each format's own comment syntax
(e.g. `#` in CMake).

Until the code word comes:

- Only listen and discuss. Give your ideas, the pros and cons of each approach,
  and honest pushback ("this is good, but it falls short on X").
- Keep going back and forth for as many rounds as the user wants. Collect
  everything they list (all the things to fix, refactor or build) and don't
  act on any item early.
- Reading code to inform the discussion is fine. Editing, creating or deleting
  code files is not, and neither is a "quick prototype".
- If unsure whether a message is a code word, ask; don't assume.

When the code word comes, do what was agreed, for that word only, and nothing
extra. "fix it" doesn't permit refactoring; "build it" doesn't permit fixes
on the side.

## Committing: always on a branch

- When the user says to commit, never commit directly on `master`. Create a
  new branch with a descriptive name, commit there, and say which branch the
  commit is on.
- Merge into `master` only when the user says to. Offer, then wait.
- Never push unless the user asks.

Branches keep `master` clean and make AI-made changes easy to review or throw
away.

## Marking AI-written code

Human-written and AI-written code must stay clearly distinguishable. Every
change you make carries a comment saying so, in the codebase's `/* */` style:

- **"build it": new blocks of code.** Put this directly above each block you
  add (a new function, struct, or any multi-line chunk):
  ```c
  /*
  This code was built with the assistance of generative AI.
  */
  ```
  Keep the usual `@brief`/`@param` comment as well; the AI notice goes on top
  of it.
- **"refactor it": whole-file restructuring.** Don't mark each block. Add one
  note at the top of each file you refactored, below `#pragma once` in headers:
  ```c
  /*
  This file was refactored with the assistance of generative AI.
  */
  ```
- **"fix it": fixes.** Put a comment directly at the fixed lines:
  ```c
  /* Fixed with the assistance of generative AI: <one-line reason>. */
  ```

Don't remove or reword these notes in later changes.

**The one exception:** "comment it" (comments for the user's own uncommented
code) gets no AI notice. Comments only, no code changes. If such a
task turns into changing any code, that change gets its notice as usual. In
every other case the notice is mandatory, without exception.

## Matching the codebase's style

- Write code in the style the codebase already uses, even where you would do
  it differently. Don't "improve" the style on your own.
- The style only changes when the user asks for a refactor. After a refactor,
  read the code it produced, work out the new style, and use that style from
  then on for that part of the code.

## Code quality rules (for any code you write)

- **No over-engineering.** Start with the simplest thing that works. No
  frameworks, abstraction layers or "future-proofing" for something simple.
- **Know when to re-architect.** When a simple piece of code has been extended
  again and again and is becoming unwieldy, that is the time to design a new
  architecture for it. Say so and propose it, then wait for "refactor it".
  Don't do it earlier than that.
- **Readable first.** Humans will read and maintain this code. Use clear names,
  short functions and plain control flow over clever tricks.
- **Zero magic numbers.** Every numeric constant gets a name, through a
  `#define` or a `const` variable. That includes pi and other "obvious" values.
  (0 and 1 used as plain counters or indices, like `i = 0`, are not constants.)
- **Early returns, not nesting.** Check failure and edge cases first and
  return; keep the main path at the lowest indentation. Avoid deeply nested
  `if`s.
- **No chained ternaries.** At most one simple ternary per expression. Anything
  more becomes an `if`/`else`.
- **Easy-to-follow conditionals.** If a condition is long, split it into named
  `BOOL` variables first.

## Scope: touch only what the task names

- Change only the files and functions the task is about. Do not refactor,
  reformat, rename, "clean up" or fix unrelated code you happen to read, even if
  it is clearly bad (leaks, unneeded heap allocations, commented-out code).
- If you notice a problem outside the task, mention it to the user instead of
  fixing it. `res/TODO` lists known problems; check it before reporting one.
- Never edit vendored code: `glfw/`, `cglm/`, `stb/`, `imgui/`, `cimgui/`
  (git submodules), `theta/vendor/`, `theta/include/` (glad, KHR, fast_obj,
  tinyobj_loader_c).
- `thrown_away_code/` is dead code. Don't use it or change it.
- Don't touch build scripts, CMake files or `.vscode/` unless the task is about them.

## Layout

| Path | What it is |
|---|---|
| `theta/src/` | The engine, built as a shared library (`libtheta`). Every `.c` under it is compiled by a recursive glob. |
| `theta/src/**/*_internal.h` | Private struct layouts for each opaque handle. Engine-only. |
| `theta/src/core.h` | Base types (`u32`, `f32`, `BOOL`…), `THETA_API`, logger macros, platform defines, `DATA_CAST`. |
| `theta/src/theta.h` | Public umbrella header. |
| `theta/src/renderer/` | API-agnostic renderer objects (mesh, shader, material, texture, skybox, uniform buffer, renderable, shader library). |
| `theta/src/renderer/context/opengl/` | OpenGL implementations (`ogl*.c`). |
| `theta/src/window/platform/shared/` | GLFW-based window. |
| `theta/src/timer/platform/{win32,posix}/` | Per-OS timers. |
| `theta/src/object/` | Scene, scene manager, objects, camera, light, transform. |
| `theta/src/{input,resource,logger,application,utils}/` | Other subsystems. |
| `sandbox/src/main.c` | C test app that links `libtheta`. |
| `lambda/src/main.cpp` | C++ app (editor work). |
| `res/` | Assets (Sponza, textures, skybox). Mirrored into `build/bin/res` on every build. |
| `cmake/` | CMake helper scripts run by the build (`sync_res.cmake`). |

The rendering architecture is known to need a rewrite. Don't start one unless asked.

## Style guide (from README.md; follow it in any code you write)

1. **Names:** `theta_<object>_<purpose>[_<sub-object>]`.
   `theta_window_init` initializes `theta_window`;
   `theta_window_init_shared_window` is that init for the sub-object
   `theta_shared_window`. OpenGL implementations use the `ogl` file prefix.
2. **Fatal logs:** name the failing function, then `has failed. The reason being, `,
   then the reason, ending in `\n`:
   ```c
   THETA_FATAL("theta_window_init_shared_window has failed. The reason being, glfwInit (the window API used in this game engine) has failed.\n");
   ```
   Log macros: `THETA_FATAL/ERROR/WARN/INFO/DEBUG/TRACE` (printf-style).
3. **Comments:** every function and struct gets a block comment with `@brief`,
   and `@param` for each struct field or function parameter:
   ```c
   /*
   @brief This initializes the theta windowing system.
   @param width The width you would like the window to be (in pixels).
   */
   THETA_API theta_window* theta_window_init(u32 width, u32 height, const char* title, theta_api api);
   ```
4. **Hidden data:** a field holding backend/platform-specific data is always
   named `void* uninterpreted_data`, so `DATA_CAST(TYPE, var)` works.
5. **Specifics structs:** the struct filling `uninterpreted_data` is named after
   the inheriting object plus `_specifics`, e.g. `theta_shared_window_specifics`.

Other conventions in the code:

- Use the `core.h` types (`u32`, `f32`, `BOOL`/`TRUE`/`FALSE`), not `<stdint.h>`.
- Public functions are declared with `THETA_API` (it adds `extern "C"` for C++).
- Headers use `#pragma once`.
- **Opaque handles** (README rules 6–8). Every object is declared only in its
  public header (`typedef struct theta_x theta_x;`), always used as `theta_x*`.
  Its fields live in a private `x_internal.h` next to it, which only engine
  `.c` files include, never `theta.h` or app code.
- **Init returns, destroy nulls.** `theta_x* theta_x_init(...)` returns the
  handle; `void theta_x_destroy(theta_x** x)` frees it and sets `*x = NULL`,
  and does nothing for NULL. New objects follow the same shape.
- **No public members.** Expose functions, not fields. Values meant to be
  changed get a pointer getter (`theta_transform* theta_camera_get_transform`).
  Only plain data structs that callers fill in keep public fields
  (`theta_transform`, `theta_light`, `theta_component`, input layouts,
  `theta_material_descriptor`, `theta_application_descriptor`).
- **Ownership is documented** in each init/destroy comment (for example, a
  renderable owns its mesh, material and shader; a scene owns its camera and
  game objects; a material does not own its textures).
- **Backends.** The hidden struct holds function pointers (`update`,
  `destroy`, …) that the backend's init fills in, and a public wrapper calls
  through them (`theta_window_update(window)`). The backend `destroy` frees
  only its own data; the generic destroy frees the handle. Add a backend by
  writing a new init that sets the pointers.
- The renderer, shader library and scene manager are deliberately global
  modules with no handle.
- Known bugs are tracked in `ISSUES.md`. Check it before reporting a problem,
  and add newly found ones there.

## Building

```sh
cmake -S . -B build
cmake --build build
```

- Everything, GLFW included (as a shared library via `add_subdirectory(glfw)`),
  builds through CMake 3.21+. There are no helper scripts; don't add any.
- All programs and shared libraries go to `build/bin`. The `sync_res` target
  (`cmake/sync_res.cmake`) mirrors `res/` into `build/bin/res` on every build,
  including deletions.
- Build type defaults to Debug; pass `-DCMAKE_BUILD_TYPE=Release` for release.
- Linux needs the X11/Wayland dev packages for GLFW (see README), or configure
  with `-DGLFW_BUILD_WAYLAND=OFF`.
- There are no tests. Check a change by building, then running
  `build/bin/sandbox` from `build/bin`.
