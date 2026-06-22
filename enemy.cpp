#include "enemeis.h"
#include "bomb.h"
#include "player.h"
#include "decoy.h"
void Enemy::GetBestDirection(std::vector<Bomb>bombs_list, int player_col, int player_row, std::vector<Decoy>& decoys)
{
       
        to_choose[0] = 0;
        to_choose[1] = 0;
        to_choose[2] = 0;
        to_choose[3] = 0;
        for (unsigned int index = 0; index < direction.size(); index++)
        {
            int current_col = col;
            int current_row = row;
            bool loop1 = true;
            while(loop1)
            {
                current_col += direction[index].x;
                current_row += direction[index].y;
                
               
                if (World[current_row][current_col] == 1 || World[current_row][current_col] == 2)
                {
                    break;
                }
                else
                {
                    to_choose[index] += 1;
                }
                if (player_col == current_col && player_row == current_row)
                {
                    to_choose[index] = 1000;
                    break;
                }
                for(Decoy decoy: decoys)
                {
                   if(decoy.col == current_col && decoy.row == current_row)
                   {
                    to_choose[index] = 1000;
                    loop1 = false;
                    break;
                   }
                }

                if(loop1 == false)
                {
                    break;
                }
                for(Bomb bombs:bombs_list)
                {
                    if(bombs.col == current_col && bombs.row == current_row)
                    {
                        to_choose[index] = 0.5;
                        loop1 = false;
                        break;
                    }
                }
                
        }        
            
    }
}
void Enemy::FindFromList(std::vector<Bomb>bombs_list)
{
      
       player_found = false;
       bomb_found = false;
       int best_index = 0;
       for (int i = 1; i < 4; i++)
       {
        if(to_choose[i]> to_choose[best_index])
        {
            best_index = i;
        }
        }
        
        
        
        int fake_col = col;
        int fake_row = row;
        bool loop = true;
        while(loop)
        {
           
            fake_col += best_direction.x;
            fake_row += best_direction.y;
            if(World[fake_row][fake_col] == 1 || World[fake_row][fake_col] == 2)
            {
                break;
            }
            for(Bomb x:bombs_list)
            {
                if(fake_col == x.col && fake_row == x.row)
                {
                    bomb_found = true;
                    loop = false;
                    break;
                }
            }


        }
         if(direction_counter >= 180 || player_found == true )
        {
          best_direction = direction[best_index]; 
          direction_counter = 0;
        }
        if(to_choose[best_index] == 1000)
        {
            player_found = true;

        }
        direction_counter++;
        if(direction_counter >= 180 || player_found == true || bomb_found == true)
        {
          best_direction = direction[best_index];
          direction_counter = 0;
        }
         
        
}
void Enemy::Update(std::vector<Bomb> bombs_list, std::vector<Enemy> enemies_list)
{
        move_timer++;
        
        if(move_timer >= 70 && CanMove(bombs_list, enemies_list))
        {
           
             col += best_direction.x; // Adding movement 
             row += best_direction.y;
            
             move_timer = 0;
            
            
        }
       
        

}
void Enemy::draw(CameraGame camera)
{
        float draw_x  =(col*CellSize + (64 - 48)/2) - camera.x;
        float draw_y =((row*CellSize + (64 - 48)/2 ) - 6) - camera.y;
        DrawTexturePro(texture, {0, 0, 16, 16}, {draw_x, draw_y, 64, 64}, {0, 0}, 0, WHITE);
}
bool Enemy::CanMove(std::vector<Bomb> bombs_list, std::vector<Enemy> enemies_list)
{
        int Check_Col = col + best_direction.x;
        int Check_Row = row + best_direction.y;
        if(World[Check_Row][Check_Col]==1 || World[Check_Row][Check_Col] == 2)
        {
            return false;
        }
        for(Bomb x:bombs_list)
        {
            if(x.col == Check_Col && x.row == Check_Row)
            {
                return false;
            }
        }
        for(Enemy enemy:enemies_list)
        {
            if(enemy.col == Check_Col && enemy.row == Check_Row)
            {
                return false;
            }

        }
        return true;
       
}