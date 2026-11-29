#include <iostream> 
#include <stdio.h>
#include <string.h>
#include <3ds.h> 
#include "square.h"

#include "brew_bin.h"

static void putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) { // static = private to this file

    if (x < 0 || x > 319 || y < 0 || y > 239) return;

    int i = (x * 240 + (239 - y)) * 3;

    fb[i]       = b; 
    fb[i + 1]   = g;
    fb[i + 2]   = r;  

}

int main() {

    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    printf("\x1b[21;16HPress Start to exit."); 

    // don't need double buffering, just draw once to bottom screen
    gfxSetDoubleBuffering(GFX_BOTTOM, false); 

    // get bottom screen's frame buffer 
    u8* bottomscreen_fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);

    int posx = 0; 
    int posy = 0; 
    int flag = false; 

    Square square; 

    // main loop
    while (aptMainLoop()) {

        // scan all inputs, should be done once each frame 
        hidScanInput(); 
        u32 key_down = hidKeysDown(); 
        if (key_down & KEY_START)
            break; // break to return to homebrew 

        memcpy(bottomscreen_fb, brew_bin, brew_bin_size); // (dest, src, n) => copy n bytes from address src to dest

        // move one pixel 
        putPixel(bottomscreen_fb, posx, 20, 255, 0, 0);
        putPixel(bottomscreen_fb, posx, 21, 0, 255, 0);
        putPixel(bottomscreen_fb, posx, 22, 0, 0, 255);

        square.makeSquare(bottomscreen_fb, posx, posy); 

        if (posx > 319) { 
            flag = true;            
        }

        if (flag) {
            posx -= 1; 
        }

        if (posx < 0) {
            flag = false; 
        }

        if (!flag) {
            posx += 1; 
        }
        std::cout << "pixel x position: " << posx << std::endl; 

        // flush and swap framebuffers (cleaning ig?)
        gfxFlushBuffers(); 
        gfxSwapBuffers();
 
        // wait for vblank 
        gspWaitForVBlank(); // limits to about 60fps somehow....

    }

    gfxExit();
    return 0; 
}