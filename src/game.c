#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include "game.h"

void run_basketball_game(int player_rating, int *season_wins, int *season_losses, int *earned_budget) {
    int player_x = 40;
    int player_y = 120;
    int ball_x = 40;
    int ball_y = 120;
    float ball_dx = 0;
    float ball_dy = 0;
    bool is_shot = false;
    int score = 0;

    bool playing = true;
    while(playing) {
        gfx_FillScreen(0xE3); 

        // Court Key Boundaries
        gfx_SetColor(0x38); 
        gfx_VertLine(20, 60, 120);
        gfx_VertLine(120, 60, 120);
        gfx_HorizLine(20, 60, 100);
        gfx_HorizLine(20, 180, 100);

        // Three-Point Arc Line
        gfx_SetColor(0xFF);
        gfx_VertLine(260, 40, 160);

        // Hoop and Backboard Assembly
        gfx_SetColor(0xFF); 
        gfx_FillRectangle(280, 80, 4, 50);
        gfx_SetColor(0xE0); 
        gfx_FillRectangle(260, 100, 20, 4);

        // Player Sprite
        gfx_SetColor(0x1C); 
        gfx_FillRectangle(player_x, player_y, 14, 22);
        gfx_SetColor(0xFC); 
        gfx_FillRectangle(player_x + 3, player_y - 6, 8, 6);
        gfx_SetColor(0x00); 
        gfx_FillRectangle(player_x + 2, player_y + 22, 10, 6);

        // Basketball Physics
        if (is_shot) {
            gfx_SetColor(0xFA); 
            gfx_FillCircle((int)ball_x, (int)ball_y, 4);

            ball_x += ball_dx;
            ball_y += ball_dy;
            ball_dy += 0.30; 

            if (ball_x >= 258 && ball_x <= 265 && ball_y >= 98 && ball_y <= 105) {
                score += 2;
                is_shot = false;
                ball_x = player_x + 7;
                ball_y = player_y + 10;
            }

            if (ball_y > 220 || ball_x > 320) {
                is_shot = false;
                ball_x = player_x + 7;
                ball_y = player_y + 10;
            }
        } else {
            ball_x = player_x + 7;
            ball_y = player_y + 10;
            gfx_SetColor(0xFA);
            gfx_FillCircle(ball_x, ball_y, 4);
        }

        // HUD Header Overlay
        gfx_SetColor(0x00);
        gfx_FillRectangle(0, 0, 320, 30);
        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("SCORE: ", 10, 8);
        gfx_PrintInt(score, 2);
        gfx_PrintStringXY("RATING:", 180, 8);
        gfx_PrintInt(player_rating, 3);
        
        gfx_PrintStringXY("ARROWS: Move | 2ND: Shoot | CLEAR: End Match", 10, 226);

        gfx_SwapDraw();

        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            playing = false;
            if (score >= 4) {
                (*season_wins)++;
                *earned_budget += 30;
            } else {
                (*season_losses)++;
                *earned_budget += 10;
            }
        } else if (key == sk_Up && player_y > 35) {
            player_y -= 4;
        } else if (key == sk_Down && player_y < 190) {
            player_y += 4;
        } else if (key == sk_Left && player_x > 10) {
            player_x -= 4;
        } else if (key == sk_Right && player_x < 250) {
            player_x += 4;
        } else if ((key == sk_2nd || key == sk_Enter) && !is_shot) {
            is_shot = true;
            ball_dx = 5.2 + ((player_rating - 80) * 0.04);
            ball_dy = -7.2;
        }
    }
}
