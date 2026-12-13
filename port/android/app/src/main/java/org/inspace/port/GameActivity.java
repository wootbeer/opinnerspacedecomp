package org.inspace.port;

import android.os.Bundle;
import android.system.ErrnoException;
import android.system.Os;
import android.util.Log;

import org.libsdl.app.SDLActivity;

/**
 * The game: SDL3 and the port (libinspace.so), which does everything else in C.  The drives
 * (Drives) go to it in INSPACE_DRIVES.
 */
public class GameActivity extends SDLActivity {
    @Override
    protected void onCreate(Bundle state) {
        try {
            Os.setenv(Drives.ENV, Drives.lines(this), true);
        } catch (ErrnoException e) {
            Log.w("InnerSpace", "drives: " + e);
        }
        super.onCreate(state);
    }

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL3", "inspace"};
    }
}
