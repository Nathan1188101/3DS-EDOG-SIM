#pragma once 
#include <3ds.h> 

class Player {
    public: 
        void drawPlayer(u8* fb); 
        void putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b);
        void playerControl(u32 key_held); 
        void edgeDetection();
        int getPlayerPosX(); 
        int getPlayerPosY(); 

    private: 
        int height = 30; 
        int width  = 30; 
        int playerPosX = 20; 
        int playerPosY = 20; 

};