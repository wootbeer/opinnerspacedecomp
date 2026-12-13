package org.inspace.port;

import android.app.Activity;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;

/**
 * Full screen for the game: the status and navigation bars hidden, a swipe from the edge showing
 * them for a moment over the game, which is laid out behind them so they never resize it; into the
 * display cutout too (the picture's black bars are there).  Whenever the bars show up and stay
 * (SDL setting the window's style, the system) they are hidden again a moment later.  After
 * Descent-GX's Immersive.
 */
final class Immersive {
    private Immersive() {
    }

    private static final long AGAIN_MS = 1500;     // long enough for a swipe to show them on purpose

    /** Hides the bars now and keeps them hidden (from onCreate, after SDL's) */
    @SuppressWarnings("deprecation")
    static void keep(Activity a) {
        Window w = a.getWindow();
        Handler handler = new Handler(Looper.getMainLooper());
        Runnable again = () -> {
            if (!a.isFinishing()) {
                apply(a);
            }
        };
        if (Build.VERSION.SDK_INT >= 28) {
            WindowManager.LayoutParams lp = w.getAttributes();
            lp.layoutInDisplayCutoutMode = Build.VERSION.SDK_INT >= 30
                    ? WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS
                    : WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            w.setAttributes(lp);
        }
        if (Build.VERSION.SDK_INT >= 30) {
            w.setDecorFitsSystemWindows(false);
        }
        apply(a);
        w.getDecorView().setOnSystemUiVisibilityChangeListener(visibility -> {
            if ((visibility & View.SYSTEM_UI_FLAG_HIDE_NAVIGATION) == 0
                    || (visibility & View.SYSTEM_UI_FLAG_FULLSCREEN) == 0) {
                handler.removeCallbacks(again);
                handler.postDelayed(again, AGAIN_MS);
            }
        });
    }

    /** Hides the bars (and again when the window gets the focus back) */
    @SuppressWarnings("deprecation")
    static void apply(Activity a) {
        View decor = a.getWindow().getDecorView();
        decor.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_FULLSCREEN
                | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        if (Build.VERSION.SDK_INT >= 30) {
            WindowInsetsController c = decor.getWindowInsetsController();
            if (c != null) {
                c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                c.hide(WindowInsets.Type.statusBars() | WindowInsets.Type.navigationBars());
            }
        }
    }
}
