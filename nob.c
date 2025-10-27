#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "nob.h"

#define RAYLIB_SRC_FOLDER "./thirdparty/raylib/src/"
#define SRC_FOLDER "./src/"
#define BUILD_FOLDER "./build/"

const char *source_files[] = {
    SRC_FOLDER "assex.cpp",
};

Cmd cmd = {0};

bool compile_raylib()
{
    bool result = true;

    if (!mkdir_if_not_exists(BUILD_FOLDER "raylib/"))
        return_defer(false);

    cmd_append(&cmd, "make", "-C", RAYLIB_SRC_FOLDER);

    if (!cmd_run_sync_and_reset(&cmd))
        return_defer(false);

    if (!copy_file(RAYLIB_SRC_FOLDER "libraylib.a", BUILD_FOLDER "raylib/libraylib.a"))
        return_defer(false);

defer:
    return result;
}

bool append_all_c_files()
{
    bool result = true;
    for (size_t i = 0; i < NOB_ARRAY_LEN(source_files); i++)
    {
        cmd_append(&cmd, source_files[i]);
    }
    return result;
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    // Create build folder
    if (!nob_mkdir_if_not_exists(BUILD_FOLDER))
        return 1;

    // Build raylib
    nob_log(NOB_INFO, "=== Building Raylib ===");
    if (!compile_raylib())
        return 1;

    cmd_append(&cmd, "g++", "-Wall", "-Wextra");

    if (!append_all_c_files())
        return 1;

    // Build
    nob_log(NOB_INFO, "=== Building assex ===");
    cmd_append(&cmd,
               "-o", BUILD_FOLDER "assex",
               "-I" RAYLIB_SRC_FOLDER,
               "-I" SRC_FOLDER,
               "-L" BUILD_FOLDER "raylib",
               "-lraylib",
               "-lm",
               "-g",
               "-std=c++26");

    if (!cmd_run_sync_and_reset(&cmd))
        return 1;

    return 0;
}