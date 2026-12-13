/* Host file backends behind platform_list_dir, platform_open and
 * platform_path_info (hostfs.c), chosen by the path's prefix. */
#ifndef HOSTFS_BACKEND_H
#define HOSTFS_BACKEND_H

#include "platform/hostfs.h"

typedef struct {
    int (*list)(const char *path, PlatformDirFn fn, void *user);
    FILE *(*open)(const char *path, const char *mode);
    int (*info)(const char *path, PlatformPathInfo *out);
} HostFs;

/* Document trees, read-only (hostfs_tree.c). */
extern const HostFs hostfs_tree;

/* The document provider under hostfs_tree (Android: tree_android.c, the
 * Storage Access Framework).  tree is the tree URI, id a document id;
 * tree_root_id gives the tree's own (malloc'd), tree_children calls fn
 * for each document in folder id (0: cannot be read), tree_open gives a
 * file descriptor to read document id from, or -1. */
typedef void (*TreeChildFn)(const char *id, const char *name, int is_dir, uint64_t size,
                            int64_t modified, void *user);
char *tree_root_id(const char *tree);
int tree_children(const char *tree, const char *id, TreeChildFn fn, void *user);
int tree_open(const char *tree, const char *id);

#endif
