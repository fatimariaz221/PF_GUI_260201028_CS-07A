#include "raylib.h"
#include <string>
using namespace std;

// Window size
const int WIDTH = 1100;
const int HEIGHT = 740;

// Grid size
const int ROWS = 24;
const int COLS = 24;
const int CELL = 18;

// Student information
string studentName = "fatima riaz";
string rollNumber = "260201028";
string section = "cs 07A";

// Artwork information
string title = "SUNSET LAKE";
string theme = "Pixel Art Gallery - Nature Theme";

// 2D pixel art array
int art[ROWS][COLS];

// Color names
string colorNames[10] = {
    "Night Sky",
    "Purple",
    "Pink",
    "Orange",
    "Sun Yellow",
    "Mountain",
    "Cloud / Snow",
    "Lake Blue",
    "Water Ripple",
    "Dark Trees"
};

// Color mapper using switch
Color getColor(int code)
{
    switch (code)
    {
        case 0: return {31, 43, 72, 255};
        case 1: return {91, 82, 139, 255};
        case 2: return {174, 112, 164, 255};
        case 3: return {255, 177, 126, 255};
        case 4: return {255, 224, 139, 255};
        case 5: return {75, 83, 126, 255};
        case 6: return {226, 218, 220, 255};
        case 7: return {42, 91, 126, 255};
        case 8: return {104, 151, 165, 255};
        case 9: return {29, 55, 75, 255};

        default: return BLACK;
    }
}

// Create pixel artwork
void createArtwork()
{
    // Background sky
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (r < 4)
                art[r][c] = 0;
            else if (r < 7)
                art[r][c] = 1;
            else if (r < 10)
                art[r][c] = 2;
            else
                art[r][c] = 3;
        }
    }

    // Sun
    for (int r = 4; r < 10; r++)
    {
        for (int c = 9; c < 15; c++)
        {
            art[r][c] = 4;
        }
    }

    // Clouds
    for (int c = 3; c < 7; c++)
        art[3][c] = 6;

    for (int c = 2; c < 8; c++)
        art[4][c] = 6;

    for (int c = 18; c < 22; c++)
        art[4][c] = 6;

    for (int c = 17; c < 23; c++)
        art[5][c] = 6;

    // Mountains
    for (int c = 0; c < COLS; c++)
    {
        int peak1 = 12 - (c > 5 ? c - 5 : 5 - c) / 2;
        int peak2 = 12 - (c > 19 ? c - 19 : 19 - c) / 2;

        for (int r = 11; r < 16; r++)
        {
            if (r >= peak1 || r >= peak2)
                art[r][c] = 5;
        }
    }

    // Snow on mountain peaks
    art[10][5] = 6;
    art[11][4] = 6;
    art[11][5] = 6;
    art[10][19] = 6;
    art[11][18] = 6;
    art[11][19] = 6;

    // Lake
    for (int r = 16; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            art[r][c] = 7;
        }
    }

    // Water reflections
    for (int c = 9; c < 15; c++)
        art[16][c] = 4;

    for (int c = 10; c < 14; c++)
        art[18][c] = 3;

    for (int c = 8; c < 16; c++)
        art[20][c] = 4;

    for (int c = 10; c < 14; c++)
        art[22][c] = 3;

    // Water ripples
    for (int c = 2; c < 6; c++)
        art[18][c] = 8;

    for (int c = 18; c < 22; c++)
        art[17][c] = 8;

    for (int c = 3; c < 7; c++)
        art[21][c] = 8;

    for (int c = 17; c < 22; c++)
        art[20][c] = 8;

    // Pine trees on the sides
    for (int r = 16; r < 20; r++)
    {
        for (int c = 0; c < 24; c++)
        {
            if ((c >= 1 && c <= 3) ||
                (c >= 20 && c <= 22))
            {
                if (r == 16 || r == 17 || r == 18)
                    art[r][c] = 9;
            }
        }
    }
}

// Draw pixel art
void drawArtwork()
{
    int startX = 90;
    int startY = 190;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            DrawRectangle(
                startX + c * CELL,
                startY + r * CELL,
                CELL,
                CELL,
                getColor(art[r][c])
            );

            // Cell borders
            DrawRectangleLines(
                startX + c * CELL,
                startY + r * CELL,
                CELL,
                CELL,
                DARKGRAY
            );
        }
    }
}

// Draw color legend and statistics
void drawLegend()
{
    int counts[10] = {0};

    // Dynamically count pixels
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            counts[art[r][c]]++;
        }
    }

    DrawText("COLOR LEGEND", 650, 175, 22, RAYWHITE);

    // Draw color swatches and counts
    for (int i = 0; i < 10; i++)
    {
        int y = 215 + i * 29;

        DrawRectangle(650, y, 22, 22, getColor(i));

        DrawRectangleLines(650, y, 22, 22, GRAY);

        DrawText(
            colorNames[i].c_str(),
            685,
            y + 3,
            17,
            RAYWHITE
        );

        DrawText(
            TextFormat("%d px", counts[i]),
            970,
            y + 3,
            16,
            SKYBLUE
        );
    }

    // Calculate statistics
    int totalCells = ROWS * COLS;
    int artworkPixels = totalCells - counts[0];

    int colorsUsed = 0;

    for (int i = 0; i < 10; i++)
    {
        if (counts[i] > 0)
            colorsUsed++;
    }

    // Statistics section
    DrawLine(645, 510, 1040, 510, GRAY);

    DrawText("ARTWORK STATISTICS", 650, 525, 20, YELLOW);

    DrawText(
        TextFormat("Total Cells: %d", totalCells),
        650, 560, 18, RAYWHITE
    );

    DrawText(
        TextFormat("Artwork Pixels: %d", artworkPixels),
        650, 590, 18, RAYWHITE
    );

    DrawText(
        TextFormat("Colors Used: %d", colorsUsed),
        650, 620, 18, RAYWHITE
    );
}

int main()
{
    InitWindow(WIDTH, HEIGHT, "Pixel Art Gallery");
    SetTargetFPS(60);

    createArtwork();

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground({20, 28, 48, 255});

        // 1. Outer frame
        DrawRectangleLines(20, 20, 1060, 700, SKYBLUE);

        // 2. Header box
        DrawRectangle(40, 40, 1020, 80, {35, 48, 72, 255});
        DrawRectangleLines(40, 40, 1020, 80, GRAY);

        DrawText(title.c_str(), 65, 52, 30, YELLOW);
        DrawText(theme.c_str(), 65, 88, 18, SKYBLUE);

        // 3. Pixel art canvas box
        DrawRectangle(40, 140, 550, 500, {27, 37, 59, 255});
        DrawRectangleLines(40, 140, 550, 500, GRAY);

        DrawText("24 x 24 PIXEL ART CANVAS",
                 145, 153, 20, RAYWHITE);

        drawArtwork();

        // 4. Color legend and statistics box
        DrawRectangle(610, 140, 450, 500, {27, 37, 59, 255});
        DrawRectangleLines(610, 140, 450, 500, GRAY);

        drawLegend();

        // 5. Footer box
        DrawRectangle(40, 660, 1020, 40, {35, 48, 72, 255});
        DrawRectangleLines(40, 660, 1020, 40, GRAY);

        DrawText(studentName.c_str(), 55, 672, 16, RAYWHITE);

        DrawText(rollNumber.c_str(), 300, 672, 16, RAYWHITE);

        DrawText(section.c_str(), 550, 672, 16, RAYWHITE);

        DrawText("PF ASSIGNMENT", 850, 672, 16, YELLOW);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}