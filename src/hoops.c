#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>

int main(void) {
    // Start graphics engine
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    // Fill screen with a bright color (Red = 0xE0) to prove it booted
    gfx_FillScreen(0xE0);

    // Print text
    gfx_SetTextFGColor(0xFF);
    gfx_PrintStringXY("BOOT TEST OK - PRESS CLEAR", 40, 100);

    gfx_SwapDraw();

    // Wait safely for CLEAR key
    uint8_t key = 0;
    while (key != sk_Clear) {
        key = os_GetCSC();
    }

    // Clean exit back to TI-OS
    gfx_End();
    return 0;
}
