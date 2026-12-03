/*
 * Dungeon Quest 64
 * First playable prototype: shared first-person party dungeon.
 *
 * Build target: Nintendo 64 + libdragon SDK.
 * Controls (port 1 for now):
 *   D-pad Up    : move forward
 *   D-pad Down  : move backward
 *   D-pad Left  : turn left
 *   D-pad Right : turn right
 *   A           : attack (prototype message)
 *
 * Multiplayer note:
 * This first prototype establishes the dungeon loop and display.
 * Four-player character actions and drop-in/drop-out logic will be
 * added in a later milestone.
 */

#include <libdragon.h>
#include <stdbool.h>
#include <stdio.h>

#define MAP_W 9
#define MAP_H 9

static const char dungeon[MAP_H][MAP_W + 1] = {
    "#########",
    "#.......#",
    "#.###...#",
    "#...#...#",
    "###.#.###",
    "#...#...#",
    "#.......#",
    "#.......#",
    "#########"
};

static int player_x = 1;
static int player_y = 1;
static int facing = 1; /* 0 north, 1 east, 2 south, 3 west */
static const char *status_text = "Find the stairs. Beware the dark.";

static const int dx[4] = { 0, 1, 0, -1 };
static const int dy[4] = { -1, 0, 1, 0 };

static bool can_move_to(int x, int y)
{
    if (x < 0 || x >= MAP_W || y < 0 || y >= MAP_H)
        return false;

    return dungeon[y][x] != '#';
}

static void move_player(int distance)
{
    int nx = player_x + dx[facing] * distance;
    int ny = player_y + dy[facing] * distance;

    if (can_move_to(nx, ny)) {
        player_x = nx;
        player_y = ny;
        status_text = "Your footsteps echo through the dungeon.";
    } else {
        status_text = "A stone wall blocks your way.";
    }
}

static void draw_dungeon(display_context_t disp)
{
    char line[32];
    int x, y;

    graphics_set_color(0xFFFFFFFF, 0x00000000);
    graphics_draw_text(disp, 12, 10, "DUNGEON QUEST 64");
    graphics_draw_text(disp, 12, 25, "THE FIRST DESCENT");

    graphics_set_color(0xD0D0D0FF, 0x00000000);
    graphics_draw_text(disp, 12, 48, "PARTY VIEW - PORT 1");

    /* A simple map is shown during this early prototype. */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (x == player_x && y == player_y) {
                line[x] = '@';
            } else {
                line[x] = dungeon[y][x] == '#' ? '#' : '.';
            }
        }
        line[MAP_W] = '\0';
        graphics_draw_text(disp, 28, 68 + y * 12, line);
    }

    graphics_set_color(0xFFFFFFFF, 0x00000000);
    graphics_draw_text(disp, 150, 72, "CONTROLS");
    graphics_draw_text(disp, 150, 88, "D-PAD: MOVE");
    graphics_draw_text(disp, 150, 101, "A: ATTACK");
    graphics_draw_text(disp, 150, 114, "START: RESET");

    graphics_draw_text(disp, 150, 145, "FACING:");
    switch (facing) {
        case 0: graphics_draw_text(disp, 150, 160, "NORTH"); break;
        case 1: graphics_draw_text(disp, 150, 160, "EAST");  break;
        case 2: graphics_draw_text(disp, 150, 160, "SOUTH"); break;
        default: graphics_draw_text(disp, 150, 160, "WEST"); break;
    }

    graphics_set_color(0xA0E0A0FF, 0x00000000);
    graphics_draw_text(disp, 12, 190, status_text);

    graphics_set_color(0xFFFFFFFF, 0x00000000);
    snprintf(line, sizeof(line), "POSITION: %d, %d", player_x, player_y);
    graphics_draw_text(disp, 12, 215, line);
}

int main(void)
{
    display_context_t disp;

    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2,
                 GAMMA_NONE, FILTERS_RESAMPLE);
    controller_init();

    while (true) {
        struct controller_data keys;

        controller_scan();
        keys = get_keys_down();

        if (keys.c[0].up)
            move_player(1);
        if (keys.c[0].down)
            move_player(-1);
        if (keys.c[0].left) {
            facing = (facing + 3) & 3;
            status_text = "You turn left.";
        }
        if (keys.c[0].right) {
            facing = (facing + 1) & 3;
            status_text = "You turn right.";
        }
        if (keys.c[0].A)
            status_text = "You swing your weapon. No enemy nearby.";
        if (keys.c[0].start) {
            player_x = 1;
            player_y = 1;
            facing = 1;
            status_text = "The party returns to the entrance.";
        }

        while (!(disp = display_lock())) { }
        graphics_fill_screen(disp, 0x101820FF);
        draw_dungeon(disp);
        display_show(disp);
    }

    return 0;
}
