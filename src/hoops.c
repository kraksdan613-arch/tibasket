#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* Game States */
typedef enum {
    STATE_MENU,
    STATE_ROSTER,
    STATE_GAME,
    STATE_GAMEOVER
} GameState;

int main(void) {
    /* Initialize graphics mode with double-buffering */
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    GameState state = STATE_MENU;

    /* Franchise & Roster Variables */
    int team_budget = 100;
    char star_player[16] = "J. Harden (SG)";
    int player_rating = 88;
    int wins = 0;
    int losses = 0;

    /* Gameplay Variables */
    int player_x = 40;
    int player_y = 120;
    int ball_x = 40;
    int ball_y = 120;
    float ball_dx = 0;
    float ball_dy = 0;
    bool is_shot = false;
    int score = 0;
    int opponent_score = 0;
    int game_clock = 45; // seconds

    bool running = true;
    while(running) {
        uint8_t key = os_GetCSC();

        if (key == sk_Clear) {
            running = false;
            break;
        }

        /* --- STATE 1: MAIN MENU --- */
        if (state == STATE_MENU) {
            gfx_FillScreen(0x1C); // Deep blue background

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("RETRO BASKETBALL FRANCHISE", 50, 20);
            gfx_PrintStringXY("1: Play Next Game", 60, 80);
            gfx_PrintStringXY("2: Sign / Draft Players", 60, 110);
            gfx_PrintStringXY("CLEAR: Exit", 60, 170);

            // Display Record
            gfx_PrintStringXY("Record: ", 60, 210);
            gfx_PrintInt(wins, 2);
            gfx_PrintStringXY("-", 90, 210);
            gfx_PrintInt(losses, 2);

            gfx_SwapDraw();

            if (key == sk_Y1 || key == sk_1) {
                state = STATE_GAME;
                score = 0;
                opponent_score = 0;
                game_clock = 45;
                player_x = 40;
                player_y = 120;
                is_shot = false;
            } else if (key == sk_Y2 || key == sk_2) {
                state = STATE_ROSTER;
            }
        }
        /* --- STATE 2: ROSTER & PLAYER SIGNING --- */
        else if (state == STATE_ROSTER) {
            gfx_FillScreen(0x2A);

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("TEAM MANAGEMENT & SIGNINGS", 50, 15);
            
            gfx_PrintStringXY("Current Star:", 30, 60);
            gfx_PrintStringXY(star_player, 140, 60);

            gfx_PrintStringXY("Rating: ", 30, 90);
            gfx_PrintInt(player_rating, 3);

            gfx_PrintStringXY("Cap Budget: $", 30, 120);
            gfx_PrintInt(team_budget, 3);

            gfx_PrintStringXY("Press 1 to Sign Rookie ($30)", 30, 160);
            gfx_PrintStringXY("Press 2 to Trade Up ($50)", 30, 180);
            gfx_PrintStringXY("Press ALPHA to Return", 30, 215);

            gfx_SwapDraw();

            if ((key == sk_1 || key == sk_Y1) && team_budget >= 30) {
                team_budget -= 30;
                strcpy(star_player, "L. Doncic (PG)");
                player_rating = 94;
            } else if ((key == sk_2 || key == sk_Y2) && team_budget >= 50) {
                team_budget -= 50;
                strcpy(star_player, "V. Wembanyama (C)");
                player_rating = 97;
            } else if (key == sk_Alpha) {
                state = STATE_MENU;
            }
        }
        /* --- STATE 3: ON-COURT GAMEPLAY --- */
        else if (state == STATE_GAME) {
            gfx_FillScreen(0x2A); // Hardwood / turf background

            // Court lines
            gfx_SetColor(0xFF);
            for (int x = 60; x < 320; x += 50) {
                gfx_VertLine(x, 40, 160);
            }

            // Hoop on right
            gfx_SetColor(0xE0); // Red rim
            gfx_FillRectangle(260, 100, 25, 4);
            gfx_SetColor(0x00);
            gfx_FillRectangle(285, 80, 4, 45);

            // Player sprite
            gfx_SetColor(0x1C);
            gfx_FillRectangle(player_x, player_y, 12, 18);
            gfx_SetColor(0xFF);
            gfx_FillRectangle(player_x + 3, player_y - 4, 6, 4);

            // Ball Physics
            if (is_shot) {
                gfx_SetColor(0xFC);
                gfx_FillCircle((int)ball_x, (int)ball_y, 5);

                ball_x += ball_dx;
                ball_y += ball_dy;
                ball_dy += 0.35; // Gravity

                if (ball_x >= 260 && ball_x <= 280 && ball_y >= 100 && ball_y <= 110) {
                    score += 2;
                    is_shot = false;
                    ball_x = player_x + 6;
                    ball_y = player_y + 8;
                }

                if (ball_y > 210 || ball_x > 320) {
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

            // Scoreboard UI
            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("SCORE:", 10, 10);
            gfx_PrintInt(score, 2);
            gfx_PrintStringXY("OPP:", 80, 10);
            gfx_PrintInt(opponent_score, 2);
            gfx_PrintStringXY("ARROWS: Move | 2ND: Shoot", 10, 225);

            gfx_SwapDraw();

            // Movement & Shooting Controls
            if (key == sk_Up && player_y > 45) {
                player_y -= 4;
            } else if (key == sk_Down && player_y < 180) {
                player_y += 4;
            } else if (key == sk_Left && player_x > 20) {
                player_x -= 4;
            } else if (key == sk_Right && player_x < 240) {
                player_x += 4;
            } else if ((key == sk_2nd || key == sk_Enter) && !is_shot) {
                is_shot = true;
                ball_dx = 5.0;
                ball_dy = -7.5;
            }

            // Simple timer / game over condition (Press DEL to end game early for testing)
            if (key == sk_Del) {
                if (score >= opponent_score) wins++;
                else losses++;
                team_budget += 20; // Earn reward money
                state = STATE_GAMEOVER;
            }
        }
        /* --- STATE 4: GAME OVER SCREEN --- */
        else if (state == STATE_GAMEOVER) {
            gfx_FillScreen(0x00);

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("GAME OVER - FINAL STATS", 50, 40);
            gfx_PrintStringXY("Your Score: ", 60, 90);
            gfx_PrintInt(score, 3);
            gfx_PrintStringXY("Press ENTER to return to Franchise Hub", 20, 180);

            gfx_SwapDraw();

            if (key == sk_Enter || key == sk_2nd) {
                state = STATE_MENU;
            }
        }
    }

    gfx_End();
    return 0;
}
