#include <stdio.h>
#include <string.h>
#include "raylib.h"
# include<stdlib.h>
# include<time.h>
#include <ctype.h>


#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 800

#define TILE_SIZE 60
#define TILE_MARGIN 5
#define START_X 30 // X offset for the grid
#define START_Y 70 // Y offset for the grid

typedef enum { //enum is a user-defined datatype comprising of integers only
    TILE_EMPTY,
    TILE_ABSENT,  //  (gray)
    TILE_PRESENT, //  (yellow)
    TILE_CORRECT  //  (GREEN)
} TileStatus;

typedef struct { //typedef improves readablilty of definition (int INTEGER)
    char letter;
    TileStatus status;
} Tile;

typedef struct {
    Tile grid[6][5];       // The 6x5 grid
    char solution[6];      
    int currentRow;        
    int currentCol;        
    bool gameOver;
    bool won;
} GameState;

//check the current guess
void checkGuess(GameState *game) {
    if (game->currentRow >= 6) return; // Safety check
    
    char guess[6] = {0};
    bool correctPositions[5] = {false};
    bool usedSolutionLetters[5] = {false};
    
    // First pass (GREEN tiles)
    for (int i = 0; i < 5; i++) {
        guess[i] = game->grid[game->currentRow][i].letter;
        if (guess[i] == game->solution[i]) {
            game->grid[game->currentRow][i].status = TILE_CORRECT;
            correctPositions[i] = true;
            usedSolutionLetters[i] = true;
        }
    }
    
    // Second pass (yellow tiles) and absent (gray tiles)
    for (int i = 0; i < 5; i++) {
        if (correctPositions[i]) continue;
        
        bool found = false;
        for (int j = 0; j < 5; j++) {
            // Check if this solution letter hasn't been used yet and matches
            if (!usedSolutionLetters[j] && guess[i] == game->solution[j]) {
                game->grid[game->currentRow][i].status = TILE_PRESENT;
                usedSolutionLetters[j] = true;
                found = true;
                break;
            }
        }
        
        // If not found, mark as absent
        if (!found) {
            game->grid[game->currentRow][i].status = TILE_ABSENT;
        }
    }
    
    // Check if the player won
    game->won = true;
    for (int i = 0; i < 5; i++) {
        if (game->grid[game->currentRow][i].status != TILE_CORRECT) {
            game->won = false;
            break;
        }
    }
    
    if (game->won) {
        game->gameOver = true;
    }
}

// Function to get color based on tile status
Color getTileColor(TileStatus status) {
    switch (status) {
        case TILE_EMPTY:   return DARKGRAY;
        case TILE_ABSENT:  return DARKGRAY;
        case TILE_PRESENT: return YELLOW;   
        case TILE_CORRECT: return GREEN;    
        default: return DARKGRAY;
    }
}




void restartGame(GameState *game, const char *list[]) {
    // New random guess
    const char *newWord = list[rand() % 100];
    strcpy(game->solution, newWord);

    // Reset variables
    game->currentRow = 0;
    game->currentCol = 0;
    game->gameOver = false;
    game->won = false;

    // Reset grid
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 5; col++) {
            game->grid[row][col].letter = ' ';
            game->grid[row][col].status = TILE_EMPTY;
        }
    }
}


int main(void) {

    const char *list[] = {
        "juice","award","judge","alarm","earth","urban","bring","prime","spine","anger",
        "adult","plate","laser","mouse","still","wider","flash","input","apart","outer",
        "apple","tribe","spend","grand","think","straw","ahead","honey","armor","crowd",
        "later","music","happy","sharp","click","layer","stone","minor","adapt","cream",
        "couch","pause","faith","slice","build","light","piece","wrist","trend","proof",
        "story","thing","video","alter","train","sound","entry","civil","tiger","grain",
        "fleet","about","river","stage","empty","press","ideal","style","stood","pupil",
        "favor","grown","solve","court","alive","claim","steel","theme","quick","river",
        "ready","value","brick","board","pulse","knife","eager","space","drink","focus",
        "plant","early","adopt","fruit","taste","apply","spare","vapor","drink","track",
        "blend","grand","slice","plate","tribe","steel","track","alert","slice","juice",
        "blend","track","grand","alert","tribe","sound","plate","steel","blend","slice",
        "spine","track","juice","alert","sound","grand","tribe","track","fruit","blend",
        "slice","plate","steel","alert","juice","tribe","spine","track","blend","grand",
        "alert","tribe","sound","plate","juice","steel","blend","track","tribe","slice",
        "plate","alert","steel","slice","juice","blend","track","grand","alert","tribe",
        "sound","plate","juice","steel","blend","track","tribe","steel","alert","slice",
        "spine","juice","track","blend","grand","alert","tribe","sound","plate","juice",
        "steel","blend","track","grand","alert","tribe","spine","sound","juice","blend",
        "steel","alert","track","tribe","plate","spine","grand","alert","juice","sound",
        "blend","track","tribe","steel","alert","slice","spine","juice","track","blend",
        "grand","alert","tribe","sound","plate","juice","steel","blend","track","tribe",
        "steel","alert","slice","spine","juice","track","blend","grand","alert","tribe"
};

    int countr = sizeof(list) / sizeof(list[0]);


    srand(time(0));

     const char *word = list[rand() % countr];


    // --- Initialization ---
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Wordle Test");
    SetTargetFPS(60);

    GameState game = {0};
    
    // Set the solution word
    strcpy(game.solution,word);
    
    // Initialize the grid
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 5; col++) {
            game.grid[row][col].letter = ' ';
            game.grid[row][col].status = TILE_EMPTY;
        }
    }
  

    // --- Main Game Loop ---
    while (!WindowShouldClose()) {
        // Key Input
        int key = GetKeyPressed();
        
        if (key >= KEY_A && key <= KEY_Z && !game.gameOver) {
            // Add letter to the grid if not full
            if (game.currentCol < 5) {
                game.grid[game.currentRow][game.currentCol].letter = (char)tolower(key);
                game.currentCol++;
            }
        }

        // Backspace functionality
        if (IsKeyPressed(KEY_BACKSPACE) && !game.gameOver) {
            if (game.currentCol > 0) {
                game.currentCol--;
                game.grid[game.currentRow][game.currentCol].letter = ' ';
                game.grid[game.currentRow][game.currentCol].status = TILE_EMPTY;
            }
        }

        // Enter key functionality
        if (IsKeyPressed(KEY_ENTER) && !game.gameOver) {
            // Check if current row has exactly 5 letters
            if (game.currentCol == 5) {
                // Check the guess against the solution
                checkGuess(&game);
                
                // Move to next row and reset column (if game isn't over)
                if (!game.gameOver) {
                    game.currentRow++;
                    game.currentCol = 0;
                    
                    // Check if game is over
                    if (game.currentRow >= 6) {
                        game.gameOver = true;
                    }
                }
            }
        }
        // Restart button click detection
        Vector2 mouse = GetMousePosition();
        Rectangle restartBtn = { 130, SCREEN_HEIGHT - 80, 140, 40 };

        if (CheckCollisionPointRec(mouse, restartBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            restartGame(&game, list);
        }


        // --------------- GRAPHICS -----------------
        BeginDrawing();
        ClearBackground(BLACK); // Black background

        DrawText("WORDLE", (SCREEN_WIDTH - MeasureText("WORDLE", 20)) / 2, 25, 20, LIGHTGRAY);

        // 6x5 grid
        for (int row = 0; row < 6; row++) {
            for (int col = 0; col < 5; col++) {
                int posX = START_X + col * (TILE_SIZE + TILE_MARGIN);
                int posY = START_Y + row * (TILE_SIZE + TILE_MARGIN);

                // Get the tile and its color based on status
                Tile tile = game.grid[row][col];
                Color tileColor = getTileColor(tile.status);
                
                // Draw the tile background
                DrawRectangle(posX, posY, TILE_SIZE, TILE_SIZE, tileColor);
                
                // Draw border
                DrawRectangleLinesEx((Rectangle){posX, posY, TILE_SIZE, TILE_SIZE}, 2, LIGHTGRAY);

                // Only draw if the letter is not empty
                if (tile.letter != ' ' && tile.letter != '\0') {
                    // Convert char 'A' to string "A" (for DrawText)
                    char letterStr[2] = { tile.letter, '\0' }; 

                    // Calculate position to center the text
                    int textWidth = MeasureText(letterStr, 40);
                    int textPosX = posX + (TILE_SIZE - textWidth) / 2;
                    int textPosY = posY + 10; // Good vertical offset

                    // Choose text color based on background
                    Color textColor = (tile.status == TILE_EMPTY) ? RAYWHITE : BLACK;
                    
                    // Draw the letter
                    DrawText(letterStr, textPosX, textPosY, 40, textColor);
                }
            }
        }
        
        // Display game status
        if (game.gameOver) {
            if (game.won) {
                DrawText("YOU WIN", (SCREEN_WIDTH - MeasureText("YOU WIN", 30)) / 2, 
                        SCREEN_HEIGHT - 150, 30, GREEN);

                         DrawRectangleRec(restartBtn, GRAY);
            DrawRectangleLinesEx(restartBtn, 2, WHITE);
            DrawText("RESTART", 150, SCREEN_HEIGHT - 70, 20, WHITE);

            } else {
                DrawText("GAME OVER", (SCREEN_WIDTH - MeasureText("GAME OVER", 30)) / 2, 
                        SCREEN_HEIGHT - 150, 30, RED);
                char solutionText[20];
                printf(solutionText, "Word: %s", game.solution);
                DrawText("The correct word was: ", (SCREEN_WIDTH - MeasureText("The correct word was: ", 20)) / 2, 
                        SCREEN_HEIGHT - 290, 20, LIGHTGRAY);
                DrawText(game.solution, (SCREEN_WIDTH - MeasureText(game.solution, 20)) / 2, 
                        SCREEN_HEIGHT - 270, 20, LIGHTGRAY);

            DrawRectangleRec(restartBtn, GRAY);
            DrawRectangleLinesEx(restartBtn, 2, WHITE);
            DrawText("RESTART", 150, SCREEN_HEIGHT - 70, 20, WHITE);
            
                        }

        } else if (game.currentRow < 6) {
            char statusText[20];
            sprintf(statusText, "Row: %d/6", game.currentRow + 1);
            DrawText(statusText, 10, SCREEN_HEIGHT - 30, 20, LIGHTGRAY);
        }
       

        int legendX = 40;
        int legendY = SCREEN_HEIGHT - 200;
        int boxSize = 15;
        int spacing = 5;

        // GREEN box
        DrawRectangle(legendX, legendY, boxSize, boxSize, GREEN);
        DrawText("Correct position", legendX + boxSize + spacing, legendY - 2, 15, RAYWHITE);

        // Yellow box
        DrawRectangle(legendX, legendY + boxSize + spacing, boxSize, boxSize, YELLOW);
        DrawText("Wrong position", legendX + boxSize + spacing, legendY + boxSize + spacing - 2, 15, RAYWHITE);




        EndDrawing();
    }

    // --- De-Initialization ---
    CloseWindow();
    return 0;
}