#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include "roster.h"
#include "game.h"

int main(void) {
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    int team_budget = 100;
    char star_player[16] = "Rookie Star";
    int player_rating = 80;
    int wins = 0;
    int losses = 0;

    bool running = true;
    while(running) {
        gfx_FillScreen(0x1C); // Menu background

        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("GRIDIRON HOOPS - FRANCHISE", 45, 20);
        gfx_PrintStringXY("1: Play Match", 60, 80);
        gfx_PrintStringXY("2: Roster & Draft", 60, 110);
        gfx_PrintStringXY("CLEAR: Quit Game", 60, 170);

        gfx_PrintStringXY("Record: ", 60, 210);
        gfx_PrintInt(wins, 2);
        gfx_PrintStringXY("-", 90, 210);
        gfx_PrintInt(losses, 2);

        gfx_SwapDraw();

        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            running = false;
        } else if (key == sk_1 || key == sk_Y1) {
            run_basketball_game(player_rating, &wins, &losses, &team_budget);
        } else if (key == sk_2 || key == sk_Y2) {
            run_roster_menu(&team_budget, star_player, &player_rating);
        }
    }

    gfx_End();
    return 0;
}
