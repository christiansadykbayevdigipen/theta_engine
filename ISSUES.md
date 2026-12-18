# Known issues

Problems found during refactors and left alone on purpose. A refactor doesn't fix
bugs, so each of these needs its own "fix it". Line numbers are as of the
opaque-handles refactor and may drift.

## Memory leaks

1. **OpenGL mesh, shader and skybox destroys leak their backend data.**
   `theta_mesh_destroy_opengl` (theta/src/renderer/context/opengl/oglmesh.c:85),
   `theta_shader_program_destroy_opengl`
   (theta/src/renderer/context/opengl/oglshader.c:185) and
   `theta_skybox_destroy_opengl` (theta/src/renderer/context/opengl/oglskybox.c)
   free the GPU objects but never free `uninterpreted_data`. The texture and
   uniform buffer destroys do free it.
2. **Nothing destroys textures or the skybox.** Materials don't own their
   textures and nothing calls `theta_texture_destroy`. The renderer keeps the
   bound skybox but never calls `theta_skybox_destroy`.
3. **Destroying a game object doesn't destroy its components.**
   `theta_game_object_destroy` (theta/src/object/object.c) only frees the game
   object, although its comment says it destroys all components. Its
   renderable (with mesh, material and shader) leaks whenever a game object is
   removed from a scene or the scene is destroyed.
4. **`theta_scene_manager_destroy` frees the scene without destroying it.**
   (theta/src/object/scene_manager.c:21) It calls `free` on the active scene
   instead of `theta_scene_destroy`, so the scene's camera, game objects and
   game object array leak at shutdown.
5. **`theta_input_system_destroy` leaks the input bindings.**
   (theta/src/input/input.c) It frees the input system but never calls
   `arrfree` on its `inputs` array.

## Crashes and wrong behavior

6. **`theta_shader_program_give_uniform_buffer` crashes.** The `give_uniform_buffer`
   function pointer is never assigned in `theta_shader_program_init_opengl`, so
   calling it jumps through a NULL pointer. Even once assigned,
   `theta_shader_program_give_uniform_buffer_opengl`
   (theta/src/renderer/context/opengl/oglshader.c:361) never increments
   `ubo_count`, so every buffer overwrites slot 0.
7. **Shader library copies share one OpenGL program.**
   `theta_shader_library_copy` (theta/src/renderer/shader_library.c:44) makes a
   shallow copy. Destroying any copy calls `glDeleteProgram` on the shared
   program, which breaks the original and every other copy.
8. **Texture and shader loading keep going after a missing file.**
   - theta/src/renderer/context/opengl/ogltexture.c:33 logs an error, then
     uploads a NULL image to OpenGL.
   - theta/src/renderer/context/opengl/oglshader.c:129 logs an error, then
     calls `fgetc` on a NULL `FILE*` (line 134), which crashes.
9. **`theta_scene_get_game_object` accepts one index too many.**
   (theta/src/object/scene.c:94) It checks `index > arrlen(...)` instead of
   `>=`, so asking for index == count reads past the end of the array.
10. **Removing a game object that isn't in the scene corrupts memory.**
   `theta_scene_get_index_by_game_object` returns `-1` (as a `u32`) when the
   object isn't found, and `theta_scene_remove_game_object` uses that as an
   index without checking.

## Dead code and leftovers

11. **Unreachable `return 0.1f;`** in theta/src/timer/platform/win32/timer_win32.c:47.
12. **Stale `.gitignore` entry.** `/glfw_build/` (line 1) is no longer produced
   since GLFW builds through CMake.
13. **`sandbox/src/exp_main.c` is stale.** It isn't part of the build and
   still uses the pre-handle API (`theta_application_destruct`, stack-allocated
   objects). It won't compile if added back.
