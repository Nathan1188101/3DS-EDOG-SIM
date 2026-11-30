#include "square.h"
#include <iostream> 
 
/// @brief figure out how to get geometric center of square 
/// @param fb 
/// @param posx 
/// @param posy 
void Square::drawSquare(u8* fb) {

    for(int x = posx; x < posx + width; x++)
        for (int y = posy; y < posy + height; y++)
            putPixel(fb, x, y, 255, 0, 0);  
}

void Square::putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) {

    // need to find where 
    int i = (x * 240 + (239 - y)) * 3;

    if (x < 0 || x >= 319 || y < 0 || y >= 239) return; 

    fb[i]       = b;
    fb[i + 1]   = g; 
    fb[i + 2]   = r;

}

void Square::edgeDetection() {

    if (posx + width > 319) {
        posx = 320 - width;
        flag = true; 
    }
         
    if (posx < 0) {
      posx = 0;  
      flag = false; 
    }  

    if (posy < 0) {
      posy = 0;
      flag = false;    
    } 

    if (posy + height > 239) {
        posy = 240 - height; 
        flag = true; 
    } 

}

void Square::moveSquare() {
    if (flag == true) {
        posx -= 1; 
        posy -= 1; 
    }

    if (flag == false) {
        posx += 1; 
        posy += 1; 
    }

}

bool Square::getFlag() {
    return flag; 
}

int Square::getSquarePosX() {
    return posx; 
}

int Square::getSquarePosY() {
    return posy; 
}