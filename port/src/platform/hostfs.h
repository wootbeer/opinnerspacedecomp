/* Host files and folder roots (hostfs.c).  <stdio.h> must come before
 * the game's headers (win16api.h renames _off_t). */
#ifndef HOSTFS_H
#define HOSTFS_H

#include <stdint.h>
#include <stdio.h>

/* Folder roots the game may explore: on Windows its drives ("C:/"), on
 * Linux the user's home, on Android the game folder (platform_data_dir);
 * then the folders INSPACE_DRIVES names, one per line as
 * "folder<TAB>label" (the Android launcher's drive list).  A folder is a
 * host path or an Android document tree (content://...); label is the
 * name to show for it, empty for none.
 * Returns the number written to roots, at most max. */
typedef struct {
    char path[512];
    char label[64];
} PlatformRoot;
int platform_folder_roots(PlatformRoot *roots, int max);

/* Host files (hostfs.c): plain paths, and on Android document trees as
 * "<tree URI>/<name>/<name>", read-only.  platform_list_dir calls fn for
 * every entry of the folder at path and returns how many; platform_open
 * is fopen (NULL for writing on a read-only folder); platform_path_info
 * gives 0 for a path that does not exist. */
typedef struct {
    const char *name;
    uint32_t size;
    int is_dir;
    int hidden;             /* Windows: hidden or system; elsewhere: a dot name */
} PlatformDirEntry;
typedef void (*PlatformDirFn)(const PlatformDirEntry *entry, void *user);
typedef struct {
    int is_dir;
    uint64_t size;
    int64_t created, modified, accessed;    /* seconds since 1970 */
} PlatformPathInfo;
int platform_list_dir(const char *path, PlatformDirFn fn, void *user);
FILE *platform_open(const char *path, const char *mode);
int platform_path_info(const char *path, PlatformPathInfo *out);

#endif
