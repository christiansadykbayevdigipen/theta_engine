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

## Crashes and wrong behavior

3. **`theta_shader_program_give_uniform_buffer` crashes.** The `give_uniform_buffer`
   function pointer is never assigned in `theta_shader_program_init_opengl`, so
   calling it jumps through a NULL pointer. Even once assigned,
   `theta_shader_program_give_uniform_buffer_opengl`
   (theta/src/renderer/context/opengl/oglshader.c:361) never increments
   `ubo_count`, so every buffer overwrites slot 0.
4. **Shader library copies share one OpenGL program.**
   `theta_shader_library_copy` (theta/src/renderer/shader_library.c:44) makes a
   shallow copy. Destroying any copy calls `glDeleteProgram` on the shared
   program, which breaks the original and every other copy.
5. **Texture and shader loading keep going after a missing file.**
   - theta/src/renderer/context/opengl/ogltexture.c:33 logs an error, then
     uploads a NULL image to OpenGL.
   - theta/src/renderer/context/opengl/oglshader.c:129 logs an error, then
     calls `fgetc` on a NULL `FILE*` (line 134), which crashes.

## Dead code and leftovers

6. **Unreachable `return 0.1f;`** in theta/src/timer/platform/win32/timer_win32.c:47.
7. **Stale `.gitignore` entry.** `/glfw_build/` (line 1) is no longer produced
   since GLFW builds through CMake.
