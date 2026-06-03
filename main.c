#include "raylib.h"
#include "stdbool.h"
#include "time.h"
#include "stdlib.h"

typedef struct {
   int id;
   Rectangle rect;
   bool revealed;
   bool matched;
} Card;


int main(void)
{
    InitWindow(800, 450, "Mind Arcade");
    SetTargetFPS(60);

    int cols = 5;
    int rows = 5;
    Card cards[25];
    int index = 0;
    int cellSize = 50;
    int gridX = 300;
    int gridY = 100;
    int gridW = 250;
    int gridH = 250;

    //Start random numbers using the current time so every run is different
    srand(time(NULL));

    for (int row = 0; row < rows; row++)
{
    for (int col = 0; col < cols; col++)
    {
        cards[index].id = (rand() % 5) + 1;

        cards[index].rect.x = gridX + col * cellSize;
        cards[index].rect.y = gridY + row * cellSize;

        cards[index].rect.width = cellSize;
        cards[index].rect.height = cellSize;

        cards[index].revealed = false;
        cards[index].matched = false;

        index++;
    }
}

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw vertical lines
        for (int x = gridX; x <= gridX + gridW; x += cellSize)
        {
            DrawLine(x, gridY, x, gridY + gridH, DARKGRAY);
        }
        // Draw horizontal lines
        for (int y = gridY; y <= gridY + gridH; y += cellSize)
        {
            DrawLine(gridX, y, gridX + gridW, y, DARKGRAY);
        }

        //Get the mouse position
        Vector2 mousePos = GetMousePosition();

        //reveal the clicked card
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (int i = 0; i < rows * cols; i++)
            {
                if (CheckCollisionPointRec(mousePos, cards[i].rect))
                {
                    cards[i].revealed = true;
                }
            }
        }

        for (int i = 0; i < rows * cols; i++)
        {
            if (cards[i].revealed)
            {   
                //Drawing the grid cell boder
                DrawRectangleLines(
                    cards[i].rect.x,
                    cards[i].rect.y,
                    cards[i].rect.width,
                    cards[i].rect.height,
                    BLACK
                );
                
                //Drawing the card number
                DrawText(
                    TextFormat("%d", cards[i].id),
                    cards[i].rect.x + 20,
                    cards[i].rect.y + 15,
                    20,
                    RED
                );
            
            }
            else
            {
                DrawRectangleRec(cards[i].rect, BROWN);
                DrawRectangleLines(
                cards[i].rect.x,
                cards[i].rect.y,
                cards[i].rect.width,
                cards[i].rect.height,
                BLACK
            );
            }
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}