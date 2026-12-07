#include <ti/getsc.h>
#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <stdlib.h>

int main(void) {
    /* Initialize graphics mode */
    gfx_Begin();

    bool running = true;
    while(running) {
        /* Clear screen to white */
        gfx_FillScreen(0xFF);

        /* Draw game title */
        gfx_SetTextFGColor(0x00);
        gfx_PrintStringXY("BEAT BILL HOOPS", 80, 20);
        gfx_PrintStringXY("Press CLEAR to exit", 70, 200);

        /* Check for key presses */
        uint8_t key = os_GetCSC();
        if (key == sk_Clear) {
            running = false;
        }
    }

    /* Close graphics mode */
    gfx_End();
    return 0;
}
