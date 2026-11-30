#include "player.h"
#include <iostream> 

void Player::drawPlayer(u8* fb) {

    for (int x = playerPosX; x < playerPosX + width; x++)
        for (int y = playerPosY; y < playerPosY + height; y++)
            putPixel(fb, x, y, 0, 255, 0); 

}

void Player::putPixel(u8* fb, int x, int y, u8 r, u8 g, u8 b) {
    int i = (x * 240 + (239 - y)) * 3; 
    if (x < 0 || x > 319 || y < 0 || y > 239) return; 

    fb[i]     = b; 
    fb[i + 1] = g; 
    fb[i + 2] = r; 

}

void Player::playerControl(u32 key_held) {

    if (key_held & KEY_CPAD_LEFT) playerPosX -= 2; 
    if (key_held & KEY_CPAD_RIGHT) playerPosX += 2; 
    if (key_held & KEY_CPAD_DOWN) playerPosY += 2; 
    if (key_held & KEY_CPAD_UP) playerPosY -= 2; 

}

void Player::edgeDetection() {

    if (playerPosX > 319 || playerPosX  + width > 319) playerPosX = 320 - width; 
    if (playerPosX < 0) playerPosX = 0; 

    if (playerPosY < 0) playerPosY = 0; 
    if (playerPosY + height > 239) playerPosY = 240 - height; 

}

int Player::getPlayerPosX() {
    return playerPosX; 
}

int Player::getPlayerPosY() {
    return playerPosY; 
}
