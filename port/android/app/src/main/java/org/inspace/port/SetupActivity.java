package org.inspace.port;

import android.Manifest;
import android.app.Activity;
import android.app.AlertDialog;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.graphics.Color;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.text.InputType;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;

import java.io.File;
import java.util.List;
import java.util.Locale;

/**
 * The launcher: Play once the game's files are in the game folder (the app's external files
 * folder, which the port's platform_data_dir() names); importing them from the player's own copy;
 * and the drives (Drives).  Folders are picked with the system's folder picker, or typed on
 * devices without one (Android TV).  Game files found a few folders down the game folder (a folder
 * that holds the game folder was copied there) are moved up to it.  The master disks' compressed
 * files (INSPACE.EX_, ...) count: the port expands them on start.  After Descent-GX's asset picker.
 */
public class SetupActivity extends Activity {
    private static final int PICK_IMPORT = 1;
    private static final int PICK_DRIVE = 2;
    private static final int ASK_READ = 3;

    private String error;

    private interface FolderFn {
        void take(File dir);
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        AppsDrive.refresh(this);
        showLauncher();
    }

    private File gameFolder() {
        return getExternalFilesDir(null);
    }

    /** True when the game folder holds the game, after moving it up from a folder below. */
    private boolean haveGame() {
        File dir = gameFolder();
        GameImport.Source found = dir != null
                ? GameImport.findGame(this, GameImport.Source.fromFile(dir), GameImport.SEARCH_DEPTH) : null;
        if (found == null) {
            return false;
        }
        File[] files = found.file.listFiles();
        if (!found.file.equals(dir) && files != null) {
            for (File f : files) {
                if (!f.renameTo(new File(dir, f.getName()))) {
                    return false;
                }
            }
        }
        return found.file.equals(dir) || haveGame();     // moved up: look again
    }

    private int dp(float v) {
        return (int) (v * getResources().getDisplayMetrics().density);
    }

    private TextView text(LinearLayout page, String s, float size, int color) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(size);
        t.setTextColor(color);
        t.setPadding(0, dp(8), 0, dp(8));
        page.addView(t);
        return t;
    }

    private Button button(LinearLayout parent, int label, View.OnClickListener click) {
        Button b = new Button(this);
        b.setText(label);
        b.setOnClickListener(click);
        parent.addView(b);
        return b;
    }

    private LinearLayout page() {
        LinearLayout page = new LinearLayout(this);
        page.setOrientation(LinearLayout.VERTICAL);
        page.setPadding(dp(24), dp(24), dp(24), dp(24));
        ScrollView scroll = new ScrollView(this);
        scroll.setBackgroundColor(Color.BLACK);
        scroll.addView(page);
        setContentView(scroll);
        return page;
    }

    private void showLauncher() {
        LinearLayout page = page();
        boolean ready = haveGame();
        File dir = gameFolder();
        String path = dir != null ? dir.getPath() : "?";
        text(page, getString(R.string.app_name), 24, Color.WHITE);
        text(page, ready ? getString(R.string.setup_ready, path) : getString(R.string.setup_missing, path), 16,
                Color.LTGRAY);
        if (error != null) {
            text(page, error, 16, Color.rgb(255, 120, 120));
            error = null;
        }
        Button play = button(page, R.string.setup_play, v -> {
            v.setEnabled(false);
            AppsDrive.then(() -> runOnUiThread(() -> {
                startActivity(new Intent(this, GameActivity.class));
                finish();
            }));
        });
        play.setEnabled(ready);
        button(page, R.string.setup_import, v -> pickFolder(PICK_IMPORT));
        button(page, R.string.setup_import_path, v -> typeFolder(R.string.import_path_title, this::importFrom));
        if (TouchControls.available(this)) {
            button(page, TouchControls.leftHanded(this) ? R.string.touch_left : R.string.touch_right, v -> {
                boolean left = !TouchControls.leftHanded(this);
                TouchControls.setLeftHanded(this, left);
                ((Button) v).setText(left ? R.string.touch_left : R.string.touch_right);
            });
        }

        text(page, getString(R.string.drives_title), 20, Color.WHITE);
        text(page, getString(R.string.drives_about), 14, Color.LTGRAY);
        TextView apps = text(page, getString(R.string.drive_row, 'D', AppsDrive.LABEL,
                getString(R.string.drive_apps)), 16, Color.WHITE);
        apps.setPadding(0, 0, 0, 0);
        List<Drives.Drive> drives = Drives.load(this);
        for (int i = 0; i < drives.size(); i++) {
            int index = i;
            LinearLayout row = new LinearLayout(this);
            row.setGravity(Gravity.CENTER_VERTICAL);
            TextView name = new TextView(this);
            name.setText(getString(R.string.drive_row, (char) (Drives.FIRST + i), drives.get(i).label, where(drives.get(i))));
            name.setTextColor(Color.WHITE);
            name.setTextSize(16);
            row.addView(name, new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1));
            button(row, R.string.drive_remove, v -> {
                Drives.remove(this, index);
                showLauncher();
            });
            page.addView(row);
        }
        boolean room = drives.size() < Drives.MAX;
        button(page, R.string.drive_add, v -> pickFolder(PICK_DRIVE)).setEnabled(room);
        button(page, R.string.drive_add_path, v -> typeFolder(R.string.drive_path_title, this::addDrive))
                .setEnabled(room);
        button(page, R.string.share_log, v -> startActivity(new Intent(this, ShareLogActivity.class)));
        if (ready) {
            play.requestFocus();
        }
    }

    /** Where a drive's folder is, readably: a tree's document id ("primary:Games") or the path. */
    private static String where(Drives.Drive d) {
        if (!d.isTree()) {
            return d.folder;
        }
        try {
            return DocumentsContract.getTreeDocumentId(Uri.parse(d.folder));
        } catch (RuntimeException e) {
            return d.folder;
        }
    }

    /**
     * True if ACTION_OPEN_DOCUMENT_TREE opens a real folder picker.  Android TV builds often have
     * none but a "framework package stubs" app that claims the intent and only says there is no app
     * for it, so no ActivityNotFoundException comes.
     */
    private boolean hasFolderPicker() {
        ResolveInfo ri = getPackageManager().resolveActivity(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE),
                PackageManager.MATCH_DEFAULT_ONLY);
        return ri != null && ri.activityInfo != null
                && !ri.activityInfo.packageName.toLowerCase(Locale.ROOT).contains("stub");
    }

    private void pickFolder(int request) {
        FolderFn typed = request == PICK_IMPORT ? this::importFrom : this::addDrive;
        int title = request == PICK_IMPORT ? R.string.import_path_title : R.string.drive_path_title;
        if (!hasFolderPicker()) {
            typeFolder(title, typed);
            return;
        }
        try {
            startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), request);
        } catch (ActivityNotFoundException e) {
            typeFolder(title, typed);
        }
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        Uri tree = result == RESULT_OK && data != null ? data.getData() : null;
        if (tree == null) {
            return;
        }
        if (request == PICK_IMPORT) {
            importFrom(GameImport.Source.fromTree(tree));
        } else if (request == PICK_DRIVE) {
            try {
                Drives.add(this, Drives.fromTree(this, tree));
            } catch (RuntimeException e) {
                error = getString(R.string.drive_failed, e.getMessage());
            }
            showLauncher();
        }
    }

    /**
     * Asks for a folder's path; done gets it once it can be read.  Most folders outside the app's
     * own need the folder picker on Android 11 and later; before, the storage permission.
     */
    private void typeFolder(int title, FolderFn done) {
        EditText input = new EditText(this);
        input.setSingleLine(true);
        input.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_URI);
        input.setText(Environment.getExternalStorageDirectory().getPath());
        input.setSelection(input.getText().length());
        AlertDialog dialog = new AlertDialog.Builder(this)
                .setTitle(title)
                .setMessage(R.string.path_about)
                .setView(input)
                .setPositiveButton(android.R.string.ok, null)
                .setNegativeButton(android.R.string.cancel, null)
                .create();
        dialog.show();
        // Set after show() so the dialog stays open on a folder that can't be read.
        dialog.getButton(AlertDialog.BUTTON_POSITIVE).setOnClickListener(v -> {
            File dir = new File(input.getText().toString().trim());
            if (dir.isDirectory() && dir.listFiles() != null) {
                dialog.dismiss();
                done.take(dir);
                return;
            }
            if (Build.VERSION.SDK_INT >= 23 && Build.VERSION.SDK_INT <= 32
                    && checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE) != PackageManager.PERMISSION_GRANTED) {
                requestPermissions(new String[] {Manifest.permission.READ_EXTERNAL_STORAGE}, ASK_READ);
            }
            Toast.makeText(this, dir.isDirectory() ? R.string.path_unreadable : R.string.path_missing,
                    Toast.LENGTH_LONG).show();
        });
    }

    private void addDrive(File dir) {
        Drives.add(this, new Drives.Drive(dir.getPath(), dir.getName()));
        showLauncher();
    }

    private void importFrom(File dir) {
        importFrom(GameImport.Source.fromFile(dir));
    }

    private void importFrom(GameImport.Source picked) {
        LinearLayout page = page();
        page.setGravity(Gravity.CENTER);
        ProgressBar bar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
        bar.setMax(1000);
        page.addView(bar, new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT));
        TextView status = text(page, getString(R.string.import_looking), 16, Color.WHITE);
        GameImport.Progress progress = (s, done, total) -> runOnUiThread(() -> {
            status.setText(s);
            bar.setProgress(total > 0 ? (int) (done * 1000 / total) : 0);
        });
        new Thread(() -> {
            String failed;
            try {
                GameImport.Source game = GameImport.findGame(this, picked, GameImport.SEARCH_DEPTH);
                failed = game == null ? getString(R.string.import_not_found)
                        : GameImport.copy(this, game, gameFolder(), progress);
            } catch (RuntimeException e) {
                failed = e.toString();
            }
            String result = failed;
            runOnUiThread(() -> {
                error = result != null ? getString(R.string.import_failed, result) : null;
                showLauncher();
            });
        }, "import").start();
    }
}
