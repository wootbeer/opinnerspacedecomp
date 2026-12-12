/* Start-up of the native layer and the call of the game's WinMain. */
#include <SDL3/SDL_error.h>
#include <stdio.h>

#include "user.h"
#include "win.h"
#include "globals.h"
#include "ispace.h"

int win_init(void)
{
    char exe[1024];

    install_from_disks();
    if (!install_check_files()) {
        SDL_SetError("stopped: game files of another version");
        return 0;
    }
    profile_first_start();
    if (!settings_screen())
        return 0;
    video_ui_source(wnd_ui_rects);
    gdi_init();
    controls_register();
    dialog_register();
    menu_register();
    if (!dos_to_host(GAME_DIR "INSPACE.EXE", exe, sizeof exe) || !dgroup_init(exe) || !module_init()) {
        SDL_SetError("cannot read INSPACE.EXE (%s)", exe);
        return 0;
    }
    settings_start();
    return 1;
}

void win_exit(void)
{
    settings_exit();
    ispace_sound_log();
}

int win_run(const char *cmdline)
{
    char cmd[128];

    snprintf(cmd, sizeof cmd, "%s", cmdline);
    return WinMain(module_exe(), 0, cmd, SW_SHOWNORMAL);
}
