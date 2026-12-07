#include <ti/getcsc.h>
#include <graphx.h>
#include <string.h>
#include "roster.h"

void run_team_select(char *team_name, int *team_rating) {
    bool selecting = true;
    int selection = 1;

    while(selecting) {
        gfx_FillScreen(0x1C);

        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("SELECT YOUR FRANCHISE", 65, 20);

        gfx_PrintStringXY(selection == 1 ? "> 1. Los Angeles (Rating: 88)" : "  1. Los Angeles (Rating: 88)", 40, 80);
        gfx_PrintStringXY(selection == 2 ? "> 2. Boston (Rating: 85)" : "  2. Boston (Rating: 85)", 40, 110);
        gfx_PrintStringXY(selection == 3 ? "> 3. Chicago (Rating: 82)" : "  3. Chicago (Rating: 82)", 40, 140);

        gfx_PrintStringXY("UP/DOWN: Navigate | ENTER: Confirm", 20, 220);

        gfx_SwapDraw();

        uint8_t key = 0;
        while (!(key = os_GetCSC())) {
            for(volatile int i = 0; i < 4000; i++);
        }

        if (key == sk_Up && selection > 1) {
            selection--;
        } else if (key == sk_Down && selection < 3) {
            selection++;
        } else if (key == sk_Enter || key == sk_2nd) {
            if (selection == 1) {
                strcpy(team_name, "Los Angeles");
                *team_rating = 88;
            } else if (selection == 2) {
                strcpy(team_name, "Boston");
                *team_rating = 85;
            } else {
                strcpy(team_name, "Chicago");
                *team_rating = 82;
            }
            selecting = false;
        } else if (key == sk_Clear) {
            selecting = false;
        }
    }
}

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

        gfx_PrintStringXY("Press 1: Rookie Guard ($30)", 30, 160);
        gfx_PrintStringXY("Press 2: Superstar MVP ($50)", 30, 180);
        gfx_PrintStringXY("Press CLEAR to Return", 30, 215);

        gfx_SwapDraw();

        uint8_t key = 0;
        while (!(key = os_GetCSC())) {
            for(volatile int i = 0; i < 4000; i++);
        }

        if (key == sk_Clear) {
            in_roster = false;
        } else if (key == sk_1 && *budget >= 30) {
            *budget -= 30;
            strcpy(star_player, "Rookie Guard");
            *rating = 85;
        } else if (key == sk_2 && *budget >= 50) {
            *budget -= 50;
            strcpy(star_player, "Superstar MVP");
            *rating = 96;
        }
    }
}
