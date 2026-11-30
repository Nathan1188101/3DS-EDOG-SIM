#include <iostream> 
#include <stdio.h>
#include <string.h>
#include <3ds.h> 
#include "square.h"
#include "player.h"

#include "brew_bin.h"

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

    //int playerPosX = 40; 
    //int playerPosY = 40; 

    Square square; 
    Player player; 

    // main loop
    while (aptMainLoop()) {

        // scan all inputs, should be done once each frame 
        hidScanInput(); 
        u32 key_down = hidKeysDown(); 
        if (key_down & KEY_START)
            break; // break to return to homebrew 

        memcpy(bottomscreen_fb, brew_bin, brew_bin_size); // (dest, src, n) => copy n bytes from address src to dest

        square.makeSquare(bottomscreen_fb, posx, posy); 
        square.edgeDetectionX(posx);


        u32 key_held = hidKeysHeld();
        player.playerControl(key_held); 
        player.edgeDetection(); 
        player.drawPlayer(bottomscreen_fb); 


        if (square.getFlag() == true) {
            posx -= 1; 
        }

        if (square.getFlag() == false) {
            posx += 1; 
        }

        // flush and swap framebuffers (cleaning ig?)
        gfxFlushBuffers(); 
        gfxSwapBuffers();
 
        // wait for vblank 
        gspWaitForVBlank(); // limits to about 60fps somehow....

    }

    gfxExit();
    return 0; 
}