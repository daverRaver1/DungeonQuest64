
#include <libdragon.h>

int main(void)
{
    debug_init_isviewer();
    debug_init_usblog();

    display_init(
        RESOLUTION_320x240,
        DEPTH_16_BPP,
        2,
        GAMMA_NONE,
        FILTERS_RESAMPLE
    );

    controller_init();

    while (1)
    {
        controller_scan();

        surface_t *screen = display_get();

        graphics_fill_screen(screen, 0x0000);

        graphics_draw_text(
            screen,
            90,
            100,
            "DUNGEON QUEST 64"
        );

        graphics_draw_text(
            screen,
            105,
            125,
            "FOUR PLAYER RPG"
        );

        display_show(screen);
    }

    return 0;
}
