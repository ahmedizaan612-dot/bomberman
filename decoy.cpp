#include "decoy.h"
#include "constants.h"
void Decoy::Draw(float camera_x, float camera_y)
{
    float draw_x = (col*CellSize + 32/2) - camera_x;
    float draw_y = (row*CellSize + 32/2) - camera_y;
    DrawTexturePro(decoyTexture, {0, 0, 16, 16}, {draw_x, draw_y, 38, 38}, {0, 0}, 0, WHITE);
}