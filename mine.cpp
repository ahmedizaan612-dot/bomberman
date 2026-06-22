#include "mine.h"
#include "camera.h"
#include "enemeis.h"
#include "explosion.h"
#include <iostream>
void Mine::draw(float camera_x, float camera_y)
{
    
    
    
    float draw_x = (col*CellSize + (64 - 32)/2) - camera_x;
    float draw_y = (row*CellSize + (64 - 32)/2) - camera_y; 
    DrawTexturePro(mineTexture, source, {draw_x, draw_y, 54, 54}, {0, 0}, 0, WHITE);
}
void Mine::explode(int player_x, int player_y, std::vector<Enemy>& enemies, std:: vector<explosion>& expo)
{
    if(armed)
    {
        if(player_x == col && player_y == row)
        {
            is_game_over = true;
            exploded = true;
            expo.push_back(explosion(col, row));
            
        }
    }
    if(!armed)
    {
        if(player_x != col || player_y != row)
        {
            armed = true;
        }
    }
    for(unsigned int index = 0; index < enemies.size(); index++)
    {
        if(enemies[index].col == col && enemies[index].row == row)
        {
            enemies.erase(enemies.begin() + index);
            exploded = true;
            expo.push_back(explosion(col, row));

        }
    }

}