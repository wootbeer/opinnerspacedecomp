package org.inspace.port;

import android.content.Context;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.drawable.Drawable;
import android.os.Build;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.text.Normalizer;
import java.util.Collections;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * The apps drive, D:: the device's launchable apps as the programs of a drive, for the game's
 * Navigation and waves.  A folder per kind of app (ApplicationInfo.category, Android 8 and later;
 * before, all in ALL), and in it NAME.EXE per app: its launcher icon as an icon file (.ICO,
 * 32x32, 32 bits with alpha), which the port's ExtractIcon knows by its content
 * (port/src/win/icon.c).  Made in the app's files folder off the UI thread, again whenever the apps
 * changed.
 */
final class AppsDrive {
    static final String LABEL = "APPS";
    private static final String TAG = "InnerSpace";
    private static final String PREFS = "apps";
    private static final String SIGNATURE = "signature";
    private static final int FORMAT = 1;            // what is written; a new one makes the drive again
    private static final int ICON = 32;
    private static final int RENDER = 128;          // halved down to ICON
    private static final int[] CATEGORIES = {ApplicationInfo.CATEGORY_GAME, ApplicationInfo.CATEGORY_AUDIO,
        ApplicationInfo.CATEGORY_VIDEO, ApplicationInfo.CATEGORY_IMAGE, ApplicationInfo.CATEGORY_SOCIAL,
        ApplicationInfo.CATEGORY_NEWS, ApplicationInfo.CATEGORY_MAPS, ApplicationInfo.CATEGORY_PRODUCTIVITY,
        ApplicationInfo.CATEGORY_ACCESSIBILITY};
    private static final String[] FOLDERS = {"GAMES", "AUDIO", "VIDEO", "IMAGES", "SOCIAL", "NEWS", "MAPS",
        "OFFICE", "ACCESS"};
    private static final String UNSORTED = "OTHER";
    private static final String ALL = "ALL";        // before Android 8
    private static final ExecutorService WORK = Executors.newSingleThreadExecutor();

    private AppsDrive() {
    }

    private static File folder(Context c) {
        return new File(c.getFilesDir(), "Apps");
    }

    /** The drive as an INSPACE_DRIVES line. */
    static String line(Context c) {
        return folder(c).getPath() + '\t' + LABEL + '\n';
    }

    /** Brings the drive up to date in the background. */
    static void refresh(Context c) {
        Context app = c.getApplicationContext();
        WORK.execute(() -> update(app));
    }

    /** Runs done in the background once the drive is up to date. */
    static void then(Runnable done) {
        WORK.execute(done);
    }

    private static void update(Context c) {
        PackageManager pm = c.getPackageManager();
        List<ResolveInfo> apps = pm.queryIntentActivities(
                new Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_LAUNCHER), 0);
        Collections.sort(apps, (a, b) -> id(a).compareTo(id(b)));
        String signature = signature(pm, apps);
        File dir = folder(c);
        if (dir.isDirectory() && signature.equals(
                c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).getString(SIGNATURE, ""))) {
            return;
        }
        File next = new File(c.getFilesDir(), "Apps.new");
        delete(next);
        Map<String, Set<String>> taken = new HashMap<>();
        for (ResolveInfo ri : apps) {
            String kind = kind(ri.activityInfo.applicationInfo);
            Set<String> names = taken.get(kind);
            if (names == null) {
                names = new HashSet<>();
                taken.put(kind, names);
            }
            File file = new File(new File(next, kind), dosName(ri.loadLabel(pm).toString(),
                    ri.activityInfo.packageName, names));
            try {
                write(file, ico(render(ri.loadIcon(pm))));
            } catch (IOException | RuntimeException e) {
                Log.w(TAG, "apps drive: " + ri.activityInfo.packageName + ": " + e);
            }
        }
        next.mkdirs();
        delete(dir);
        if (next.renameTo(dir)) {
            c.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit().putString(SIGNATURE, signature).apply();
        }
    }

    private static String id(ResolveInfo ri) {
        return ri.activityInfo.packageName + '/' + ri.activityInfo.name;
    }

    /** What the drive is made from: the apps, when each was installed or updated, the language. */
    private static String signature(PackageManager pm, List<ResolveInfo> apps) {
        StringBuilder b = new StringBuilder().append(FORMAT).append(Locale.getDefault());
        for (ResolveInfo ri : apps) {
            String pkg = ri.activityInfo.packageName;
            long updated = 0;
            try {
                updated = pm.getPackageInfo(pkg, 0).lastUpdateTime;
            } catch (PackageManager.NameNotFoundException e) {
                // gone since the query
            }
            b.append('\n').append(id(ri)).append(' ').append(updated);
        }
        return Integer.toHexString(b.toString().hashCode());
    }

    private static String kind(ApplicationInfo ai) {
        if (Build.VERSION.SDK_INT < 26) {
            return ALL;
        }
        for (int i = 0; i < CATEGORIES.length; i++) {
            if (ai.category == CATEGORIES[i]) {
                return FOLDERS[i];
            }
        }
        return UNSORTED;
    }

    /** Upper-case letters and digits of s, accents dropped. */
    private static String squeeze(String s) {
        return Normalizer.normalize(s, Normalizer.Form.NFD).toUpperCase(Locale.ROOT).replaceAll("[^A-Z0-9]", "");
    }

    /**
     * An 8.3 name from the app's label (else its package's last part): its first 8 letters and
     * digits, numbered as DOS aliases (NAME~2) if names has it already.
     */
    private static String dosName(String label, String pkg, Set<String> names) {
        String base = squeeze(label);
        if (base.isEmpty()) {
            base = squeeze(pkg.substring(pkg.lastIndexOf('.') + 1));
        }
        if (base.isEmpty()) {
            base = "APP";
        }
        String name = base.substring(0, Math.min(8, base.length()));
        for (int n = 2; names.contains(name); n++) {
            String tail = "~" + n;
            name = base.substring(0, Math.min(base.length(), 8 - tail.length())) + tail;
        }
        names.add(name);
        return name + ".EXE";
    }

    /** The icon at ICON x ICON, drawn larger and halved down for smooth edges. */
    private static Bitmap render(Drawable icon) {
        Bitmap b = Bitmap.createBitmap(RENDER, RENDER, Bitmap.Config.ARGB_8888);
        icon.setBounds(0, 0, RENDER, RENDER);
        icon.draw(new Canvas(b));
        while (b.getWidth() > ICON) {
            b = Bitmap.createScaledBitmap(b, b.getWidth() / 2, b.getHeight() / 2, true);
        }
        return b;
    }

    /**
     * An icon file of one image: ICONDIR, its entry, then the image as a DIB (BITMAPINFOHEADER,
     * the height counting the mask too), BGRA rows bottom-up, then the AND mask (1: transparent).
     */
    private static byte[] ico(Bitmap b) {
        int[] argb = new int[ICON * ICON];
        b.getPixels(argb, 0, ICON, 0, 0, ICON, ICON);
        int maskStride = (ICON + 31) / 32 * 4;
        int image = 40 + ICON * ICON * 4 + maskStride * ICON;
        ByteBuffer o = ByteBuffer.allocate(6 + 16 + image).order(ByteOrder.LITTLE_ENDIAN);
        o.putShort((short) 0).putShort((short) 1).putShort((short) 1);
        o.put((byte) ICON).put((byte) ICON).put((byte) 0).put((byte) 0);
        o.putShort((short) 1).putShort((short) 32).putInt(image).putInt(6 + 16);
        o.putInt(40).putInt(ICON).putInt(2 * ICON).putShort((short) 1).putShort((short) 32);
        o.putInt(0).putInt(0).putInt(0).putInt(0).putInt(0).putInt(0);
        for (int y = ICON - 1; y >= 0; y--) {
            for (int x = 0; x < ICON; x++) {
                int p = argb[y * ICON + x];
                o.put((byte) p).put((byte) (p >> 8)).put((byte) (p >> 16)).put((byte) (p >>> 24));
            }
        }
        for (int y = ICON - 1; y >= 0; y--) {
            byte[] row = new byte[maskStride];
            for (int x = 0; x < ICON; x++) {
                if (argb[y * ICON + x] >>> 24 < 128) {
                    row[x / 8] |= (byte) (0x80 >> (x % 8));
                }
            }
            o.put(row);
        }
        return o.array();
    }

    private static void write(File file, byte[] data) throws IOException {
        File dir = file.getParentFile();
        if (dir != null && !dir.isDirectory() && !dir.mkdirs()) {
            throw new IOException("can't make " + dir);
        }
        try (FileOutputStream out = new FileOutputStream(file)) {
            out.write(data);
        }
    }

    private static void delete(File f) {
        File[] files = f.listFiles();
        if (files != null) {
            for (File child : files) {
                delete(child);
            }
        }
        f.delete();
    }
}
