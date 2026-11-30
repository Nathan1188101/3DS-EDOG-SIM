#pragma once
#include <3ds.h>

class Square {
    public:
        // u8* = pointer to the fb (address where the fb starts). And this tells us that each item at the address is one byte (8bits)
        void drawSquare(u8* fb);
        void putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b);
        void edgeDetection();
        void moveSquare(); 
        bool getFlag(); 
        int getSquarePosX(); 
        int getSquarePosY(); 

    private: 
        int width = 20; 
        int height = 20; 
        int posx = 0; 
        int posy = 0; 
        bool flag = false; 

};