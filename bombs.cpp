#include "bomb.h"
#include "enemeis.h"
#include "explosion.h"
#include "decoy.h"
#include "mine.h"
void Bomb::draw(CameraGame camera_pos)
{
    float draw_x = (col*CellSize + CellSize/2) - camera_pos.x;
    float draw_y = (row*CellSize + CellSize/2) - camera_pos.y;
            
    DrawTexturePro(bombTexture, {160, 0, 160, 160}, {draw_x - 32, draw_y - 32,64, 64 }, {0, 0}, 0, WHITE);
}
void Bomb::explode(int player_col
                , int player_row
                , std::vector<Bomb>& bombs
                , std::vector<Enemy>& enemies
                , std::vector<explosion>& expo
                , std::vector<Decoy>& decoys
                , std::vector<Mine>& mines)
  {
            for(Vector2 offsets:radius)
            {
                int current_col = col;
                int current_row = row; 
                expo.push_back(explosion(current_col, current_row));
                for (int i = 0; i < range; i++)
                {
                    current_col += offsets.x;
                    current_row += offsets.y;
                    if (World[current_row][current_col] == 1)
                    {
                        
                       break;
                    }
                    if (World[current_row][current_col] == 2)
                    {
                        World[current_row][current_col] = 0;
                        expo.push_back(explosion(current_col, current_row));
                        break;
                    }
                    if ((current_row == player_row && current_col == player_col) || (col == player_col && row == player_row))
                    {
                        is_game_over = true;

                    }
                    for (unsigned int index = 0; index < bombs.size(); index++)
                    {
                        if (bombs[index].col == current_col && bombs[index].row == current_row)
                        {
                            bombs[index].timer = 0;
                            break;
                        }
                    }
                    for(Enemy& enemy: enemies)
                    {
                        if(current_col == enemy.col && current_row == enemy.row)
                        {
                            enemy.dead = true;
                        }
                    }
                    for(unsigned int index = 0; index < decoys.size(); index++)
                    {
                        if(decoys[index].col == current_col && decoys[index].row == current_row)
                        {
                            decoys.erase(decoys.begin() + index);
                        }

                    }
                     for(unsigned int index = 0; index < mines.size(); index++)
                    {
                        if(mines[index].col == current_col && mines[index].row == current_row)
                        {
                            mines.erase(mines.begin() + index);
                        }

                    }
                    expo.push_back(explosion(current_col, current_row));


                }
            }

        }