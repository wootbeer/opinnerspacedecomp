package org.inspace.port;

import android.content.Context;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;

/**
 * Finding the player's game folder (the one with INSPACE.EXE, or the master disks' INSPACE.EX_) in
 * a picked folder -- a Storage Access Framework tree or a typed path -- and copying it, with its
 * subfolders, into the game folder.  After Descent-GX's DataImporter.
 */
final class GameImport {
    static final int SEARCH_DEPTH = 3;
    private static final String[] GAME_FILES = {"INSPACE.EXE", "INSPACE.EX_"};

    /** A file or folder: a document of a tree, or a plain File. */
    static final class Source {
        final String name;
        final boolean isDir;
        final long size;
        final Uri tree;
        final String id;
        final File file;

        private Source(String name, boolean isDir, long size, Uri tree, String id, File file) {
            this.name = name;
            this.isDir = isDir;
            this.size = size;
            this.tree = tree;
            this.id = id;
            this.file = file;
        }

        static Source fromTree(Uri tree) {
            return new Source("", true, 0, tree, DocumentsContract.getTreeDocumentId(tree), null);
        }

        static Source fromFile(File f) {
            return new Source(f.getName(), f.isDirectory(), f.isDirectory() ? 0 : f.length(), null, null, f);
        }

        Uri uri() {
            return file != null ? Uri.fromFile(file) : DocumentsContract.buildDocumentUriUsingTree(tree, id);
        }
    }

    interface Progress {
        void update(String text, long done, long total);
    }

    private GameImport() {
    }

    static List<Source> children(Context c, Source dir) {
        List<Source> out = new ArrayList<>();
        if (dir.file != null) {
            File[] files = dir.file.listFiles();
            if (files != null) {
                for (File f : files) {
                    out.add(Source.fromFile(f));
                }
            }
            return out;
        }
        Uri uri = DocumentsContract.buildChildDocumentsUriUsingTree(dir.tree, dir.id);
        String[] columns = {Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE,
            Document.COLUMN_SIZE};
        try (Cursor cur = c.getContentResolver().query(uri, columns, null, null, null)) {
            while (cur != null && cur.moveToNext()) {
                String name = cur.getString(1);
                if (name != null) {
                    boolean isDir = Document.MIME_TYPE_DIR.equals(cur.getString(2));
                    out.add(new Source(name, isDir, cur.isNull(3) ? 0 : cur.getLong(3), dir.tree, cur.getString(0),
                            null));
                }
            }
        }
        return out;
    }

    private static boolean holdsGame(List<Source> children) {
        for (Source s : children) {
            for (String name : GAME_FILES) {
                if (!s.isDir && s.name.equalsIgnoreCase(name)) {
                    return true;
                }
            }
        }
        return false;
    }

    /** The folder at most depth levels below dir that holds the game, or null. */
    static Source findGame(Context c, Source dir, int depth) {
        List<Source> children = children(c, dir);
        if (holdsGame(children)) {
            return dir;
        }
        for (Source s : children) {
            Source found = s.isDir && depth > 0 ? findGame(c, s, depth - 1) : null;
            if (found != null) {
                return found;
            }
        }
        return null;
    }

    private static final class Job {
        final Source src;
        final String path;

        Job(Source src, String path) {
            this.src = src;
            this.path = path;
        }
    }

    private static void collect(Context c, Source dir, String path, List<Job> jobs) {
        for (Source s : children(c, dir)) {
            if (s.isDir) {
                collect(c, s, path + s.name + "/", jobs);
            } else {
                jobs.add(new Job(s, path + s.name));
            }
        }
    }

    /**
     * Copies folder from, with its subfolders, into to (each file through a .tmp file, so a failed
     * copy leaves no cut-off file; files already there with the same size are kept).  Runs on a
     * background thread.  Returns null, or what went wrong.
     */
    static String copy(Context c, Source from, File to, Progress progress) {
        List<Job> jobs = new ArrayList<>();
        collect(c, from, "", jobs);
        long total = 0;
        for (Job j : jobs) {
            total += j.src.size;
        }
        long done = 0;
        int n = 0;
        byte[] buf = new byte[256 * 1024];
        for (Job j : jobs) {
            File dest = new File(to, j.path);
            File temp = new File(dest.getPath() + ".tmp");
            n++;
            if (dest.length() == j.src.size && dest.isFile()) {
                done += j.src.size;
                continue;
            }
            progress.update(c.getString(R.string.import_copying, j.path, n, jobs.size()), done, total);
            File parent = dest.getParentFile();
            try {
                if (parent == null || !parent.isDirectory() && !parent.mkdirs()) {
                    throw new IOException("cannot make " + parent);
                }
                try (InputStream in = c.getContentResolver().openInputStream(j.src.uri());
                        OutputStream out = new FileOutputStream(temp)) {
                    if (in == null) {
                        throw new IOException("cannot read it");
                    }
                    for (int r; (r = in.read(buf)) > 0; ) {
                        out.write(buf, 0, r);
                        done += r;
                    }
                }
                if (dest.exists() && !dest.delete() || !temp.renameTo(dest)) {
                    throw new IOException("cannot replace it");
                }
            } catch (IOException | RuntimeException e) {
                //noinspection ResultOfMethodCallIgnored
                temp.delete();
                return j.path + ": " + e.getMessage();
            }
        }
        progress.update("", total, total);
        return null;
    }
}
