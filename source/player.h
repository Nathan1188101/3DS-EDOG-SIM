#pragma once 
#include <3ds.h> 

class Player {
    public: 
        void drawPlayer(u8* fb, int posx, int posy); 
        void putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b);

    private: 
        int height = 30; 
        int width  = 30; 


};