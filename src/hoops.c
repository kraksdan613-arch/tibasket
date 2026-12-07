#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <stdlib.h>

int main(void) {
    /* Initialize graphics mode */
    gfx_Begin();

    int ball_x = 160;
    int ball_y = 120;
    int ball_dx = 2;
    int ball_dy = -2;
    int score = 0;

    bool running = true;
    while(running) {
        /* Clear screen to white */
        gfx_FillScreen(0xFF);

        /* Draw hoop/target box at the top */
        gfx_SetColor(0xE0); // Red color
        gfx_FillRectangle(130, 10, 60, 10);

        /* Draw bouncing basketball */
        gfx_SetColor(0xFC); // Orange color
        gfx_FillCircle(ball_x, ball_y, 6);

        /* Move ball */
        ball_x += ball_dx;
        ball_y += ball_dy;

        /* Bounce off walls */
        if (ball_x < 10 || ball_x > 310) ball_dx = -ball_dx;
        if (ball_y < 10) ball_dy = -ball_dy;

        /* Simple floor bounce / score check */
        if (ball_y > 220) {
            ball_y = 120;
            ball_x = 160;
            score++;
        }

        /* Draw score and instructions */
        gfx_SetTextFGColor(0x00);
        gfx_PrintStringXY("BEAT BILL HOOPS", 10, 10);
        gfx_PrintStringXY("CLEAR to Exit", 10, 220);

        /* Check for exit key */
        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            running = false;
        }
    }

    /* Close graphics mode */
    gfx_End();
    return 0;
}
