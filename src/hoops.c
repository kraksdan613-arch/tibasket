#include <ti/getcsc.h>
#include <graphx.h>
#include <stdbool.h>

int main(void) {
    gfx_Begin();
    gfx_SetDraw(gfx_buffer);

    // Fill screen red to confirm execution
    gfx_FillScreen(0xE0);

    // Set text colors (White text on a Dark background block or contrasting color)
    gfx_SetTextFGColor(0xFF); // White text
    gfx_SetTextBGColor(0xE0); // Match background so it renders cleanly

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
