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
    int misses = 0;

    bool playing = true;
    while(playing) {
        gfx_FillScreen(0x2A);

        // Court lines
        gfx_SetColor(0xFF);
        for (int x = 60; x < 320; x += 50) {
            gfx_VertLine(x, 40, 160);
        }

        // Hoop
        gfx_SetColor(0xE0);
        gfx_FillRectangle(260, 100, 25, 4);
        gfx_SetColor(0x00);
        gfx_FillRectangle(285, 80, 4, 45);

        // Player (color scales with rating)
        gfx_SetColor(player_rating > 90 ? 0xE0 : 0x1C);
        gfx_FillRectangle(player_x, player_y, 12, 18);
        gfx_SetColor(0xFF);
        gfx_FillRectangle(player_x + 3, player_y - 4, 6, 4);

        // Ball physics
        if (is_shot) {
            gfx_SetColor(0xFC);
            gfx_FillCircle((int)ball_x, (int)ball_y, 5);

            ball_x += ball_dx;
            ball_y += ball_dy;
            ball_dy += 0.35;

            if (ball_x >= 260 && ball_x <= 280 && ball_y >= 100 && ball_y <= 110) {
                score += 2;
                is_shot = false;
                ball_x = player_x + 6;
                ball_y = player_y + 8;
            }

            if (ball_y > 210 || ball_x > 320) {
                misses++;
                is_shot = false;
                ball_x = player_x + 6;
                ball_y = player_y + 8;
            }
        } else {
            ball_x = player_x + 6;
            ball_y = player_y + 8;
            gfx_SetColor(0xFC);
            gfx_FillCircle(ball_x, ball_y, 5);
        }

        // UI
        gfx_SetTextFGColor(0xFF);
        gfx_PrintStringXY("SCORE: ", 10, 10);
        gfx_PrintInt(score, 2);
        gfx_PrintStringXY("ARROWS: Move | 2ND: Shoot | CLEAR: End Game", 10, 225);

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
        } else if (key == sk_Up && player_y > 45) {
            player_y -= 4;
        } else if (key == sk_Down && player_y < 180) {
            player_y += 4;
        } else if (key == sk_Left && player_x > 20) {
            player_x -= 4;
        } else if (key == sk_Right && player_x < 240) {
            player_x += 4;
        } else if ((key == sk_2nd || key == sk_Enter) && !is_shot) {
            is_shot = true;
            ball_dx = 5.0 + ((player_rating - 80) * 0.05); // Better players shoot faster/better
            ball_dy = -7.5;
        }
    }
}
