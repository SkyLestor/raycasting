#include "raylib.h"
#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(value, min, max) (MIN(MAX(value, min), max))

#define MAP_WIDTH 8
#define MAP_HEIGHT 8


typedef enum GameState
{
    MENU,
    GAME,
    EDITOR
} GameState;



// Function declarations
void HandleMenu(GameState *state, int screenWidth, int screenHeight);
void HandleEditor(GameState *state, int screenWidth, int screenHeight);
void HandleGame(int screenWidth, int screenHeight);



int worldMap[MAP_WIDTH][MAP_HEIGHT] = {
    {1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1}};

Color wallColors[4] = {BLANK, RED, BLUE, GREEN};

Vector2 pos = {4.5f, 4.5f};
Vector2 rayDir;

Vector2 dir = {1.0f, 0.0f};
Vector2 plane = {0.0f, 0.5f};

int currentBrush = 1; 

int main(void)
{

    InitWindow(1920, 1080, "Wolfenstein Raycaster");

    const int screenWidth = GetMonitorWidth(0);
    const int screenHeight = GetMonitorHeight(0);

    EnableCursor();
    ToggleFullscreen();
    SetExitKey(0);

    SetTargetFPS(60);

    GameState state = MENU;

    int exitApp = 0;

    while (!WindowShouldClose() && exitApp == 0)
    {
        BeginDrawing();

        switch (state)
        {
        case MENU:
            HandleMenu(&state, screenWidth, screenHeight);
            if (IsKeyPressed(KEY_ESCAPE)) {
                exitApp = 1; 
            }
            break;
        case GAME:
            HandleGame(screenWidth, screenHeight);
            if (IsKeyPressed(KEY_ESCAPE)) {
                state = MENU;
                EnableCursor(); 
            }
            break;

        case EDITOR:
            HandleEditor(&state, screenWidth, screenHeight);
            break;
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}





void HandleMenu(GameState *state, int screenWidth, int screenHeight) {
    if (IsKeyPressed(KEY_ENTER)) {
        *state = GAME;
        DisableCursor();
    }
    if (IsKeyPressed(KEY_E)) {
        *state = EDITOR;
        EnableCursor(); 
    }

    ClearBackground(DARKGRAY);
    DrawText("WOLFENSTEIN CLONE", screenWidth / 2 - 200, screenHeight / 2 - 50, 40, RAYWHITE);
    DrawText("Press ENTER to Play", screenWidth / 2 - 150, screenHeight / 2 + 20, 20, LIGHTGRAY);
    DrawText("Press E for Editor", screenWidth / 2 - 140, screenHeight / 2 + 60, 20, LIGHTGRAY);
    DrawText("Press ESC to Exit", screenWidth / 2 - 135, screenHeight / 2 + 120, 20, GRAY);
}

void HandleEditor(GameState *state, int screenWidth, int screenHeight) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        *state = MENU;
    }

    if (IsKeyPressed(KEY_ZERO)) currentBrush = 0;
    if (IsKeyPressed(KEY_ONE)) currentBrush = 1;
    if (IsKeyPressed(KEY_TWO)) currentBrush = 2;
    if (IsKeyPressed(KEY_THREE)) currentBrush = 3;

    int cellSize = screenHeight / MAP_HEIGHT; 
    int offsetX = (screenWidth - (MAP_WIDTH * cellSize)) / 2; // Center it

    float playerPixelX = offsetX + (pos.x * cellSize);
    float playerPixelY = pos.y * cellSize;

    

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition();
        int mapX = (mousePos.x - offsetX) / cellSize;
        int mapY = mousePos.y / cellSize;

        if (mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
            
            int isPlayerCell = (mapX == (int)pos.x && mapY == (int)pos.y);

            if (!isPlayerCell || currentBrush == 0) {
                worldMap[mapX][mapY] = currentBrush;
            }
        }
    }

    ClearBackground(RAYWHITE);
    DrawText("MAP EDITOR - Press ESC to return", 20, 20, 20, DARKGRAY);
    DrawText(TextFormat("Current Brush: %d (Press 0-3 to change)", currentBrush), 20, 50, 20, DARKGRAY);

    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            Rectangle rect = { offsetX + x * cellSize, y * cellSize, cellSize, cellSize };
            
            Color c = wallColors[worldMap[x][y]];
            if (worldMap[x][y] == 0) c = LIGHTGRAY; // Make empty air visible in the editor
            
            DrawRectangleRec(rect, c);
            DrawRectangleLinesEx(rect, 1, DARKGRAY); // Draw grid outlines
        }
    }

    DrawCircle((int)playerPixelX, (int)playerPixelY, cellSize / 4.0f, MAGENTA);

    Vector2 startLine = { playerPixelX, playerPixelY };
    Vector2 endLine = { 
        playerPixelX + (dir.x * cellSize * 0.5f), 
        playerPixelY + (dir.y * cellSize * 0.5f) 
    };
    DrawLineEx(startLine, endLine, 3.0f, MAGENTA);
}

void HandleGame(int screenWidth, int screenHeight)
{
    float moveSpeed = 2.0f * GetFrameTime();

    if (IsKeyDown(KEY_W))
    {
        if (worldMap[(int)(pos.x + moveSpeed * dir.x)][(int)pos.y] == 0)
        {
            pos.x += moveSpeed * dir.x;
        }
        if (worldMap[(int)pos.x][(int)(pos.y + moveSpeed * dir.y)] == 0)
        {
            pos.y += moveSpeed * dir.y;
        }
    }
    if (IsKeyDown(KEY_A))
    {
        if (worldMap[(int)(pos.x + moveSpeed * dir.y)][(int)pos.y] == 0)
        {
            pos.x += moveSpeed * dir.y;
        }
        if (worldMap[(int)pos.x][(int)(pos.y - moveSpeed * dir.x)] == 0)
        {
            pos.y -= moveSpeed * dir.x;
        }
    }
    if (IsKeyDown(KEY_D))
    {
        if (worldMap[(int)(pos.x - moveSpeed * dir.y)][(int)pos.y] == 0)
        {
            pos.x -= moveSpeed * dir.y;
        }
        if (worldMap[(int)pos.x][(int)(pos.y + moveSpeed * dir.x)] == 0)
        {
            pos.y += moveSpeed * dir.x;
        }
    }
    if (IsKeyDown(KEY_S))
    {
        if (worldMap[(int)(pos.x - moveSpeed * dir.x)][(int)pos.y] == 0)
        {
            pos.x -= moveSpeed * dir.x;
        }
        if (worldMap[(int)pos.x][(int)(pos.y - moveSpeed * dir.y)] == 0)
        {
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


    ClearBackground(RAYWHITE);

    DrawRectangleGradientV(0, 0, screenWidth, screenHeight / 2, BLUE, SKYBLUE);           
    DrawRectangle(0, screenHeight / 2, screenWidth, screenHeight / 2, DARKGREEN);

    for (int x = 0; x < screenWidth; x++)
    {
        float cameraX = x * 2 / (float)screenWidth - 1;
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

        if (rayDir.x < 0)
        {
            stepX = -1;
            sideDistX = (pos.x - mapX) * deltaDistX;
        }
        else
        {
            stepX = 1;
            sideDistX = (mapX + 1.0f - pos.x) * deltaDistX;
        }

        if (rayDir.y < 0)
        {
            stepY = -1;
            sideDistY = (pos.y - mapY) * deltaDistY;
        }
        else
        {
            stepY = 1;
            sideDistY = (mapY + 1.0f - pos.y) * deltaDistY;
        }

        while (hit == 0)
        {
            if (sideDistX < sideDistY)
            {
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
                if (1.0f / rayDir.x < 0)
                {
                    side = 2;
                }
            }
            else
            {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }

            if (worldMap[mapX][mapY] > 0)
            {
                hit = 1;
            }
        }
        if (side != 1)
        {
            perpWallDist = sideDistX - deltaDistX;
        }
        else
        {
            perpWallDist = sideDistY - deltaDistY;
        }

        int lineHeight = screenHeight / perpWallDist;

        int drawStart = CLAMP(((screenHeight - lineHeight) / 2), 0, screenHeight - 1);
        int drawEnd = CLAMP(((screenHeight + lineHeight) / 2), 0, screenHeight - 1);

        int mapBlock = worldMap[mapX][mapY];
        Color wallColor = wallColors[mapBlock];

        if (side == 1)
        {
            wallColor.r = wallColor.r / 1.5f;
            wallColor.g = wallColor.g / 1.5f;
            wallColor.b = wallColor.b / 1.5f;
        }
        else if (side == 2)
        {
            wallColor.r = wallColor.r / 3;
            wallColor.g = wallColor.g / 3;
            wallColor.b = wallColor.b / 3;
        }
        DrawLine(x, drawStart, x, drawEnd, wallColor);

    }

}
