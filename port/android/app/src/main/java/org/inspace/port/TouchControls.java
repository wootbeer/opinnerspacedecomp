package org.inspace.port;

import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.Typeface;
import android.os.Build;
import android.util.SparseArray;
import android.view.DisplayCutout;
import android.view.HapticFeedbackConstants;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowInsets;

import org.libsdl.app.SDLActivity;

import java.util.Collections;

/**
 * Touch controls: a stick and buttons over the game while the player flies a wave.  They drive the
 * port's virtual gamepad (platform_pad.c, nativeSet), so they are a gamepad like any other
 * (README.md "Gamepad"): the stick is the 1994 joystick, each button sends its pad button's keys.
 * Touches that land on no control go on to the game as the mouse, as SDL's surface would send them.
 * The flight controls show while the port says the player flies (nativeState), a small button
 * hiding all but itself; ESC and SET (F11, the port's settings) alone show at other times, also while another controller
 * is in use (a handheld's own).  ESC is the Escape key itself, so it works whichever controller the game uses.  Sizes follow the screen's height (dp bounds), inside the
 * display cutout; left-handed mirrors the layout.  After Descent-GX's TouchControls.
 */
final class TouchControls extends View {
    /** The environment variable that attaches the virtual gamepad (platform_pad.c) */
    static final String ENV = "INSPACE_TOUCH";

    static native void nativeSet(int x, int y, int buttons);

    static native int nativeState();

    private static final int FLYING = 1, OTHER_PAD = 2;     // platform_pad.c TOUCH_x
    private static final int POLL_MS = 100;

    // platform.h's PAD_x
    private static final int PAD_X = 2, PAD_Y = 3, PAD_BACK = 4, PAD_START = 5, PAD_LEFT_STICK = 6,
            PAD_LEFT_SHOULDER = 8, PAD_RIGHT_SHOULDER = 9, PAD_DOWN = 11, PAD_LEFT_TRIGGER = 14,
            PAD_RIGHT_TRIGGER = 15;
    private static final int STICK = -1, TOGGLE = -2, SETTINGS = -3;

    /**
     * A control: its pad button (or STICK, TOGGLE, SETTINGS), on the buttons' side or the stick's, in the top
     * row or the bottom cluster; its centre (dx, dy) from that corner and radius in units.
     */
    private static final class Control {
        final int pad;
        final boolean buttonSide, top;
        final float dx, dy, r;
        final String label;

        Control(int pad, boolean buttonSide, boolean top, float dx, float dy, float r, String label) {
            this.pad = pad;
            this.buttonSide = buttonSide;
            this.top = top;
            this.dx = dx;
            this.dy = dy;
            this.r = r;
            this.label = label;
        }
    }

    /** Labels: the buttons' default keys in a wave (pad.c) */
    private static final Control[] CONTROLS = {
            new Control(STICK, false, false, 3.2f, 3.4f, 2.6f, ""),
            new Control(PAD_X, true, false, 2.0f, 2.0f, 1.45f, "GUN"),
            new Control(PAD_LEFT_STICK, true, false, 4.7f, 3.2f, 1.1f, "FIRE"),
            new Control(PAD_LEFT_TRIGGER, true, false, 4.8f, 0.9f, 0.85f, "TURBO"),
            new Control(PAD_Y, true, false, 1.6f, 4.9f, 1.0f, "WPN ›"),
            new Control(PAD_DOWN, true, false, 4.3f, 5.9f, 0.95f, "BRAKE"),
            new Control(PAD_RIGHT_TRIGGER, true, false, 1.5f, 7.3f, 0.9f, "CLOAK"),
            new Control(PAD_RIGHT_SHOULDER, true, true, 1.2f, 1.2f, 0.85f, "TARGET"),
            new Control(PAD_START, true, true, 3.2f, 1.2f, 0.85f, "PERSP"),
            new Control(PAD_LEFT_SHOULDER, true, true, 1.2f, 3.2f, 0.85f, "AMBUL"),
            new Control(PAD_BACK, false, true, 1.2f, 1.2f, 0.85f, "ESC"),
            new Control(TOGGLE, false, true, 3.2f, 1.2f, 0.85f, ""),
            new Control(SETTINGS, false, true, 1.2f, 3.2f, 0.85f, "SET"),
    };
    private static final float DEAD_ZONE = 0.6f;    // the game's: the stick's middle three fifths
    private static final float OPACITY = 0.45f;
    private static final int ACCENT = Color.rgb(0xF2, 0xA5, 0x41);

    /** A finger: on a control, or the game's (control null) */
    private static final class Pointer {
        Control control;
        int device;
        float cx, cy;       // a stick's middle: where the thumb landed
        float x, y;
    }

    private final SparseArray<Pointer> pointers = new SparseArray<>();
    private final Paint fill = new Paint(Paint.ANTI_ALIAS_FLAG), stroke = new Paint(Paint.ANTI_ALIAS_FLAG),
            text = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final float density;
    private final Rect safe = new Rect();
    private boolean flying, hidden, leftHanded;
    private float unit;         // a fourteenth of the height (a 24th of the width), 22 to 40 dp
    private int sentX, sentY, sentButtons;
    private boolean otherPad, sentEscape;

    static boolean available(Context c) {
        return c.getPackageManager().hasSystemFeature("android.hardware.touchscreen");
    }

    private static SharedPreferences prefs(Context c) {
        return c.getSharedPreferences("touch", Context.MODE_PRIVATE);
    }

    static boolean leftHanded(Context c) {
        return prefs(c).getBoolean("left_handed", false);
    }

    static void setLeftHanded(Context c, boolean on) {
        prefs(c).edit().putBoolean("left_handed", on).apply();
    }

    TouchControls(Context context) {
        super(context);
        density = context.getResources().getDisplayMetrics().density;
        hidden = prefs(context).getBoolean("hidden", false);
        leftHanded = leftHanded(context);
        stroke.setStyle(Paint.Style.STROKE);
        stroke.setStrokeWidth(2 * density);
        text.setTextAlign(Paint.Align.CENTER);
        text.setTypeface(Typeface.create("sans-serif-condensed", Typeface.BOLD));
    }

    // --- When shown ---------------------------------------------------------------------------------

    private final Runnable poll = new Runnable() {
        @Override
        public void run() {
            int s = nativeState();
            boolean f = (s & FLYING) != 0;
            boolean o = (s & OTHER_PAD) != 0;
            if (f != flying || o != otherPad) {
                releaseAll();
                flying = f;
                otherPad = o;
                excludeGestures();
            }
            postDelayed(this, POLL_MS);
        }
    };

    @Override
    protected void onAttachedToWindow() {
        super.onAttachedToWindow();
        post(poll);
    }

    @Override
    protected void onDetachedFromWindow() {
        removeCallbacks(poll);
        releaseAll();
        super.onDetachedFromWindow();
    }

    // --- Geometry -----------------------------------------------------------------------------------

    @Override
    public WindowInsets onApplyWindowInsets(WindowInsets insets) {
        safe.setEmpty();
        if (Build.VERSION.SDK_INT >= 28) {
            DisplayCutout cut = insets.getDisplayCutout();
            if (cut != null) {
                safe.set(cut.getSafeInsetLeft(), cut.getSafeInsetTop(), cut.getSafeInsetRight(),
                        cut.getSafeInsetBottom());
            }
        }
        invalidate();
        return insets;
    }

    @Override
    protected void onSizeChanged(int w, int h, int oldw, int oldh) {
        unit = Math.max(22 * density, Math.min(Math.min(h / 14f, w / 24f), 40 * density));
        excludeGestures();
    }

    private float cx(Control c) {
        float margin = 0.4f * unit;
        boolean fromRight = c.buttonSide != leftHanded;
        return fromRight ? getWidth() - safe.right - margin - c.dx * unit : safe.left + margin + c.dx * unit;
    }

    private float cy(Control c) {
        float margin = 0.4f * unit;
        return c.top ? safe.top + margin + c.dy * unit : getHeight() - safe.bottom - margin - c.dy * unit;
    }

    /** Flying: all, or HIDE's SHOW alone (nothing with another controller); else ESC (the
     *  title's "ESC to play", dialogs) and SET alone */
    private boolean drawn(Control c) {
        if (!flying) {
            return c.pad == PAD_BACK || c.pad == SETTINGS;
        }
        return !otherPad && (!hidden || c.pad == TOGGLE);
    }

    /** The control under a point: buttons a little beyond their circle, the stick half again */
    private Control hit(float x, float y) {
        Control best = null;
        float bestD = Float.MAX_VALUE;
        for (Control c : CONTROLS) {
            if (!drawn(c)) {
                continue;
            }
            float reach = c.r * unit * (c.pad == STICK ? 1.5f : 1.2f);
            float d = (float) Math.hypot(x - cx(c), y - cy(c)) / reach;
            if (d <= 1 && d < bestD) {
                best = c;
                bestD = d;
            }
        }
        return best;
    }

    /** Edge swipes over the stick move it, not the system's Back (Android 10 and later) */
    private void excludeGestures() {
        if (Build.VERSION.SDK_INT < 29) {
            return;
        }
        Control stick = CONTROLS[0];
        float reach = stick.r * 1.5f * unit;
        Rect r = new Rect((int) (cx(stick) - reach), (int) (cy(stick) - reach), (int) (cx(stick) + reach),
                (int) (cy(stick) + reach));
        setSystemGestureExclusionRects(flying && !hidden ? Collections.singletonList(r)
                : Collections.<Rect>emptyList());
    }

    // --- Touches ------------------------------------------------------------------------------------

    @Override
    public boolean onTouchEvent(MotionEvent e) {
        int action = e.getActionMasked();
        int tool = e.getToolType(e.getActionIndex());
        if (action == MotionEvent.ACTION_DOWN && tool != MotionEvent.TOOL_TYPE_FINGER
                && tool != MotionEvent.TOOL_TYPE_UNKNOWN) {
            return false;   // a mouse or pen: SDL's surface
        }
        switch (action) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN: {
                int i = e.getActionIndex();
                Pointer p = new Pointer();
                p.device = e.getDeviceId();
                p.x = p.cx = e.getX(i);
                p.y = p.cy = e.getY(i);
                p.control = hit(p.x, p.y);
                pointers.put(e.getPointerId(i), p);
                if (p.control == null) {
                    toGame(p, e.getPointerId(i), MotionEvent.ACTION_DOWN, e.getPressure(i));
                } else if (p.control.pad == STICK) {
                    if (Math.hypot(p.x - cx(p.control), p.y - cy(p.control)) > p.control.r * unit) {
                        p.cx = cx(p.control);   // landed outside the circle: its own middle
                        p.cy = cy(p.control);
                    }
                } else {
                    performHapticFeedback(HapticFeedbackConstants.VIRTUAL_KEY);
                    if (p.control.pad == TOGGLE) {
                        toggle();
                    } else if (p.control.pad == SETTINGS) {
                        SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_F11);
                        SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_F11);
                    }
                }
                break;
            }
            case MotionEvent.ACTION_MOVE:
                for (int i = 0; i < e.getPointerCount(); i++) {
                    Pointer p = pointers.get(e.getPointerId(i));
                    if (p != null) {
                        p.x = e.getX(i);
                        p.y = e.getY(i);
                        if (p.control == null) {
                            toGame(p, e.getPointerId(i), MotionEvent.ACTION_MOVE, e.getPressure(i));
                        }
                    }
                }
                break;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP: {
                int i = e.getActionIndex(), id = e.getPointerId(i);
                Pointer p = pointers.get(id);
                pointers.remove(id);
                if (p != null && p.control == null) {
                    p.x = e.getX(i);
                    p.y = e.getY(i);
                    toGame(p, id, MotionEvent.ACTION_UP, 0);
                }
                break;
            }
            case MotionEvent.ACTION_CANCEL:
                releaseAll();
                break;
            default:
                break;
        }
        send();
        invalidate();
        return true;
    }

    /** A finger that is the game's, as SDLSurface sends it */
    private void toGame(Pointer p, int id, int action, float pressure) {
        float w = Math.max(1, getWidth() - 1), h = Math.max(1, getHeight() - 1);
        SDLActivity.onNativeTouch(p.device, id, action, p.x / w, p.y / h, Math.min(1, pressure));
    }

    private void toggle() {
        hidden = !hidden;
        prefs(getContext()).edit().putBoolean("hidden", hidden).apply();
        for (int i = pointers.size() - 1; i >= 0; i--) {
            Control c = pointers.valueAt(i).control;
            if (c != null && !drawn(c)) {
                pointers.removeAt(i);
            }
        }
        excludeGestures();
    }

    /** Every finger let go: the game's lifted, the pad at rest */
    private void releaseAll() {
        for (int i = 0; i < pointers.size(); i++) {
            Pointer p = pointers.valueAt(i);
            if (p.control == null) {
                toGame(p, pointers.keyAt(i), MotionEvent.ACTION_UP, 0);
            }
        }
        pointers.clear();
        send();
        invalidate();
    }

    /** The stick's offset from its middle, -1 to 1 each way (within its circle) */
    private float[] stickOffset(Pointer p) {
        float r = p.control.r * unit;
        float sx = (p.x - p.cx) / r, sy = (p.y - p.cy) / r;
        float len = (float) Math.hypot(sx, sy);
        return len > 1 ? new float[] {sx / len, sy / len} : new float[] {sx, sy};
    }

    /** What the controls hold now, to the virtual gamepad */
    private void send() {
        int x = 0, y = 0, buttons = 0;
        boolean escape = false;
        for (int i = 0; i < pointers.size(); i++) {
            Pointer p = pointers.valueAt(i);
            if (p.control == null || p.control.pad == TOGGLE || p.control.pad == SETTINGS) {
                continue;
            }
            if (p.control.pad == PAD_BACK) {
                escape = true;
            } else if (p.control.pad == STICK) {
                float[] s = stickOffset(p);
                x = Math.round(s[0] * 32767);
                y = Math.round(s[1] * 32767);
            } else {
                buttons |= 1 << p.control.pad;
            }
        }
        if (escape != sentEscape) {
            sentEscape = escape;
            if (escape) {
                SDLActivity.onNativeKeyDown(KeyEvent.KEYCODE_ESCAPE);
            } else {
                SDLActivity.onNativeKeyUp(KeyEvent.KEYCODE_ESCAPE);
            }
        }
        if (x != sentX || y != sentY || buttons != sentButtons) {
            sentX = x;
            sentY = y;
            sentButtons = buttons;
            nativeSet(x, y, buttons);
        }
    }

    // --- Drawing ------------------------------------------------------------------------------------

    private Pointer pointerOn(Control c) {
        for (int i = 0; i < pointers.size(); i++) {
            if (pointers.valueAt(i).control == c) {
                return pointers.valueAt(i);
            }
        }
        return null;
    }

    private static int withAlpha(int color, int alpha) {
        return Color.argb(Math.max(0, Math.min(255, alpha)), Color.red(color), Color.green(color), Color.blue(color));
    }

    @Override
    protected void onDraw(Canvas canvas) {
        int a = (int) (255 * OPACITY);
        for (Control c : CONTROLS) {
            if (!drawn(c)) {
                continue;
            }
            Pointer p = pointerOn(c);
            float x = cx(c), y = cy(c), r = c.r * unit;
            if (c.pad == STICK) {
                float mx = p != null ? p.cx : x, my = p != null ? p.cy : y;
                fill.setColor(Color.argb(a / 3, 0, 0, 0));
                canvas.drawCircle(mx, my, r, fill);
                stroke.setColor(withAlpha(Color.WHITE, a));
                canvas.drawCircle(mx, my, r, stroke);
                stroke.setColor(withAlpha(Color.WHITE, a / 3));
                canvas.drawCircle(mx, my, r * DEAD_ZONE, stroke);
                float[] s = p != null ? stickOffset(p) : new float[] {0, 0};
                fill.setColor(withAlpha(p != null ? ACCENT : Color.WHITE, a + 30));
                canvas.drawCircle(mx + s[0] * r, my + s[1] * r, r * 0.42f, fill);
                continue;
            }
            String label = c.pad == TOGGLE ? (hidden ? "SHOW" : "HIDE") : c.label;
            fill.setColor(p != null ? withAlpha(ACCENT, a + 40) : Color.argb(a / 2, 0, 0, 0));
            canvas.drawCircle(x, y, r, fill);
            stroke.setColor(withAlpha(Color.WHITE, a));
            canvas.drawCircle(x, y, r, stroke);
            text.setColor(withAlpha(p != null ? Color.BLACK : Color.WHITE, a + 60));
            text.setTextSize(Math.max(9 * density, r * (label.length() > 4 ? 0.36f : 0.46f)));
            Paint.FontMetrics fm = text.getFontMetrics();
            canvas.drawText(label, x, y - (fm.ascent + fm.descent) / 2, text);
        }
    }
}
