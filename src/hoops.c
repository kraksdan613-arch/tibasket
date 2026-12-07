#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    STATE_MENU,
    STATE_ROSTER,
    STATE_GAME,
    STATE_GAMEOVER
} GameState;

int main(void) {
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    GameState state = STATE_MENU;

    int team_budget = 100;
    char star_player[16] = "Rookie Star";
    int player_rating = 80;
    int wins = 0;
    int losses = 0;

    int player_x = 40;
    int player_y = 120;
    int ball_x = 40;
    int ball_y = 120;
    float ball_dx = 0;
    float ball_dy = 0;
    bool is_shot = false;
    int score = 0;

    bool running = true;
    while(running) {
        uint8_t key = os_GetCSC();

        if (key == sk_Clear && state == STATE_MENU) {
            running = false;
            break;
        }

        if (state == STATE_MENU) {
            gfx_FillScreen(0x1C);

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("GRIDIRON HOOPS FRANCHISE", 45, 20);
            gfx_PrintStringXY("1: Play Match", 60, 80);
            gfx_PrintStringXY("2: Roster & Draft", 60, 110);
            gfx_PrintStringXY("CLEAR: Quit Game", 60, 170);

            gfx_PrintStringXY("Record: ", 60, 210);
            gfx_PrintInt(wins, 2);
            gfx_PrintStringXY("-", 90, 210);
            gfx_PrintInt(losses, 2);

            gfx_SwapDraw();

            if (key == sk_1 || key == sk_Y1) {
                state = STATE_GAME;
                score = 0;
                player_x = 40;
                player_y = 120;
                is_shot = false;
            } else if (key == sk_2 || key == sk_Y2) {
                state = STATE_ROSTER;
            }
        } 
        else if (state == STATE_ROSTER) {
            gfx_FillScreen(0x2A);

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("TEAM MANAGEMENT & DRAFT", 50, 15);
            
            gfx_PrintStringXY("Star Player:", 30, 60);
            gfx_PrintStringXY(star_player, 140, 60);

            gfx_PrintStringXY("Rating: ", 30, 90);
            gfx_PrintInt(player_rating, 3);

            gfx_PrintStringXY("Cap Budget: $", 30, 120);
            gfx_PrintInt(team_budget, 3);

            gfx_PrintStringXY("Press 1: Rookie ($30)", 30, 160);
            gfx_PrintStringXY("Press 2: Superstar ($50)", 30, 180);
            gfx_PrintStringXY("Press CLEAR to Return", 30, 215);

            gfx_SwapDraw();

            if ((key == sk_1 || key == sk_Y1) && team_budget >= 30) {
                team_budget -= 30;
                strcpy(star_player, "Rookie Guard");
                player_rating = 85;
            } else if ((key == sk_2 || key == sk_Y2) && team_budget >= 50) {
                team_budget -= 50;
                strcpy(star_player, "Superstar MVP");
                player_rating = 96;
            } else if (key == sk_Clear) {
                state = STATE_MENU;
            }
        } 
        else if (state == STATE_GAME) {
            gfx_FillScreen(0x2A);

            gfx_SetColor(0xFF);
            for (int x = 60; x < 320; x += 50) {
                gfx_VertLine(x, 40, 160);
            }

            gfx_SetColor(0xE0);
            gfx_FillRectangle(260, 100, 25, 4);
            gfx_SetColor(0x00);
            gfx_FillRectangle(285, 80, 4, 45);

            gfx_SetColor(player_rating > 90 ? 0xE0 : 0x1C);
            gfx_FillRectangle(player_x, player_y, 12, 18);
            gfx_SetColor(0xFF);
            gfx_FillRectangle(player_x + 3, player_y - 4, 6, 4);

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

            gfx_SetTextFGColor(0xFF);
            gfx_PrintStringXY("SCORE: ", 10, 10);
            gfx_PrintInt(score, 2);
            gfx_PrintStringXY("ARROWS: Move | 2ND: Shoot | CLEAR: End Match", 10, 225);

            gfx_SwapDraw();

            if (key == sk_Clear) {
                if (score >= 4) {
                    wins++;
                    team_budget += 30;
                } else {
                    losses++;
                    team_budget += 10;
                }
                state = STATE_MENU;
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
                ball_dx = 5.0 + ((player_rating - 80) * 0.05);
                ball_dy = -7.5;
            }
        }
    }

    gfx_End();
    return 0;
}
