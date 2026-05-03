#include "raylib.h"
#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(value, min, max) (MIN(MAX(value, min), max))



#define MAP_WIDTH 8
#define MAP_HEIGHT 8

int worldMap[MAP_WIDTH][MAP_HEIGHT] = {
  {1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,2,0,1},
  {1,0,0,0,0,0,0,0},
  {1,0,3,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1}
};

Color wallColors[4] = { BLANK, RED, BLUE, GREEN };

Vector2 pos = { 4.0f, 4.0f };
Vector2 rayDir;


Vector2 dir = { 1.0f, 0.0f };
Vector2 plane = { 0.0f, 0.5f };

int main(void) {

    InitWindow(1920, 1080, "Wolfenstein Raycaster");

    const int screenWidth = GetMonitorWidth(0);
    const int screenHeight = GetMonitorHeight(0);

    DisableCursor();
    ToggleFullscreen();

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        
        float moveSpeed = 2.0f * GetFrameTime();

        if (IsKeyDown(KEY_W)) {
            if (worldMap[(int)(pos.x + moveSpeed * dir.x)][(int)pos.y] == 0) {
                pos.x += moveSpeed * dir.x;
            }
            if (worldMap[(int)pos.x][(int)(pos.y + moveSpeed * dir.y)] == 0) {
                pos.y += moveSpeed * dir.y;
            }
        }
        if (IsKeyDown(KEY_A)) {
            if (worldMap[(int)(pos.x + moveSpeed * dir.y)][(int)pos.y] == 0) {
                pos.x += moveSpeed * dir.y;
            }
            if (worldMap[(int)pos.x][(int)(pos.y - moveSpeed * dir.x)] == 0) {
                pos.y -= moveSpeed * dir.x;
            }

        }
        if (IsKeyDown(KEY_D)) {
            if (worldMap[(int)(pos.x - moveSpeed * dir.y)][(int)pos.y] == 0) {
                pos.x -= moveSpeed * dir.y;
            }
            if (worldMap[(int)pos.x][(int)(pos.y + moveSpeed * dir.x)] == 0) {
                pos.y += moveSpeed * dir.x;
            }
        }
        if (IsKeyDown(KEY_S)) {
            if (worldMap[(int)(pos.x - moveSpeed * dir.x)][(int)pos.y] == 0) {
                pos.x -= moveSpeed * dir.x;
            }
            if (worldMap[(int)pos.x][(int)(pos.y - moveSpeed * dir.y)] == 0) {
                pos.y -= moveSpeed * dir.y;
            }
        }



        float rotAngle = GetMouseDelta().x * 0.0003f;

        // Rotate the dir vector
        float oldDirX = dir.x;
        dir.x = dir.x * cos(rotAngle) - dir.y * sin(rotAngle);
        dir.y = oldDirX * sin(rotAngle) + dir.y * cos(rotAngle);

        // Rotate the plane vector
        float oldPlaneX = plane.x;
        plane.x = plane.x * cos(rotAngle) - plane.y * sin(rotAngle);
        plane.y = oldPlaneX * sin(rotAngle) + plane.y * cos(rotAngle);





        BeginDrawing();

        ClearBackground(RAYWHITE);

        for (int x = 0; x < screenWidth; x++) {
            float cameraX = x*2 / (float)screenWidth - 1;
            rayDir.x = dir.x + plane.x * cameraX;
            rayDir.y = dir.y + plane.y * cameraX;
            
            int mapX = (int)pos.x;
            int mapY = (int)pos.y;

            float deltaDistX = (rayDir.x == 0) ? 1e30f : fabsf(1.0f / rayDir.x);
            float deltaDistY = (rayDir.y == 0) ? 1e30f : fabsf(1.0f / rayDir.y);

            float sideDistX;
            float sideDistY;
            int stepX;
            int stepY;

            int hit = 0;
            int side;

            float perpWallDist;
            
            if (rayDir.x < 0) {
                stepX = -1;
                sideDistX = (pos.x - mapX) * deltaDistX;
            } else {
                stepX = 1;
                sideDistX = (mapX + 1.0f - pos.x) * deltaDistX;
            }

            if (rayDir.y < 0) {
                stepY = -1;
                sideDistY = (pos.y - mapY) * deltaDistY;
            } else {
                stepY = 1;
                sideDistY = (mapY + 1.0f - pos.y) * deltaDistY;
            }

            while (hit == 0) {
                if (sideDistX < sideDistY) {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                    if (1.0f / rayDir.x < 0) {
                        side = 2;
                    }
                } else {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }
                
                if (worldMap[mapX][mapY] > 0) {
                    hit = 1;
                }
            }
            if (side != 1) {
                perpWallDist = sideDistX - deltaDistX;
            } else {
                perpWallDist = sideDistY - deltaDistY;
            }
            
            int lineHeight = screenHeight / perpWallDist;

            int drawStart = CLAMP(((screenHeight - lineHeight) / 2), 0, screenHeight - 1);
            int drawEnd = CLAMP(((screenHeight + lineHeight) / 2), 0, screenHeight - 1);
            
            int mapBlock = worldMap[mapX][mapY];
            Color wallColor = wallColors[mapBlock];

            if (side == 1) {
                wallColor.r = wallColor.r / 1.5f;
                wallColor.g = wallColor.g / 1.5f;
                wallColor.b = wallColor.b / 1.5f;
            } else if (side == 2) {
                wallColor.r = wallColor.r / 3;
                wallColor.g = wallColor.g / 3;
                wallColor.b = wallColor.b / 3;    
            }

            DrawLine(x, drawStart, x, drawEnd, wallColor);
            

        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}