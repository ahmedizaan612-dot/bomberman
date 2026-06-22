#include "power_ups.h"
void PowerUps::Draw(float camera_x, float camera_y)
{
   DrawTexturePro(type_colour, {0, 0, 16, 16}, {col*64 - camera_x, row*64 - camera_y, 54, 54}, {0, 0}, 0, WHITE);
}