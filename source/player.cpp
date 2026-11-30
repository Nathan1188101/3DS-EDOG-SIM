#include "player.h"

void Player::drawPlayer(u8* fb, int posx, int posy) {

    for (int x = posx; x < posx + width; x++)
        for (int y = posy; y < posy + height; y++)
            putPixel(fb, x, y, 0, 255, 0); 

}

void Player::putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) {
    int i = (x * 240 + (239 - y)) * 3; 
    if (x < 0 || x > 319 || y < 0 || y > 239) return; 

    fb[i]     = b; 
    fb[i + 1] = g; 
    fb[i + 2] = r; 

}