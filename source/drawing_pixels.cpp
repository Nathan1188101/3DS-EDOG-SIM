#include <iostream> 
#include <stdio.h>
#include <string.h>
#include <3ds.h> 

// the image (but it's a byte array)
#include "brew_bin.h" // this is made for us by the devkitPro build system. It took our image and turned it into a byte array (brew_bin), plus it's length (brew_bin_size)

/* 
    bottom screen = 320 wide x 240 tall 
    hardware also stores this rotated 90 degrees 
    so memory runs down columns, not across rows, and each column goes from bottom to the top of the screen 

idea of what the screen is like: 

        x=0    x=1    x=2   ...  x=319
y=0     239    479    719
y=1     238    478    718
...     ...    ...    ...
y=239    0     240    480
        ↑ pixel numbers in memory
*/ 

static void putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) { // static = private to this file

    /*
    framebuffer break down:
        the frame buffer isn't a 2d array/grid
        it is a long row of bytes (flat array)
        and each pixel is 3 bytes
        so each pixel takes 3 inicies? 
        so to draw at (x, y) we need to know which pixel number is (x, y) and at which byte does it start
    
        remember that (0, 0) is the top left. As x increases it moves to the right, and as y increases the position goes down
        it's different for memory though, we'll cover that below. 

    formula break down: 
        x * 240 = skip past x amount of full columns. (a column is made up of 240 pixels)
        239 - y = position within the column
    
    
        */

    int i = (x * 240 + (239 - y)) * 3; // the pixel?

    fb[i]       = b; 
    fb[i + 1]   = g;
    fb[i + 2]   = r;  

}

static void square(u8* fb, int height, int width) {
    for(int x = 50; x <= 70; x++)
        for (int y = 50; y < 70; y++)
            putPixel(fb, x, y, 255, 0, 0);
}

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
    // memcpy(bottomscreen_fb, brew_bin, brew_bin_size);

    int posx = 0; 
    int posy = 0; 
    int flag = false; 

    // main loop
    while (aptMainLoop()) {

        // scan all inputs, should be done once each frame 
        hidScanInput(); 
        u32 key_down = hidKeysDown(); 
        if (key_down & KEY_START)
            break; // break to return to homebrew 

        /*
        *   Pattern: 
        *       clear, update position, draw, then present. 
        */
        memcpy(bottomscreen_fb, brew_bin, brew_bin_size);

        // move one pixel 
        putPixel(bottomscreen_fb, posx, 20, 255, 0, 0);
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
        
        //square(bottomscreen_fb, 50, 50); 


        // flush and swap framebuffers (cleaning ig?)
        gfxFlushBuffers(); 
        gfxSwapBuffers();
 
        // wait for vblank 
        gspWaitForVBlank(); // limits to about 60fps somehow....

    }

    gfxExit();
    return 0; 
}