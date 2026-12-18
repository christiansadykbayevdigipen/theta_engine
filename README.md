
# theta_engine
 Engine made at digipen for CS230. Programmed in C.

# Todo
1. Refactor a lot of code. Make it so that everything that initializes functions is returned rather than passed through. For example, instead of theta_window_init(theta_window*), it will just be theta_window* window = theta_window_init();

# Style guide

 1. Functions must be listed by the engine name, theta, then the name of the object, followed by the function purpose, followed by additional information if it is a 'sub-object'. For example, theta_window_init. This outlines the initialize function of the theta_window object. However, theta_window_init_shared_window is the 'override' of theta_window_init, by the 'sub-object' theta_window_shared_window.
 2. Log messages. Fatal log messages should read the name of the function that has failed, followed by the phrase 'has failed.' Then it must follow, 'The reason being, ' and then the reason, followed by the newline character '\n'. For example, THETA_FATAL("theta_window_init_shared_window has failed. The reason being, the API you attempted to initialize the window with has not yet been implemented into theta, or the api value is invalid.\n");
 3. Commenting style guide. Every function and struct must be commented. Structs must have @brief information and @param for each field in the struct. The same with functions.
 4. Uninterpreted data buffers. Every single object that contains information that is hidden, must be called uninterpreted_data, so that the DATA_CAST macro may work properly. If not, the DATA_CAST macro may not work properly.
 5. Structs used to fill in uninterpreted data buffers must have the name of the inherited object name, followed by 'specifics.' For example, "theta_shared_window_specifics." Remember, theta_shared_window inherits theta_window.

# How to build this project
 Everything, including GLFW, builds through CMake (3.21 or newer). There are no scripts to run first.
 1. Clone with submodules: git clone --recursive <repo-url> (or run git submodule update --init in an existing clone).
 2. Configure: cmake -S . -B build (add -G to pick a generator. On Windows, a Visual Studio solution works well). Or just open the folder in an IDE with CMake support.
 3. Build: cmake --build build (or the build button in your IDE).

 The programs, libtheta and the GLFW library all end up in build/bin. Every build also mirrors res/ into build/bin/res. New and changed files are copied, and files you deleted from res/ are deleted there too. Run the programs from build/bin so they find res/.

 On Linux, GLFW needs the X11 and Wayland development packages. On Debian/Ubuntu: sudo apt install libwayland-dev libxkbcommon-dev wayland-protocols xorg-dev. To build without Wayland, add -DGLFW_BUILD_WAYLAND=OFF when configuring.

# AI agent skills
 This repo has a skill for AI coding agents at .claude/skills/theta-engine/SKILL.md. Claude Code reads it from there. Antigravity and Codex read it through a symlink at .agents/skills/theta-engine, which points to the same folder, so there is only one file to edit.

 On Windows, git only creates real symlinks if Developer Mode is turned on, or if you clone with symlinks enabled:

    git clone -c core.symlinks=true <repo-url>

 Otherwise the symlink is checked out as a small text file containing the path, and Antigravity and Codex will not see the skill. Claude Code is not affected. To fix an existing clone, turn on Developer Mode, then run git config core.symlinks true and git checkout -- .agents
