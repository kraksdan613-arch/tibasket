#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <string.h>
#include "roster.h"
#include "game.h"

int main(void) {
    // Initialize graphics and safely load default palette to prevent blue-screen crashes
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);
    gfx_SetPalette(global_palette, sizeof_global_palette, 0);

    int team_budget = 100;
    char team_name[20] = "Unassigned";
    char star_player[16] = "Rookie Star";
    int player_rating = 80;
    int wins = 0;
    int losses = 0;
    bool season_started = false;

    bool running = true;
    while(running) {
        gfx_FillScreen(0x1C);

        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("GRIDIRON HOOPS - FRANCHISE", 45, 15);

        if (!season_started) {
            gfx_PrintStringXY("1: Start New Season", 60, 80);
            gfx_PrintStringXY("2: Select Team", 60, 110);
            gfx_PrintStringXY("CLEAR: Quit Game", 60, 170);
        } else {
            gfx_PrintStringXY("Team: ", 40, 50);
            gfx_PrintStringXY(team_name, 100, 50);

            gfx_PrintStringXY("Season Standings: ", 40, 80);
            gfx_PrintInt(wins, 2);
            gfx_PrintStringXY(" - ", 75, 80);
            gfx_PrintInt(losses, 2);

            gfx_PrintStringXY("1: Play Next Match", 40, 120);
            gfx_PrintStringXY("2: Roster & Front Office", 40, 150);
            gfx_PrintStringXY("CLEAR: Main Menu", 40, 190);
        }

        gfx_SwapDraw();

        uint8_t key = 0;
        while (!(key = os_GetCSC())) {
            for(volatile int i = 0; i < 4000; i++);
        }
        
        if (key == sk_Clear) {
            if (season_started) {
                season_started = false;
            } else {
                running = false;
            }
        } else if (!season_started) {
            if (key == sk_1) {
                if (strcmp(team_name, "Unassigned") == 0) {
                    strcpy(team_name, "Los Angeles");
                }
                season_started = true;
            } else if (key == sk_2) {
                run_team_select(team_name, &player_rating);
            }
        } else {
            if (key == sk_1) {
                run_basketball_game(player_rating, &wins, &losses, &team_budget);
            } else if (key == sk_2) {
                run_roster_menu(&team_budget, star_player, &player_rating);
            }
        }
    }

    gfx_End();
    return 0;
}
