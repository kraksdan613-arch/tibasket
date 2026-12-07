/*
 * CE Retro Hoops - Retro Bowl style basketball game for TI-84 Plus CE
 * Written in C for the CEdev toolchain.
 */

#include <graphx.h>
#include <ti/getcsc.h>
#include <stdbool.h>
#include <stdlib.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

void main(void) {
    gfx_Begin();
    gfx_SetPalette(gfx_default_palette, sizeof_gfx_default_palette, 0);
    gfx_FillScreen(0); // Black background

    int player_x = 40;
    int player_y = 120;
    int ball_x = 52;
    int ball_y = 125;
    bool has_ball = true;
    bool shot_taken = false;
    int score = 0;

    while(true) {
        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            break;
        }
        if (key == sk_Up && player_y > 40) player_y -= 4;
        if (key == sk_Down && player_y < SCREEN_HEIGHT - 40) player_y += 4;
        if (key == sk_Left && player_x > 20) player_x -= 4;
        if (key == sk_Right && player_x < SCREEN_WIDTH - 80) player_x += 4;
        
        if (key == sk_2nd && has_ball) {
            shot_taken = true;
            has_ball = false;
        }

        if (shot_taken) {
            ball_x += 8;
            ball_y -= 2;
            // Check basket collision (approx rim at x=260, y=90)
            if (ball_x >= 255 && ball_x <= 265 && ball_y >= 85 && ball_y <= 95) {
                score += 2;
                shot_taken = false;
                ball_x = player_x + 12;
                ball_y = player_y + 5;
                has_ball = true;
            } else if (ball_x > SCREEN_WIDTH) {
                shot_taken = false;
                ball_x = player_x + 12;
                ball_y = player_y + 5;
                has_ball = true;
            }
        } else if (has_ball) {
            ball_x = player_x + 12;
            ball_y = player_y + 5;
        }

        // Render frame
        gfx_FillScreen(0); // Clear

        // Draw Court Floor Line
        gfx_SetColor(220);
        gfx_Line(0, 180, SCREEN_WIDTH, 180);

        // Draw Hoop & Backboard on right
        gfx_SetColor(255);
        gfx_FillRectangle(265, 70, 4, 30); // Backboard
        gfx_SetColor(224); // Orange rim
        gfx_Line(252, 90, 265, 90);

        // Draw Player Sprite (Retro Bowl style block athlete)
        gfx_SetColor(31); // Team color
        gfx_FillRectangle(player_x, player_y, 14, 24);
        // Head
        gfx_SetColor(63);
        gfx_FillRectangle(player_x + 3, player_y - 6, 8, 6);

        // Draw Ball
        gfx_SetColor(224);
        gfx_Circle(ball_x, ball_y, 4);

        // Score display
        gfx_SetTextXY(10, 10);
        gfx_PrintString("SCORE: ");
        gfx_PrintInt(score, 2);

        gfx_SwapDraw();
    }

    gfx_End();
}
