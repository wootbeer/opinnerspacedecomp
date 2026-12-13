package org.inspace.port;

import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.ParcelFileDescriptor;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.util.Log;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * The drives: D: the apps drive (AppsDrive), then folders the player adds on the launcher
 * (SetupActivity), E: onward in the order added, which the game reads in place.  A folder is a document tree from the system's folder
 * picker (kept with a persisted read permission) or a typed path.  The list is kept in the app's
 * preferences as INSPACE_DRIVES lines, "folder TAB label" (port/src/platform/hostfs.h); GameActivity
 * sets them for the port after the apps drive's.  The static methods at the end are the Storage Access Framework
 * for the port's native code (src/platform/tree_android.c).
 */
final class Drives {
    static final String ENV = "INSPACE_DRIVES";
    static final char FIRST = 'E';
    static final int MAX = 'Z' - FIRST + 1;
    private static final String PREFS = "drives";
    private static final String TAG = "InnerSpace";

    static final class Drive {
        final String folder;
        final String label;

        Drive(String folder, String label) {
            this.folder = folder;
            this.label = label.replaceAll("[\\t\\n\\r]", " ");
        }

        boolean isTree() {
            return folder.startsWith("content://");
        }
    }

    private Drives() {
    }

    /** All the drives as INSPACE_DRIVES has them. */
    static String lines(Context c) {
        return AppsDrive.line(c) + saved(c);
    }

    private static String saved(Context c) {
        return c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).getString(ENV, "");
    }

    /** The player's drives. */
    static List<Drive> load(Context c) {
        List<Drive> list = new ArrayList<>();
        for (String line : saved(c).split("\n")) {
            int tab = line.indexOf('\t');
            if (tab > 0) {
                list.add(new Drive(line.substring(0, tab), line.substring(tab + 1)));
            }
        }
        return list;
    }

    private static void save(Context c, List<Drive> list) {
        StringBuilder b = new StringBuilder();
        for (Drive d : list) {
            b.append(d.folder).append('\t').append(d.label).append('\n');
        }
        c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit().putString(ENV, b.toString()).apply();
    }

    static void add(Context c, Drive drive) {
        List<Drive> list = load(c);
        list.add(drive);
        save(c, list);
    }

    static void remove(Context c, int index) {
        List<Drive> list = load(c);
        Drive d = list.remove(index);
        save(c, list);
        if (d.isTree()) {
            try {
                c.getContentResolver().releasePersistableUriPermission(Uri.parse(d.folder),
                        Intent.FLAG_GRANT_READ_URI_PERMISSION);
            } catch (SecurityException e) {
                Log.w(TAG, "release " + d.folder + ": " + e);
            }
        }
    }

    /** A picked tree as a drive, its label the tree's own name. */
    static Drive fromTree(Context c, Uri tree) {
        c.getContentResolver().takePersistableUriPermission(tree, Intent.FLAG_GRANT_READ_URI_PERMISSION);
        String label = "";
        Uri root = DocumentsContract.buildDocumentUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree));
        try (Cursor cur = c.getContentResolver().query(root, new String[] {Document.COLUMN_DISPLAY_NAME},
                null, null, null)) {
            if (cur != null && cur.moveToFirst() && cur.getString(0) != null) {
                label = cur.getString(0);
            }
        } catch (RuntimeException e) {
            Log.w(TAG, "name of " + tree + ": " + e);
        }
        return new Drive(tree.toString(), label);
    }

    // The native side's Storage Access Framework.

    static String rootId(String tree) {
        return DocumentsContract.getTreeDocumentId(Uri.parse(tree));
    }

    /** The documents in folder id: {ids, names, sizes (-1: a folder), modified (seconds)}, or null. */
    static Object[] children(Context c, String tree, String id) {
        Uri uri = DocumentsContract.buildChildDocumentsUriUsingTree(Uri.parse(tree), id);
        String[] columns = {Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE,
            Document.COLUMN_SIZE, Document.COLUMN_LAST_MODIFIED};
        try (Cursor cur = c.getContentResolver().query(uri, columns, null, null, null)) {
            if (cur == null) {
                return null;
            }
            int n = cur.getCount();
            String[] ids = new String[n];
            String[] names = new String[n];
            long[] sizes = new long[n];
            long[] modified = new long[n];
            int k = 0;
            while (k < n && cur.moveToNext()) {
                if (cur.getString(0) == null || cur.getString(1) == null) {
                    continue;
                }
                ids[k] = cur.getString(0);
                names[k] = cur.getString(1);
                sizes[k] = Document.MIME_TYPE_DIR.equals(cur.getString(2)) ? -1 : cur.isNull(3) ? 0 : cur.getLong(3);
                modified[k] = cur.isNull(4) ? 0 : cur.getLong(4) / 1000;
                k++;
            }
            return new Object[] {Arrays.copyOf(ids, k), Arrays.copyOf(names, k), Arrays.copyOf(sizes, k),
                Arrays.copyOf(modified, k)};
        } catch (RuntimeException e) {
            Log.w(TAG, "list " + uri + ": " + e);
            return null;
        }
    }

    /** A file descriptor to read document id from (the caller closes it), or -1. */
    static int open(Context c, String tree, String id) {
        Uri uri = DocumentsContract.buildDocumentUriUsingTree(Uri.parse(tree), id);
        try {
            ParcelFileDescriptor fd = c.getContentResolver().openFileDescriptor(uri, "r");
            return fd != null ? fd.detachFd() : -1;
        } catch (Exception e) {
            Log.w(TAG, "open " + uri + ": " + e);
            return -1;
        }
    }
}
