/* Document trees as read-only folders: a path is "<tree URI>/<name>/...",
 * the names those of the provider's documents (tree_android.c).  Each
 * folder is asked of the provider once and its listing kept: providers
 * answer slowly, and dosfs.c lists every folder along a path. */
#define _POSIX_C_SOURCE 200809L
#include "platform/hostfs_backend.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    char *name, *id;
    int is_dir;
    uint64_t size;
    int64_t modified;
} TreeEntry;

typedef struct {
    char *path;
    TreeEntry *v;
    int n, cap, ok;
} TreeDir;

static TreeDir **dirs;
static int n_dirs, cap_dirs;

static char *copy_str(const char *s)
{
    size_t n = strlen(s) + 1;
    char *d = malloc(n);

    return d ? memcpy(d, s, n) : NULL;
}

/* Length of the tree URI that path starts with. */
static size_t tree_len(const char *path)
{
    const char *t = strstr(path, "/tree/");
    const char *end = t ? strchr(t + 6, '/') : NULL;

    return end ? (size_t)(end - path) : strlen(path);
}

static void add_child(const char *id, const char *name, int is_dir, uint64_t size, int64_t modified,
                      void *user)
{
    TreeDir *d = user;
    TreeEntry *e;

    if (d->n == d->cap) {
        int cap = d->cap ? d->cap * 2 : 32;
        TreeEntry *v = realloc(d->v, (size_t)cap * sizeof *v);
        if (!v)
            return;
        d->v = v;
        d->cap = cap;
    }
    e = &d->v[d->n];
    e->name = copy_str(name);
    e->id = copy_str(id);
    if (!e->name || !e->id) {
        free(e->name);
        free(e->id);
        return;
    }
    e->is_dir = is_dir;
    e->size = size;
    e->modified = modified;
    d->n++;
}

static TreeDir *new_dir(const char *path)
{
    TreeDir *d;

    if (n_dirs == cap_dirs) {
        int cap = cap_dirs ? cap_dirs * 2 : 32;
        TreeDir **v = realloc(dirs, (size_t)cap * sizeof *v);
        if (!v)
            return NULL;
        dirs = v;
        cap_dirs = cap;
    }
    if (!(d = calloc(1, sizeof *d)) || !(d->path = copy_str(path))) {
        free(d);
        return NULL;
    }
    return dirs[n_dirs++] = d;
}

static const TreeEntry *find(const TreeDir *d, const char *name)
{
    int i;

    for (i = 0; i < d->n; i++)
        if (!strcmp(d->v[i].name, name))
            return &d->v[i];
    return NULL;
}

/* The listing of the folder at path (no '/' at its end), NULL if that is
 * not a folder that can be read. */
static const TreeDir *folder(const char *path)
{
    char tree[1024], parent[1024];
    size_t t = tree_len(path);
    char *id = NULL;
    TreeDir *d;
    int i;

    for (i = 0; i < n_dirs; i++)
        if (!strcmp(dirs[i]->path, path))
            return dirs[i]->ok ? dirs[i] : NULL;
    if (t >= sizeof tree || strlen(path) >= sizeof parent)
        return NULL;
    memcpy(tree, path, t);
    tree[t] = 0;
    if (!path[t]) {
        id = tree_root_id(tree);
    } else {
        const char *slash = strrchr(path, '/');
        const TreeDir *p;
        const TreeEntry *e;
        memcpy(parent, path, (size_t)(slash - path));
        parent[slash - path] = 0;
        p = folder(parent);
        e = p ? find(p, slash + 1) : NULL;
        if (e && e->is_dir)
            id = copy_str(e->id);
    }
    if (!(d = new_dir(path))) {
        free(id);
        return NULL;
    }
    d->ok = id && tree_children(tree, id, add_child, d);
    free(id);
    return d->ok ? d : NULL;
}

/* path without the '/' at its end, in buf; NULL if too long. */
static const char *trimmed(const char *path, char *buf, size_t size)
{
    size_t n = strlen(path);

    while (n > 0 && path[n - 1] == '/')
        n--;
    if (n >= size)
        return NULL;
    memcpy(buf, path, n);
    buf[n] = 0;
    return buf;
}

/* The document at path; the tree's own folder has an entry without id. */
static int lookup(const char *path, TreeEntry *out, char *tree, size_t size)
{
    char buf[1024];
    const char *slash;
    const TreeDir *d;
    const TreeEntry *e;
    size_t t;

    if (!(path = trimmed(path, buf, sizeof buf)) || (t = tree_len(path)) >= size)
        return 0;
    memcpy(tree, path, t);
    tree[t] = 0;
    memset(out, 0, sizeof *out);
    if (!path[t]) {
        out->is_dir = 1;
        return folder(path) != NULL;
    }
    slash = strrchr(buf, '/');
    buf[slash - buf] = 0;
    if (!(d = folder(buf)) || !(e = find(d, slash + 1)))
        return 0;
    *out = *e;
    return 1;
}

static int tree_list(const char *path, PlatformDirFn fn, void *user)
{
    char buf[1024];
    const TreeDir *d = trimmed(path, buf, sizeof buf) ? folder(buf) : NULL;
    int i;

    for (i = 0; d && i < d->n; i++) {
        PlatformDirEntry pe;
        pe.name = d->v[i].name;
        pe.size = d->v[i].size > 0xffffffffu ? 0xffffffffu : (uint32_t)d->v[i].size;
        pe.is_dir = d->v[i].is_dir;
        pe.hidden = d->v[i].name[0] == '.';
        fn(&pe, user);
    }
    return d ? d->n : 0;
}

static FILE *tree_fopen(const char *path, const char *mode)
{
    char tree[1024];
    TreeEntry e;
    FILE *f;
    int fd;

    if (mode[0] != 'r' || strchr(mode, '+')) {
        errno = EROFS;
        return NULL;
    }
    if (!lookup(path, &e, tree, sizeof tree) || e.is_dir) {
        errno = ENOENT;
        return NULL;
    }
    if ((fd = tree_open(tree, e.id)) < 0) {
        errno = EACCES;
        return NULL;
    }
    if (!(f = fdopen(fd, "rb")))
        close(fd);
    return f;
}

static int tree_info(const char *path, PlatformPathInfo *out)
{
    char tree[1024];
    TreeEntry e;

    if (!lookup(path, &e, tree, sizeof tree))
        return 0;
    out->is_dir = e.is_dir;
    out->size = e.size;
    out->created = out->modified = out->accessed = e.modified;
    return 1;
}

const HostFs hostfs_tree = {tree_list, tree_fopen, tree_info};
