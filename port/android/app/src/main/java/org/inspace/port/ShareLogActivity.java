package org.inspace.port;

import android.app.Activity;
import android.content.ClipData;
import android.content.ContentProvider;
import android.content.ContentValues;
import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.database.MatrixCursor;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import android.provider.OpenableColumns;
import android.widget.Toast;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.io.RandomAccessFile;
import java.util.Date;

/**
 * Share log, the app icon's long-press shortcut (res/xml/shortcuts.xml) and the launcher's button:
 * the device, the game folder's INSPACE.INI, WIN.INI and the port's PORT.LOG, the drives, and the
 * app's recent system log (which holds native crashes) in one
 * text file, handed to Android's share sheet.  It runs in a process of its own, so it works when
 * the game won't start.
 */
public class ShareLogActivity extends Activity {
    static final String AUTHORITY = "org.inspace.port.log";
    static final String FILE = "inspace_log.txt";
    private static final int PORT_LOG_MAX = 256 * 1024;
    private static final String LOGCAT_LINES = "4000";

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        try {
            write(this);
            Uri uri = Uri.parse("content://" + AUTHORITY + "/" + FILE);
            Intent send = new Intent(Intent.ACTION_SEND)
                    .setType("text/plain")
                    .putExtra(Intent.EXTRA_SUBJECT, getString(R.string.share_log_subject))
                    .putExtra(Intent.EXTRA_STREAM, uri)
                    .addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
            send.setClipData(ClipData.newRawUri(getString(R.string.share_log_subject), uri));
            startActivity(Intent.createChooser(send, getString(R.string.share_log))
                    .addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION));
        } catch (Exception e) {
            Toast.makeText(this, getString(R.string.share_log_failed, e.toString()), Toast.LENGTH_LONG).show();
        }
        finish();
    }

    static File file(Context c) {
        return new File(c.getCacheDir(), FILE);
    }

    private static void write(Context c) throws IOException {
        try (PrintWriter w = new PrintWriter(file(c), "UTF-8")) {
            String version = "?";
            try {
                version = c.getPackageManager().getPackageInfo(c.getPackageName(), 0).versionName;
            } catch (Exception ignored) {
                // the version line says "?"
            }
            w.println("Inner Space port " + version + ", Android " + Build.VERSION.RELEASE + " (API "
                    + Build.VERSION.SDK_INT + "), " + Build.MANUFACTURER + " " + Build.MODEL + ", "
                    + Build.SUPPORTED_ABIS[0]);
            w.println("Made " + new Date());
            File games = c.getExternalFilesDir(null);
            if (games != null) {
                w.println();
                w.println("=== Game folder " + games + " ===");
                String[] names = games.list();
                w.println(names == null ? "(can't list it)" : android.text.TextUtils.join(", ", names));
                tail(w, "INSPACE.INI", new File(games, "INSPACE.INI"));
                tail(w, "WIN.INI", new File(games, "WIN.INI"));
                tail(w, "PORT.LOG", new File(games, "PORT.LOG"));
            }
            w.println();
            w.println("=== Drives (D: onward) ===");
            w.println(Drives.lines(c).trim());
            w.println();
            w.println("=== Log ===");
            Process p = Runtime.getRuntime().exec(new String[] {"logcat", "-d", "-v", "time", "-t", LOGCAT_LINES});
            try (BufferedReader r = new BufferedReader(new InputStreamReader(p.getInputStream(), "UTF-8"))) {
                for (String line; (line = r.readLine()) != null; ) {
                    w.println(line);
                }
            }
        }
    }

    /** A file's last PORT_LOG_MAX bytes: the latest lines are at its end. */
    private static void tail(PrintWriter w, String title, File f) {
        if (!f.isFile()) {
            return;
        }
        w.println();
        w.println("=== " + title + " (" + new Date(f.lastModified()) + ") ===");
        try (RandomAccessFile r = new RandomAccessFile(f, "r")) {
            long from = Math.max(0, r.length() - PORT_LOG_MAX);
            byte[] b = new byte[(int) (r.length() - from)];
            r.seek(from);
            r.readFully(b);
            w.println(new String(b, "UTF-8").trim());
        } catch (IOException e) {
            w.println("(can't read it)");
        }
    }

    /** The log file, read-only, for the app it is shared with. */
    public static class Provider extends ContentProvider {
        @Override
        public boolean onCreate() {
            return true;
        }

        @Override
        public ParcelFileDescriptor openFile(Uri uri, String mode) throws FileNotFoundException {
            return ParcelFileDescriptor.open(file(getContext()), ParcelFileDescriptor.MODE_READ_ONLY);
        }

        @Override
        public String getType(Uri uri) {
            return "text/plain";
        }

        @Override
        public Cursor query(Uri uri, String[] projection, String selection, String[] args, String sort) {
            MatrixCursor m = new MatrixCursor(new String[] {OpenableColumns.DISPLAY_NAME, OpenableColumns.SIZE});
            m.addRow(new Object[] {FILE, file(getContext()).length()});
            return m;
        }

        @Override
        public Uri insert(Uri uri, ContentValues values) {
            return null;
        }

        @Override
        public int delete(Uri uri, String selection, String[] args) {
            return 0;
        }

        @Override
        public int update(Uri uri, ContentValues values, String selection, String[] args) {
            return 0;
        }
    }
}
