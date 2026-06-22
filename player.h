#include <raylib.h>
#include "constants.h"
#include "camera.h"
#include "world.h"
#include <iostream>
class Player
{
    public:
        Vector2 position = {64, 64};
        int col = (position.x + 20/2)/CellSize;
        int row = (position.y + 20/2)/CellSize;
        bool wall_runner = false;
        Vector2 Size = {64,64};
        Sound walkingSound = LoadSound("walking.wav");
        Rectangle source = {0, 0, 16, 16}; 
        int currentFrame = 0;
        float animationTimer = 0;
        bool C4 = true;
        void update()
        {
            bool player_moving = false;
            SetSoundVolume(walkingSound, 0.2f);
            if (IsKeyDown(KEY_UP))
            {
                player_moving = true;
                
                if (CanMove(-5, 0))
                {
                  
                   position.y -= 5;

                }
               
            }
            if (IsKeyDown(KEY_DOWN))
            {
               player_moving = true;
              
               if (CanMove(5, 0))
               {
                position.y += 5;
               }
            }
            if (IsKeyDown(KEY_RIGHT))
            {
                player_moving = true;
                
                if (CanMove(5, 1))
                {
                    position.x += 5;
                }
            }
            if (IsKeyDown(KEY_LEFT))
            {
                player_moving = true;
                
                if (CanMove(-5, 1))
                {
                   position.x -= 5;
                }
                
            }
            if(player_moving)
            {
                if(!IsSoundPlaying(walkingSound))
                {
                    PlaySound(walkingSound);
                }
                animationTimer += GetFrameTime();
                if(animationTimer >= 0.15f)
                {
                    
                    animationTimer = 0;
                    currentFrame ++;
                    if(currentFrame >= 3)
                    {
                        currentFrame = 0;
                        
                    }
                    source.x = currentFrame*16;
                    
                }
            }
            col = (position.x + 20/2)/64;
            row = (position.y + 20/2)/64;
        }
        void draw(Vector2 DrawPosition, Texture2D playerTexture)
        {
            
            DrawTexturePro(playerTexture, source, {DrawPosition.x, DrawPosition.y, 38, 38}, {0, 0}, 0, WHITE);
        }
    private:
        bool CanMove(int direction, int axis)
        {
            int checkX;
            int checkY;
            if (axis == 1)
            {
            
                
                   
                
                checkX = position.x + (direction);
                checkY = position.y;

            }
            else
            {
                checkX = position.x ;
                
                
               
                
                checkY = position.y + (direction) ;
            }
            int newCol = (checkX + Size.x/2)/CellSize;
            int newRow = (checkY + Size.y/2)/CellSize;
            if (World[newRow][newCol] == 1 || (World[newRow][newCol] == 2 && wall_runner == false))
            {
                return false;
            }
            else
            {
                return true;
            }

        } 
               

};