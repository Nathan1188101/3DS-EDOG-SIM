#include <iostream> 
#include <stdio.h>
#include <string.h>
#include <3ds.h> 
#include "square.h"
#include "player.h"
#include <array> 

#include "brew_bin.h"

int main() {

    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    printf("\x1b[21;16HPress Start to exit."); 

    // don't need double buffering, just draw once to bottom screen
    gfxSetDoubleBuffering(GFX_BOTTOM, false); 

    // get bottom screen's frame buffer 
    u8* bottomscreen_fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);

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

        square.drawSquare(bottomscreen_fb); 
        square.edgeDetection();
        square.moveSquare(); 


        u32 key_held = hidKeysHeld();
        player.playerControl(key_held); 
        player.edgeDetection(); 
        player.drawPlayer(bottomscreen_fb); 

        int squarex = square.getSquarePosX(); 
        int squarey = square.getSquarePosY(); 
        int playerx = player.getPlayerPosX(); 
        int playery = player.getPlayerPosY(); 

        std::array<int, 2> square_pos = {squarex, squarey}; 
        std::array<int, 2> player_pos = {playerx, playery}; 

        if (square_pos[0] == player_pos[0] && square_pos[1] == player_pos[1]) std::cout << "Game Over" << std::endl; 

        // flush and swap framebuffers (cleaning ig?)
        gfxFlushBuffers(); 
        gfxSwapBuffers();
 
        // wait for vblank 
        gspWaitForVBlank(); // limits to about 60fps somehow....

    }

    gfxExit();
    return 0; 
}