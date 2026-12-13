/* Host files: one backend per kind of path (hostfs.h), the plain host
 * paths here; and the folder roots the drives are made of. */
#include "platform/hostfs_backend.h"

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Plain paths. */
static int is_hidden(const char *path, const char *name)
{
#ifdef _WIN32
    wchar_t w[1024];
    DWORD a;

    (void)name;
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024))
        return 0;
    a = GetFileAttributesW(w);
    return a != INVALID_FILE_ATTRIBUTES && (a & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM));
#else
    (void)path;
    return name[0] == '.';
#endif
}

typedef struct {
    const char *dir;
    PlatformDirFn fn;
    void *user;
    int count;
} ListCtx;

static SDL_EnumerationResult SDLCALL list_one(void *userdata, const char *dirname, const char *fname)
{
    ListCtx *c = userdata;
    char full[1024];
    SDL_PathInfo info;
    PlatformDirEntry e;

    (void)dirname;
    SDL_snprintf(full, sizeof full, "%s/%s", c->dir, fname);
    if (!SDL_GetPathInfo(full, &info))
        return SDL_ENUM_CONTINUE;
    e.name = fname;
    e.size = (uint32_t)info.size;
    e.is_dir = info.type == SDL_PATHTYPE_DIRECTORY;
    e.hidden = is_hidden(full, fname);
    c->fn(&e, c->user);
    c->count++;
    return SDL_ENUM_CONTINUE;
}

static int plain_list(const char *path, PlatformDirFn fn, void *user)
{
    ListCtx c;

    c.dir = path;
    c.fn = fn;
    c.user = user;
    c.count = 0;
    SDL_EnumerateDirectory(path, list_one, &c);
    return c.count;
}

static int plain_info(const char *path, PlatformPathInfo *out)
{
    SDL_PathInfo info;

    if (!SDL_GetPathInfo(path, &info))
        return 0;
    out->is_dir = info.type == SDL_PATHTYPE_DIRECTORY;
    out->size = info.size;
    out->created = info.create_time / SDL_NS_PER_SECOND;
    out->modified = info.modify_time / SDL_NS_PER_SECOND;
    out->accessed = info.access_time / SDL_NS_PER_SECOND;
    return 1;
}

static FILE *plain_open(const char *path, const char *mode)
{
    return fopen(path, mode);
}

static const HostFs hostfs_plain = {plain_list, plain_open, plain_info};

static const struct {
    const char *prefix;
    const HostFs *fs;
} backends[] = {
#ifdef SDL_PLATFORM_ANDROID
    {"content://", &hostfs_tree},
#endif
    {"", &hostfs_plain},
};

static const HostFs *backend(const char *path)
{
    size_t i;

    for (i = 0; SDL_strncmp(path, backends[i].prefix, SDL_strlen(backends[i].prefix)); i++)
        ;
    return backends[i].fs;
}

int platform_list_dir(const char *path, PlatformDirFn fn, void *user)
{
    return backend(path)->list(path, fn, user);
}

FILE *platform_open(const char *path, const char *mode)
{
    return backend(path)->open(path, mode);
}

int platform_path_info(const char *path, PlatformPathInfo *out)
{
    return backend(path)->info(path, out);
}

/* Folder roots: Windows' drives from C: on, as "C:/"; Android: the game
 * folder; elsewhere the user's home folder (it becomes drive C:, see
 * port/README.md); then INSPACE_DRIVES. */
static int system_roots(PlatformRoot *roots, int max)
{
#ifdef _WIN32
    DWORD drives = GetLogicalDrives();
    int n = 0, i;

    for (i = 2; i < 26 && n < max; i++)
        if (drives & (1u << i))
            SDL_snprintf(roots[n++].path, sizeof roots->path, "%c:/", 'A' + i);
    return n;
#else
#ifdef SDL_PLATFORM_ANDROID
    const char *home = SDL_GetAndroidExternalStoragePath();
#else
    const char *home = SDL_GetUserFolder(SDL_FOLDER_HOME);
#endif

    if (!home || max < 1)
        return 0;
    SDL_strlcpy(roots[0].path, home, sizeof roots->path);
    return 1;
#endif
}

int platform_folder_roots(PlatformRoot *roots, int max)
{
    const char *line = getenv("INSPACE_DRIVES");
    int n;

    memset(roots, 0, (size_t)max * sizeof *roots);
    n = system_roots(roots, max);
    while (line && *line && n < max) {
        size_t len = strcspn(line, "\n"), tab = strcspn(line, "\t\n");
        if (tab > 0 && tab < sizeof roots->path) {
            SDL_snprintf(roots[n].path, sizeof roots->path, "%.*s", (int)tab, line);
            if (tab < len)
                SDL_snprintf(roots[n].label, sizeof roots->label, "%.*s", (int)(len - tab - 1), line + tab + 1);
            n++;
        }
        line += len + (line[len] != 0);
    }
    return n;
}
