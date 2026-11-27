#include <3ds.h> // core 3ds library? 
#include <iostream> 

// this is copied from the app launch example in the docs 

int main() {

    gfxInitDefault();                   // initialize the LCD frame buffer
    consoleInit(GFX_TOP, NULL);         // initializes the console. parameters = (screen, pointer to console)
    
    printf("APT chainload example\n");
    printf("Press A to chainload EUR camera app\n");
    printf("Press start to exit\n");

    while (aptMainLoop()) { 

        gspWaitForVBlank();     // waits for the pause. VBlank (vertical bank) = the short pause between redraws (the screen redraws from top to bottom)
        gfxSwapBuffers();       // 
        hidScanInput();         // hid = human interface device. 3ds system service that handles player inputs
        
        u32 kDown = hidKeysDown(); 

        if (kDown & KEY_START)
            break; 

        if (kDown & KEY_A) {
             aptSetChainloader(0x0004001000022400LL, 0); // *EUR* camera app title ID
             break;
        }
    }

    gfxExit(); 
    return 0;
}