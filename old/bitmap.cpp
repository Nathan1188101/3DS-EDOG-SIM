#include <iostream> 
#include <stdio.h>
#include <string.h>
#include <3ds.h> 

// the image (but it's a byte array)
#include "brew_bin.h" // this is made for us by the devkitPro build system. It took our image and turned it into a byte array (brew_bin), plus it's length (brew_bin_size)

int main() {

    gfxInitDefault();
    // initialize console on the top screen 
    consoleInit(GFX_TOP, NULL);
    std::cout << "initializing the LCD framebuffer and initializing the console..." << std::endl; 

    printf("why so sad Smealum? We can have 3DS homebrew!");
    printf("\x1b[21;16HPress Start to exit."); 

    // don't need double buffering, just draw once to bottom screen
    gfxSetDoubleBuffering(GFX_BOTTOM, false); 

    // get bottom screen's frame buffer 
    u8* bottomscreen_fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);

    // copy image (byte array) into bottom screen frame buffer
    memcpy(bottomscreen_fb, brew_bin, brew_bin_size);


    // main loop
    while (aptMainLoop()) {

        // scan all inputs, should be done once each frame 
        hidScanInput(); 

        u32 key_down = hidKeysDown(); 

        if (key_down & KEY_START)
            break; // break to return to homebrew 

        // flush and swap framebuffers (cleaning ig?)
        gfxFlushBuffers(); 
        gfxSwapBuffers();
 
        // wait for vblank 
        gspWaitForVBlank(); 

    }

    gfxExit();
    return 0; 
}