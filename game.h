#include "player.h"
#include <raylib.h>
#include "constants.h"
#include "camera.h"
#include "world.h"
#include <vector>
#include "bomb.h"
#include "enemeis.h"
#include <iostream>
#include "mine.h"
#include "explosion.h"
#include "decoy.h"
#include "power_ups.h"
int bomb_radius = 2;
int mines_q = 1;
int decoys_q = 1;
unsigned int bomblimits = 4;
int enemyLimit = 3;
int MaxBrick = 20;
void TopBar(int currentlevel)
{
    DrawRectangle(0, 0, 1280, 50, DARKGRAY);
    DrawText(TextFormat("MINES: %i", mines_q), 20, 15, 20, BLACK);
    DrawText(TextFormat("DECOYS: %i", decoys_q), 180, 15, 20, BLACK);
    DrawText(TextFormat("LEVEL: %i", currentlevel), 380, 15, 20, BLACK);

}
void RandomBrickGen()
    {
        
        for (int bricks = 0; bricks < MaxBrick; bricks++)
        {
            while(true)
            {
                int RandomCol = GetRandomValue(2, Col - 1);
                int RandomRow = GetRandomValue(2, Row - 1);
                if (World[RandomRow][RandomCol] == 0)
                {
                    World[RandomRow][RandomCol] = 2;
                    break;
                }
                else
                {
                    RandomCol = GetRandomValue(0, Col - 1);
                    RandomRow = GetRandomValue(0, Row - 1);
                }
            }
        }
    }
void Makepower(std::vector<PowerUps>& power, Player player)
{
    power = {};
    for(int count = 0; count < 3; count ++ )
    {
        int type = GetRandomValue(0, 3);
        if(player.wall_runner == true && type == 1)
        {
            while (true)
            {
                type = GetRandomValue(0, 3);
                if(type != 1)
                {
                    break;
                }
            }
            
           
        }
        int col = GetRandomValue(1, Col - 2);
        int row = GetRandomValue(1, Row - 2);
        while(World[row][col] == 1)
        {
            col = GetRandomValue(1, Col - 2);
            row = GetRandomValue(1, Row - 2);
        }
        while(World[row][col] != 2)
        {
            col = GetRandomValue(1, Col - 2);
            row = GetRandomValue(1, Row - 2);
        }
        power.push_back(PowerUps(col, row, type));
        
    
    }

}
void EnemySpawner(std::vector<Enemy>& enemyList)
{
    enemyList = {};
    for(int count = 0; count < enemyLimit; count++)
    {
        int EnemyCol;
        int EnemyRow;
        while(true)
        {
           EnemyCol = GetRandomValue(3, Col);
           EnemyRow = GetRandomValue(3, Row);
           if(World[EnemyRow][EnemyCol] == 0)
           {
              break;
           }
        }
        enemyList.push_back(Enemy(EnemyCol, EnemyRow));
    }

}
int timer = 0;

class Game
{
    public:
        Player player = Player();
        CameraGame camera = CameraGame();
        std::vector<Bomb> bombs;
        std::vector<Enemy> enemies = {Enemy(1, 1), Enemy(1, 2)};
        std::vector<Mine> mines;
        std::vector<explosion> explosives;
        std::vector<Decoy> decoys;
        std::vector<PowerUps> powers;
        Texture2D broken_wall = LoadTexture("Broken_Wall-export.png");
        Texture2D steel_wall = LoadTexture("Steel_Wall.png");
        Sound explosionSound = LoadSound("explosion.wav");
        Sound BombPlaceSound = LoadSound("placing.wav");
    
       
   
        void update()
        {   bool isPlayerOnWall = false;
            bool can_placeBomb = true;
            bool can_placeMine = true;
            bool can_placeDecoy = true;
            player.update();
            if(World[player.row][player.col])
            {
                isPlayerOnWall = true;
            }
            if (IsKeyPressed(KEY_E))
           
            {
                for(Decoy decoy: decoys)
                {
                    if(player.col == decoy.col && player.row == decoy.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeBomb = false;

                    }
                }
                for(Bomb bomb: bombs)
                {
                    if(player.col == bomb.col && player.row == bomb.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeBomb = false;

                    }
                }
                for(Mine& mine: mines)
                {
                   
                    if(player.col == mine.col && player.row == mine.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeBomb = false;

                    }
                }
                if(bombs.size() == bomblimits)
                {
                    can_placeBomb = false;
                }

                if(can_placeBomb && isPlayerOnWall == false)
                {
                    PlaySound(BombPlaceSound);
                    bombs.push_back(Bomb((player.col ), (player.row), bomb_radius));
                    
                }

            }
            if(IsKeyPressed(KEY_M))
            {
                for(Decoy decoy: decoys)
                {
                    if(player.col == decoy.col && player.row == decoy.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeMine = false;

                    }
                }
                for(Bomb bomb: bombs)
                {
                    if(player.col == bomb.col && player.row == bomb.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeMine = false;

                    }
                }
                for(Mine mine: mines)
                {
                    if(player.col == mine.col && player.row == mine.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeMine = false;
                        

                    }
                }
                if(can_placeMine && isPlayerOnWall == false)
                {
                    if(mines_q != 0)
                    {
                      PlaySound(BombPlaceSound);
                      mines.push_back(Mine(player.col, player.row));
                      mines_q -= 1;
                        

                    }
                    

                }
                
            }
            if(IsKeyPressed(KEY_Q))
            {
                 for(Decoy decoy: decoys)
                {
                    if(player.col == decoy.col && player.row == decoy.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeDecoy = false;

                    }
                }
                for(Bomb bomb: bombs)
                {
                    if(player.col == bomb.col && player.row == bomb.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeDecoy = false;

                    }
                }
                for(Mine mine: mines)
                {
                    if(player.col == mine.col && player.row == mine.row)
                    {
                        std::cout << "PLayerfound";
                        can_placeDecoy = false;
                        

                    }
                }
                if(can_placeDecoy && isPlayerOnWall == false && decoys_q != 0)
                {
                    PlaySound(BombPlaceSound);
                    decoys.push_back(Decoy(player.col, player.row));
                    decoys_q -= 1;
                }
               
            }
            for(Enemy& enemy:enemies)
            {
                if(player.col == enemy.col && player.row == enemy.row)
                {
                   is_game_over = true;
                }
                enemy.GetBestDirection(bombs, player.col, player.row, decoys);
                enemy.FindFromList(bombs);
               

                enemy.Update(bombs, enemies);
                
            }
            for(unsigned int index = 0; index < bombs.size(); index++ )
            {
                if(!player.C4)
                {
                    bombs[index].timer -= GetFrameTime();
                }
                else
                {
                    if(IsKeyPressed(KEY_Z))
                    {
                        bombs[index].timer = 0;
                    }
                }
                if (bombs[index].timer <= 0)
                {
                    PlaySound(explosionSound);
                    bombs[index].explode(player.col, player.row, bombs, enemies, explosives, decoys, mines);
                    
                    bombs.erase(bombs.begin() + (index));
                    if(player.C4)
                    {
                        break;
                    }
                }
            }
            for(unsigned int index2; index2 < enemies.size(); index2++)
            {
                if(enemies[index2].dead)
                    {
                            enemies.erase(enemies.begin()+ index2);
                    }
                    }
            for(unsigned int index = 0; index < mines.size(); index++)
            {
                
                mines[index].explode(player.col, player.row, enemies, explosives);
                if(mines[index].exploded == true)
                {
                    PlaySound(explosionSound);
                    mines.erase(mines.begin() + index);
                }
            }
            for(unsigned int index = 0; index < explosives.size(); index++)
            {
                explosives[index].timer -= GetFrameTime();
                if(explosives[index].timer <= 0)
                {
                    explosives.erase(explosives.begin() + index);
                }
            }
            for(unsigned int index = 0; index < enemies.size(); index++)
            {
                for(unsigned int decoy_index = 0; decoy_index < decoys.size(); decoy_index++)
                {
                    if(decoys[decoy_index].col == enemies[index].col && decoys[decoy_index].row == enemies[index].row)
                    {
                        decoys.erase(decoys.begin() + decoy_index);
                    }
                }
            }
            for(unsigned int index = 0; index < powers.size(); index++)
            {
                if(powers[index].col == player.col && powers[index].row == player.row && isPlayerOnWall == false)
                {
                    if(powers[index].type == 0)
                    {
                        std:: cout << "what Happened";
                        mines_q += 1;
                        powers.erase(powers.begin() + index);
                        break;
                    }
                    if(powers[index].type == 1)
                    {
                        std:: cout << "what Happened";
                        player.wall_runner = true;
                        powers.erase(powers.begin() + index);
                        break;
                    }
                    if(powers[index].type == 2)
                    {
                        std:: cout << "what Happened";
                        bomb_radius += 1;
                        powers.erase(powers.begin() + index);
                        break;
                    }
                    if(powers[index].type == 3)
                    {
                        std:: cout << "what Happened";
                        decoys_q += 1;
                        powers.erase(powers.begin() + index);
                        break;
                    }
                  
                }
            }
            camera.x = player.position.x - ScreenWidth/2;
            camera.y = player.position.y - ScreenHeight/2;
        }
        void draw(Texture2D playerTexture, int currentlevel)
        {
            for(PowerUps power:powers)
            {
                power.Draw(camera.x, camera.y);
            }

            DrawTiles(camera);
            float draw_x  = player.position.x - camera.x;
            float draw_y  = player.position.y - camera.y;
            Vector2 draw_pos = {draw_x, draw_y};
            player.draw(draw_pos, playerTexture);
            for (Bomb bomb:bombs)
            {
                bomb.draw(camera);
            }
            for(Enemy enemy:enemies)
            {
                enemy.draw(camera);
            }
            for(Mine mine: mines)
            {
                mine.draw(camera.x, camera.y);
            }
            for(explosion e: explosives)
            {
               DrawTexturePro(e.explosion_texture, {0, 0, 16, 16}, {e.col*CellSize - camera.x, e.row*CellSize - camera.y, 64, 64}, {0, 0}, 0, WHITE);
            }
            for(Decoy d: decoys)
            {
                d.Draw(camera.x, camera.y);
            }
            TopBar(currentlevel);
            
        }
    private:
           void DrawTiles(CameraGame camera)
        {
            for( int col = 0; col < Col; col ++)
                {
            for( int row = 0; row < Row; row ++)
                 { 
               if (World[row][col] == 1)
                {
                float draw_col = (col*CellSize) - camera.x;
                float draw_row = (row*CellSize) - camera.y;
                DrawTexturePro(steel_wall, {0, 0, 80, 80}, {draw_col, draw_row, 54, 54}, {0, 0}, 0, WHITE);
                }
            if (World[row][col] == 2)
            {
                float draw_col = (col*CellSize) - camera.x;
                float draw_row = (row*CellSize) - camera.y;
                DrawTexturePro(broken_wall, {0, 0, 80, 80}, {draw_col, draw_row, 54, 54}, {0, 0}, 0, WHITE);
            }
            
                }
            }
        }
        
        
};