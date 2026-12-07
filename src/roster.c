#include <ti/getcsc.h>
#include <graphx.h>
#include <string.h>
#include "roster.h"

void run_roster_menu(int *budget, char *star_player, int *rating) {
    bool in_roster = true;
    while(in_roster) {
        gfx_FillScreen(0x2A);

        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("TEAM MANAGEMENT & DRAFT", 50, 15);
        
        gfx_PrintStringXY("Star Player:", 30, 60);
        gfx_PrintStringXY(star_player, 140, 60);

        gfx_PrintStringXY("Rating: ", 30, 90);
        gfx_PrintInt(*rating, 3);

        gfx_PrintStringXY("Cap Budget: $", 30, 120);
        gfx_PrintInt(*budget, 3);

        gfx_PrintStringXY("Press 1: Sign Rookie ($30)", 30, 160);
        gfx_PrintStringXY("Press 2: Draft All-Star ($50)", 30, 180);
        gfx_PrintStringXY("Press CLEAR to Return", 30, 215);

        gfx_SwapDraw();

        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            in_roster = false;
        } else if ((key == sk_1 || key == sk_Y1) && *budget >= 30) {
            *budget -= 30;
            strcpy(star_player, "Rookie Guard");
            *rating = 85;
        } else if ((key == sk_2 || key == sk_Y2) && *budget >= 50) {
            *budget -= 50;
            strcpy(star_player, "Superstar MVP");
            *rating = 96;
        }
    }
}
