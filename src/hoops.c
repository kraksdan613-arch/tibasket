#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>

int main(void) {
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    // Fill screen red to confirm execution
    gfx_FillScreen(0xE0);

    // Configure text color and enable transparency so text is visible
    gfx_SetTextFGColor(0xFF);       // White text
    gfx_SetTextTransparent(1);      // Transparent background for text

    // Print test string
    gfx_PrintStringXY("BOOT OK! PRESS CLEAR", 40, 100);

    gfx_SwapDraw();

    // Wait safely for CLEAR key
    uint8_t key = 0;
    while (key != sk_Clear) {
        key = os_GetCSC();
    }

    gfx_End();
    return 0;
}
