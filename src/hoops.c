#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>
#include <stdlib.h>

int main(void) {
    /* Initialize graphics mode */
    gfx_Begin();

    /* Draw background */
    gfx_FillScreen(0xFF); // White background

    /* Draw title text */
    gfx_SetTextFGColor(0x00); // Black text
    gfx_PrintStringXY("BEAT BILL HOOPS", 80, 50);

    /* Wait for any key press to exit */
    while (!os_GetCSC());

    /* Close graphics mode and return */
    gfx_End();
    return 0;
}
