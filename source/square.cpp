#include "square.h"
 
/// @brief figure out how to get geometric center of square 
/// @param fb 
/// @param posx 
/// @param posy 
void Square::makeSquare(u8* fb, int posx, int posy) {

    for(int x = posx; x < posx + width; x++)
        for (int y = posy; y < posy + height; y++)
            putPixel(fb, x, y, 255, 0, 0);  
}

void Square::putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) {

    // need to find where 
    int i = (x * 240 + (239 - y)) * 3;

    fb[i]       = b;
    fb[i + 1]   = g; 
    fb[i + 2]   = r;

}