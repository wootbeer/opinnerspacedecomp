// The picture's UI windows (dialogs, menus, the game's panels): no glow
// there.  Rectangles in the picture's texture coordinates, left, top,
// right, bottom; u_ui_count.x of them.
#define UI_RECTS 16

layout(set = 3, binding = 0) uniform Ui {
    vec4 u_ui_count;
    vec4 u_ui[UI_RECTS];
};

bool in_ui(vec2 uv)
{
    for (int i = 0; i < int(u_ui_count.x); i++)
        if (all(greaterThanEqual(uv, u_ui[i].xy)) && all(lessThan(uv, u_ui[i].zw)))
            return true;
    return false;
}
