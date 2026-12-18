# Known issues

Problems found during refactors and left alone on purpose. A refactor doesn't fix
bugs, so each of these needs its own "fix it". Line numbers are as of the
opaque-handles refactor and may drift.

## Memory leaks

1. **Nothing destroys textures or the skybox.** Materials don't own their
   textures and nothing calls `theta_texture_destroy`. The renderer keeps the
   bound skybox but never calls `theta_skybox_destroy`.
2. **Destroying a game object doesn't destroy its components.**
   `theta_game_object_destroy` (theta/src/object/object.c) only frees the game
   object, although its comment says it destroys all components. Its
   renderable (with mesh, material and shader) leaks whenever a game object is
   removed from a scene or the scene is destroyed. When fixing this, also
   change `theta_application_destroy` to destroy the scene before the window:
   the window owns the OpenGL context, and renderables need it to delete
   their GPU objects.
3. **Nobody owns or frees the keyboard input layouts.** Apps allocate each
   `theta_input_layout_keyboard` themselves (sandbox uses `INIT_STRUCT`) and
   pass the pointer to `theta_input_system_bind_input`, but neither the app nor
   the input system ever frees them.

## Crashes and wrong behavior

4. **`theta_shader_program_give_uniform_buffer` crashes.** The `give_uniform_buffer`
   function pointer is never assigned in `theta_shader_program_init_opengl`, so
   calling it jumps through a NULL pointer. Even once assigned,
   `theta_shader_program_give_uniform_buffer_opengl`
   (theta/src/renderer/context/opengl/oglshader.c:361) never increments
   `ubo_count`, so every buffer overwrites slot 0.
5. **Shader library copies share one OpenGL program.**
   `theta_shader_library_copy` (theta/src/renderer/shader_library.c:44) makes a
   shallow copy that shares the original's backend data. Destroying a copy
   deletes the shared OpenGL program, and frees the shared backend data, so
   destroying two copies crashes with a double free. The shader library is an
   unfinished feature that nothing uses yet.
6. **Texture and shader loading keep going after a missing file.**
   - theta/src/renderer/context/opengl/ogltexture.c:33 logs an error, then
     uploads a NULL image to OpenGL.
   - theta/src/renderer/context/opengl/oglshader.c:129 logs an error, then
     calls `fgetc` on a NULL `FILE*` (line 134), which crashes.
7. **`theta_scene_get_game_object` accepts one index too many.**
   (theta/src/object/scene.c:94) It checks `index > arrlen(...)` instead of
   `>=`, so asking for index == count reads past the end of the array.
8. **Removing a game object that isn't in the scene corrupts memory.**
   `theta_scene_get_index_by_game_object` returns `-1` (as a `u32`) when the
   object isn't found, and `theta_scene_remove_game_object` uses that as an
   index without checking.

## Dead code and leftovers

9. **Unreachable `return 0.1f;`** in theta/src/timer/platform/win32/timer_win32.c:47.
10. **Stale `.gitignore` entry.** `/glfw_build/` (line 1) is no longer produced
   since GLFW builds through CMake.
11. **`sandbox/src/exp_main.c` is stale.** It isn't part of the build and
   still uses the pre-handle API (`theta_application_destruct`, stack-allocated
   objects). It won't compile if added back.
