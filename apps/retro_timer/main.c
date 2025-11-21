#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>

static void draw_callback(Canvas* canvas, void* ctx) {
    (void)ctx;
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(canvas, 64, 18, AlignCenter, "Retro Timer");
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str_aligned(canvas, 64, 36, AlignCenter, "v1.0");
    canvas_draw_str_aligned(canvas, 64, 52, AlignCenter, "Press BACK to exit");
}

static void input_callback(InputEvent* event, void* ctx) {
    (void)ctx;
    if(event->type == InputTypeShort && event->key == InputKeyBack) {
        furi_app_stop(0);
    }
}

int32_t retro_timer_app(void* p) {
    UNUSED(p);

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, draw_callback, NULL);
    view_port_input_callback_set(view_port, input_callback, NULL);

    Gui* gui = furi_record_open("gui");
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    while(1) {
        view_port_update(view_port);
        furi_delay_ms(200);
    }

    gui_remove_view_port(gui, view_port);
    view_port_free(view_port);
    furi_record_close("gui");
    return 0;
}
