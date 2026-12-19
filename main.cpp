#include "raylib.h"
#include <string>
using namespace std;

// Pixel Art Gallery Card - Computer Monitor
// 24x24 grid, 9 colours, core PF arrays and loops.

const int ROWS = 24;
const int COLS = 24;
const int TOTAL_COLORS = 9;

// Zero-initialized 24x24 grid
int art[ROWS][COLS] = {};

// Build the monitor from simple rectangular pixel blocks.
// Each assignment writes a colour code into the 2D array.
void fillBox(int r1, int c1, int r2, int c2, int colour)
{
    for (int r = r1; r <= r2; r++)
    {
        for (int c = c1; c <= c2; c++)
        {
            art[r][c] = colour;
        }
    }
}

void createArtwork()
{
    fillBox(3, 4, 16, 19, 1);   // dark monitor frame
    fillBox(4, 5, 15, 18, 2);   // silver border
    fillBox(5, 6, 14, 17, 3);   // screen frame
    fillBox(6, 7, 13, 16, 4);   // dark screen background

    // Pixel sun and simple landscape on the screen
    fillBox(7, 8, 8, 9, 5);     // yellow sun
    fillBox(7, 10, 8, 11, 5);
    fillBox(9, 8, 9, 11, 5);
    fillBox(10, 7, 10, 12, 5);

    fillBox(11, 7, 11, 10, 6);  // green hills
    fillBox(10, 11, 10, 13, 6);
    fillBox(12, 6, 12, 12, 6);
    fillBox(13, 6, 13, 16, 6);

    fillBox(11, 13, 11, 16, 7); // blue water/sky detail
    fillBox(12, 13, 12, 16, 7);

    fillBox(7, 14, 7, 15, 8);   // small pink cloud
    fillBox(8, 13, 8, 16, 8);

    fillBox(17, 9, 19, 14, 1);  // stand
    fillBox(20, 7, 20, 16, 1);  // base
    fillBox(18, 10, 18, 13, 2);
    fillBox(21, 8, 21, 15, 2);

    // Small coloured control lights
    art[16][16] = 5;
    art[16][17] = 6;
    art[16][18] = 8;
}

Color getColor(int code)
{
    switch (code)
    {
        case 0: return Color{24, 27, 40, 255};       // background
        case 1: return Color{35, 39, 55, 255};       // dark outline
        case 2: return Color{190, 198, 210, 255};    // silver
        case 3: return Color{70, 80, 105, 255};      // screen frame
        case 4: return Color{22, 45, 66, 255};       // screen dark
        case 5: return Color{255, 210, 75, 255};     // yellow
        case 6: return Color{100, 190, 115, 255};    // green
        case 7: return Color{80, 170, 220, 255};     // cyan blue
        case 8: return Color{235, 125, 160, 255};    // pink
        default: return BLACK;
    }
}

int main()
{
    const int screenWidth = 1100;
    const int screenHeight = 780;

    string artworkTitle = "PIXEL DESKTOP";
    string artworkTheme = "Retro Computer - Digital Landscape";
    string studentName = "Abdullah Saghir";
    string registration = "260201105";
    string section = "CS07(A)";
    string cardLabel = "PF GUI - PIXEL ART GALLERY";

    string colorNames[TOTAL_COLORS] = {
        "Background", "Dark Outline", "Silver", "Screen Frame",
        "Dark Screen", "Yellow", "Green", "Cyan Blue", "Pink"
    };

    int colorCounts[TOTAL_COLORS] = {0};
    int artworkPixels = 0;
    int colorsUsed = 0;

    createArtwork();

    // Count every colour dynamically by scanning the 2D array with bounds checking.
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            int code = art[i][j];
            if (code >= 0 && code < TOTAL_COLORS)
            {
                colorCounts[code]++;
                if (code != 0)
                    artworkPixels++;
            }
        }
    }

    for (int i = 0; i < TOTAL_COLORS; i++)
    {
        if (colorCounts[i] > 0)
            colorsUsed++;
    }

    InitWindow(screenWidth, screenHeight, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{17, 20, 31, 255});

        // 1. Outer frame and margins
        DrawRectangleLinesEx(Rectangle{18, 18, 1064, 744}, 3, Color{110, 125, 155, 255});

        // 2. Header box
        DrawRectangleLines(35, 35, 1030, 85, Color{110, 125, 155, 255});
        DrawText(artworkTitle.c_str(), 55, 48, 28, RAYWHITE);
        DrawText(artworkTheme.c_str(), 57, 84, 17, Color{180, 190, 210, 255});

        // 3. Pixel art canvas box
        DrawRectangleLines(35, 140, 620, 510, Color{110, 125, 155, 255});
        DrawText("PIXEL ART CANVAS (24 x 24)", 55, 153, 18, RAYWHITE);

        int cellSize = 19;
        int startX = 78;
        int startY = 190;

        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                int x = startX + j * cellSize;
                int y = startY + i * cellSize;
                DrawRectangle(x, y, cellSize, cellSize, getColor(art[i][j]));
                DrawRectangleLines(x, y, cellSize, cellSize, Color{45, 50, 65, 255});
            }
        }

        // 4. Legend and statistics box
        DrawRectangleLines(675, 140, 390, 510, Color{110, 125, 155, 255});
        DrawText("COLOR LEGEND & STATISTICS", 695, 153, 18, RAYWHITE);

        for (int i = 0; i < TOTAL_COLORS; i++)
        {
            int y = 190 + i * 34;
            DrawRectangle(700, y, 24, 24, getColor(i));
            DrawRectangleLines(700, y, 24, 24, Color{210, 215, 225, 255});
            DrawText(colorNames[i].c_str(), 738, y + 3, 16, RAYWHITE);
            DrawText(TextFormat("%d px", colorCounts[i]), 980, y + 3, 16, Color{190, 200, 215, 255});
        }

        DrawLine(695, 505, 1045, 505, Color{110, 125, 155, 255});
        DrawText("SUMMARY", 700, 520, 18, RAYWHITE);
        DrawText(TextFormat("Total Cells: %d", ROWS * COLS), 700, 550, 17, RAYWHITE);
        DrawText(TextFormat("Artwork Pixels: %d", artworkPixels), 700, 578, 17, RAYWHITE);
        DrawText(TextFormat("Colors Used: %d", colorsUsed), 700, 606, 17, RAYWHITE);

        // 5. Footer box
        DrawRectangleLines(35, 670, 1030, 70, Color{110, 125, 155, 255});
        DrawText(studentName.c_str(), 55, 682, 18, RAYWHITE);
        DrawText(TextFormat("Reg No: %s   |   Section: %s", registration.c_str(), section.c_str()), 310, 685, 16, RAYWHITE);
        DrawText(cardLabel.c_str(), 55, 712, 14, Color{180, 190, 210, 255});

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
