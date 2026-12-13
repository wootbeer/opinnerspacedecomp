package org.inspace.port;

import android.os.Bundle;
import android.system.ErrnoException;
import android.system.Os;
import android.util.Log;
import android.view.ViewConfiguration;
import android.view.ViewGroup;

import org.libsdl.app.SDLActivity;

/**
 * The game: SDL3 and the port (libinspace.so), which does everything else in C.  The drives
 * (Drives) go to it in INSPACE_DRIVES; with a touchscreen, the touch controls (TouchControls) over it.
 * Full screen (Immersive).  A double click is two taps within the system's double-tap time, as
 * Windows took its double-click time from the system.
 */
public class GameActivity extends SDLActivity {
    @Override
    protected void onCreate(Bundle state) {
        boolean touch = TouchControls.available(this);
        try {
            Os.setenv(Drives.ENV, Drives.lines(this), true);
            Os.setenv("SDL_MOUSE_DOUBLE_CLICK_TIME", String.valueOf(ViewConfiguration.getDoubleTapTimeout()), true);
            if (touch) {
                Os.setenv(TouchControls.ENV, "1", true);
            }
        } catch (ErrnoException e) {
            Log.w("InnerSpace", "environment: " + e);
        }
        super.onCreate(state);
        Immersive.keep(this);
        if (touch && mLayout != null) {
            mLayout.addView(new TouchControls(this), new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));
        }
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            Immersive.apply(this);
        }
    }

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL3", "inspace"};
    }
}
