#include "raylib.h"

const int SQUARE_SIZE = 20;
const int GRID_HORIZONTAL_SIZE = 12;
const int GRID_VERTICAL_SIZE = 20;
const int LATERAL_SPEED = 10;
const int TURNING_SPEED = 12;
const int FAST_FALL_AWAIT_COUNTER = 30;
const int FADING_TIME = 33;

const int screenWidth = 800;
const int screenHeight = 450;

enum class GridSquare { EMPTY, MOVING, FULL, BLOCK, FADING };

class TetrisGame {
private:
    bool gameOver;
    bool pause;
    bool beginPlay;
    bool pieceActive;
    bool detection;
    bool lineToDelete;

    GridSquare grid[GRID_HORIZONTAL_SIZE][GRID_VERTICAL_SIZE];
    GridSquare piece[4][4];
    GridSquare incomingPiece[4][4];

    int piecePositionX;
    int piecePositionY;
    int level;
    int lines;

    int gravityMovementCounter;
    int lateralMovementCounter;
    int turnMovementCounter;
    int fastFallMovementCounter;
    int fadeLineCounter;
    int gravitySpeed;
    Color fadingColor;

public:
    TetrisGame() {
        Init();
    }

    void Init() {
        level = 1;
        lines = 0;
        fadingColor = GRAY;
        piecePositionX = 0;
        piecePositionY = 0;
        pause = false;
        gameOver = false;
        beginPlay = true;
        pieceActive = false;
        detection = false;
        lineToDelete = false;
        gravityMovementCounter = 0;
        lateralMovementCounter = 0;
        turnMovementCounter = 0;
        fastFallMovementCounter = 0;
        fadeLineCounter = 0;
        gravitySpeed = 30;

        for (int i = 0; i < GRID_HORIZONTAL_SIZE; i++) {
            for (int j = 0; j < GRID_VERTICAL_SIZE; j++) {
                if ((j == GRID_VERTICAL_SIZE - 1) || (i == 0) || (i == GRID_HORIZONTAL_SIZE - 1)) 
                    grid[i][j] = GridSquare::BLOCK;
                else 
                    grid[i][j] = GridSquare::EMPTY;
            }
        }

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) incomingPiece[i][j] = GridSquare::EMPTY;
        }
    }

    void Update() {
        if (gameOver) {
            if (IsKeyPressed(KEY_ENTER)) Init();
            return;
        }

        if (IsKeyPressed('P')) pause = !pause;

        if (!pause) {
            if (!lineToDelete) {
                if (!pieceActive) {
                    pieceActive = CreatePiece();
                    fastFallMovementCounter = 0;
                } else {
                    UpdatePieceMovement();
                }
                CheckGameOver();
            } else {
                UpdateLineDeletion();
            }
        }
    }

    void Draw() {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (!gameOver) {
            DrawGrid();
            DrawIncomingPiece();
            if (pause) DrawText("GAME PAUSED", screenWidth / 2 - MeasureText("GAME PAUSED", 40) / 2, screenHeight / 2 - 40, 40, GRAY);
        } else {
            DrawText("PRESS [ENTER] TO PLAY AGAIN", screenWidth / 2 - MeasureText("PRESS [ENTER] TO PLAY AGAIN", 20) / 2, screenHeight / 2 - 50, 20, GRAY);
        }
        EndDrawing();
    }

private:
    bool CreatePiece() {
        piecePositionX = (GRID_HORIZONTAL_SIZE - 4) / 2;
        piecePositionY = 0;

        if (beginPlay) {
            GetRandomPiece();
            beginPlay = false;
        }

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) piece[i][j] = incomingPiece[i][j];
        }

        GetRandomPiece();

        for (int i = piecePositionX; i < piecePositionX + 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (piece[i - piecePositionX][j] == GridSquare::MOVING) grid[i][j] = GridSquare::MOVING;
            }
        }
        return true;
    }

    void GetRandomPiece() {
        int random = GetRandomValue(0, 6);
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) incomingPiece[i][j] = GridSquare::EMPTY;
        }

        switch (random) {
            case 0: incomingPiece[1][1] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; incomingPiece[1][2] = GridSquare::MOVING; incomingPiece[2][2] = GridSquare::MOVING; break;
            case 1: incomingPiece[1][0] = GridSquare::MOVING; incomingPiece[1][1] = GridSquare::MOVING; incomingPiece[1][2] = GridSquare::MOVING; incomingPiece[2][2] = GridSquare::MOVING; break;
            case 2: incomingPiece[1][2] = GridSquare::MOVING; incomingPiece[2][0] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; incomingPiece[2][2] = GridSquare::MOVING; break;
            case 3: incomingPiece[0][1] = GridSquare::MOVING; incomingPiece[1][1] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; incomingPiece[3][1] = GridSquare::MOVING; break;
            case 4: incomingPiece[1][0] = GridSquare::MOVING; incomingPiece[1][1] = GridSquare::MOVING; incomingPiece[1][2] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; break;
            case 5: incomingPiece[1][1] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; incomingPiece[2][2] = GridSquare::MOVING; incomingPiece[3][2] = GridSquare::MOVING; break;
            case 6: incomingPiece[1][2] = GridSquare::MOVING; incomingPiece[2][2] = GridSquare::MOVING; incomingPiece[2][1] = GridSquare::MOVING; incomingPiece[3][1] = GridSquare::MOVING; break;
        }
    }

    void UpdatePieceMovement() {
        fastFallMovementCounter++;
        gravityMovementCounter++;
        lateralMovementCounter++;
        turnMovementCounter++;

        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT)) lateralMovementCounter = LATERAL_SPEED;
        if (IsKeyPressed(KEY_UP)) turnMovementCounter = TURNING_SPEED;

        if (IsKeyDown(KEY_DOWN) && (fastFallMovementCounter >= FAST_FALL_AWAIT_COUNTER)) gravityMovementCounter += gravitySpeed;

        if (gravityMovementCounter >= gravitySpeed) {
            CheckDetection();
            ResolveFallingMovement();
            CheckCompletion();
            gravityMovementCounter = 0;
        }

        if (lateralMovementCounter >= LATERAL_SPEED) {
            if (!ResolveLateralMovement()) lateralMovementCounter = 0;
        }

        if (turnMovementCounter >= TURNING_SPEED) {
            if (ResolveTurnMovement()) turnMovementCounter = 0;
        }
    }

    void ResolveFallingMovement() {
        if (detection) {
            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                    if (grid[i][j] == GridSquare::MOVING) {
                        grid[i][j] = GridSquare::FULL;
                        detection = false;
                        pieceActive = false;
                    }
                }
            }
        } else {
            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                    if (grid[i][j] == GridSquare::MOVING) {
                        grid[i][j + 1] = GridSquare::MOVING;
                        grid[i][j] = GridSquare::EMPTY;
                    }
                }
            }
            piecePositionY++;
        }
    }

    bool ResolveLateralMovement() {
        bool collision = false;
        if (IsKeyDown(KEY_LEFT)) {
            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                    if (grid[i][j] == GridSquare::MOVING && (i - 1 == 0 || grid[i - 1][j] == GridSquare::FULL)) collision = true;
                }
            }
            if (!collision) {
                for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                    for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                        if (grid[i][j] == GridSquare::MOVING) {
                            grid[i - 1][j] = GridSquare::MOVING;
                            grid[i][j] = GridSquare::EMPTY;
                        }
                    }
                }
                piecePositionX--;
            }
        } else if (IsKeyDown(KEY_RIGHT)) {
            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                    if (grid[i][j] == GridSquare::MOVING && (i + 1 == GRID_HORIZONTAL_SIZE - 1 || grid[i + 1][j] == GridSquare::FULL)) collision = true;
                }
            }
            if (!collision) {
                for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                    for (int i = GRID_HORIZONTAL_SIZE - 2; i >= 1; i--) {
                        if (grid[i][j] == GridSquare::MOVING) {
                            grid[i + 1][j] = GridSquare::MOVING;
                            grid[i][j] = GridSquare::EMPTY;
                        }
                    }
                }
                piecePositionX++;
            }
        }
        return collision;
    }

    bool ResolveTurnMovement() {
        if (IsKeyDown(KEY_UP)) {
            GridSquare aux;
            bool checker = false;

            if (!checker) {
                aux = piece[0][0]; piece[0][0] = piece[3][0]; piece[3][0] = piece[3][3]; piece[3][3] = piece[0][3]; piece[0][3] = aux;
                aux = piece[1][0]; piece[1][0] = piece[3][1]; piece[3][1] = piece[2][3]; piece[2][3] = piece[0][2]; piece[0][2] = aux;
                aux = piece[2][0]; piece[2][0] = piece[3][2]; piece[3][2] = piece[1][3]; piece[1][3] = piece[0][1]; piece[0][1] = aux;
                aux = piece[1][1]; piece[1][1] = piece[2][1]; piece[2][1] = piece[2][2]; piece[2][2] = piece[1][2]; piece[1][2] = aux;
            }

            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                    if (grid[i][j] == GridSquare::MOVING) grid[i][j] = GridSquare::EMPTY;
                }
            }

            for (int i = piecePositionX; i < piecePositionX + 4; i++) {
                for (int j = piecePositionY; j < piecePositionY + 4; j++) {
                    if (piece[i - piecePositionX][j - piecePositionY] == GridSquare::MOVING) grid[i][j] = GridSquare::MOVING;
                }
            }
            return true;
        }
        return false;
    }

    void CheckDetection() {
        for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
            for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                if ((grid[i][j] == GridSquare::MOVING) && ((grid[i][j + 1] == GridSquare::FULL) || (grid[i][j + 1] == GridSquare::BLOCK))) detection = true;
            }
        }
    }

    void CheckCompletion() {
        for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
            int calculator = 0;
            for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                if (grid[i][j] == GridSquare::FULL) calculator++;
            }
            if (calculator == GRID_HORIZONTAL_SIZE - 2) {
                lineToDelete = true;
                for (int z = 1; z < GRID_HORIZONTAL_SIZE - 1; z++) grid[z][j] = GridSquare::FADING;
            }
        }
    }

    void UpdateLineDeletion() {
        fadeLineCounter++;
        fadingColor = (fadeLineCounter % 8 < 4) ? MAROON : GRAY;

        if (fadeLineCounter >= FADING_TIME) {
            int deletedLines = 0;
            for (int j = GRID_VERTICAL_SIZE - 2; j >= 0; j--) {
                while (grid[1][j] == GridSquare::FADING) {
                    for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) grid[i][j] = GridSquare::EMPTY;
                    for (int j2 = j - 1; j2 >= 0; j2--) {
                        for (int i2 = 1; i2 < GRID_HORIZONTAL_SIZE - 1; i2++) {
                            if (grid[i2][j2] == GridSquare::FULL || grid[i2][j2] == GridSquare::FADING) {
                                grid[i2][j2 + 1] = grid[i2][j2];
                                grid[i2][j2] = GridSquare::EMPTY;
                            }
                        }
                    }
                    deletedLines++;
                }
            }
            fadeLineCounter = 0;
            lineToDelete = false;
            lines += deletedLines;
        }
    }

    void CheckGameOver() {
        for (int j = 0; j < 2; j++) {
            for (int i = 1; i < GRID_HORIZONTAL_SIZE - 1; i++) {
                if (grid[i][j] == GridSquare::FULL) gameOver = true;
            }
        }
    }

    void DrawGrid() {
        Vector2 offset;
        offset.x = screenWidth / 2 - (GRID_HORIZONTAL_SIZE * SQUARE_SIZE / 2) - 50;
        offset.y = screenHeight / 2 - ((GRID_VERTICAL_SIZE - 1) * SQUARE_SIZE / 2) + SQUARE_SIZE * 2 - 50;
        int startX = offset.x;

        for (int j = 0; j < GRID_VERTICAL_SIZE; j++) {
            for (int i = 0; i < GRID_HORIZONTAL_SIZE; i++) {
                switch (grid[i][j]) {
                    case GridSquare::EMPTY: DrawRectangleLines(offset.x, offset.y, SQUARE_SIZE, SQUARE_SIZE, LIGHTGRAY); break;
                    case GridSquare::FULL: DrawRectangle(offset.x, offset.y, SQUARE_SIZE, SQUARE_SIZE, GRAY); break;
                    case GridSquare::MOVING: DrawRectangle(offset.x, offset.y, SQUARE_SIZE, SQUARE_SIZE, DARKGRAY); break;
                    case GridSquare::BLOCK: DrawRectangle(offset.x, offset.y, SQUARE_SIZE, SQUARE_SIZE, LIGHTGRAY); break;
                    case GridSquare::FADING: DrawRectangle(offset.x, offset.y, SQUARE_SIZE, SQUARE_SIZE, fadingColor); break;
                }
                offset.x += SQUARE_SIZE;
            }
            offset.x = startX;
            offset.y += SQUARE_SIZE;
        }
    }

    void DrawIncomingPiece() {
        int startX = 500;
        int startY = 45;
        for (int j = 0; j < 4; j++) {
            for (int i = 0; i < 4; i++) {
                if (incomingPiece[i][j] == GridSquare::EMPTY) DrawRectangleLines(startX + i * SQUARE_SIZE, startY + j * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE, LIGHTGRAY);
                else if (incomingPiece[i][j] == GridSquare::MOVING) DrawRectangle(startX + i * SQUARE_SIZE, startY + j * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE, GRAY);
            }
        }
        DrawText("INCOMING:", startX, startY - 20, 10, GRAY);
        DrawText(TextFormat("LINES: %04i", lines), startX, startY + 100, 10, GRAY);
    }
};

int main() {
    InitWindow(screenWidth, screenHeight, "Tetris C++");
    TetrisGame game;
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        game.Update();
        game.Draw();
    }
    CloseWindow();
    return 0;
}
