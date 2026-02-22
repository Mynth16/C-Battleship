#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

static const char *CENTER = " CC ";
static const char *HIT    = " XX ";
static const char *MISS   = " !! ";
static const char *EMPTY  = " \xE2\x80\xA2  "; // bullet •
static const char *BORDER = "----";
static const char *VERT   = "|";

static int col, row;
static int grid[MAX_SIZE][MAX_SIZE];
static int shipCounter = 0;
static int turnCounter = 0;
static int ammo = 0;

int getValidInt(const char *prompt, int promptNum, int min, int max, const char *errorMessage) {
    while (1) {
        printf("%s", prompt);
        int input;
        if (scanf("%d", &input) != 1) {
            printf("Invalid input. Please enter a number\n");
            while (getchar() != '\n');
            continue;
        }
        if (promptNum == 1) {
            if (input % 2 == 0) {
                printf("%s\n", errorMessage);
                continue;
            }
        } else if (promptNum == 2 || promptNum == 3) {
            if (input < min || input > max) {
                printf("%s\n", errorMessage);
                continue;
            }
        }
        return input;
    }
}

void shuffleArray(int *array, int n) {
    for (int i = n; i > 0; i--) {
        int index = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[index];
        array[index] = temp;
    }
}

void spawnShip() {
    int shipY, shipX;
    do {
        shipY = rand() % col;
        shipX = rand() % row;
    } while (grid[shipY][shipX] != 0 || (shipY == col / 2 && shipX == row / 2));
    grid[shipY][shipX] = -(++shipCounter);
}

void displayGrid() {
    printf("   ");
    for (int j = 0; j < row; j++) printf(" %2d ", j);
    printf("\n  ");
    for (int j = 0; j < row; j++) printf("%s", BORDER);
    printf("--\n");

    for (int i = 0; i < col; i++) {
        printf("%2d %s", i, VERT);
        for (int j = 0; j < row; j++) {
            if (i == col / 2 && j == row / 2) printf("%s", CENTER);
            else if (grid[i][j] == 999) printf("%s", HIT);
            else if (grid[i][j] == 998) printf("%s", MISS);
            else if (grid[i][j] < 0) printf(" %02d ", -grid[i][j]);
            else printf("%s", EMPTY);
        }
        printf("%s\n", VERT);
    }
    printf("   ");
    for (int j = 0; j < row; j++) printf("%s", BORDER);
    printf("--\n");
}

void moveShips() {
    int newGrid[MAX_SIZE][MAX_SIZE];
    memset(newGrid, 0, sizeof(newGrid));

    for (int i = 0; i < col; i++) {
        for (int j = 0; j < row; j++) {
            if (grid[i][j] < 0) {
                int shipId = grid[i][j];
                int moved = 0;
                int directions[4] = {0, 1, 2, 3};
                shuffleArray(directions, 4);

                for (int d = 0; d < 4; d++) {
                    int newX = j, newY = i;
                    switch (directions[d]) {
                        case 0: newY = i - 1; break;
                        case 1: newY = i + 1; break;
                        case 2: newX = j - 1; break;
                        case 3: newX = j + 1; break;
                    }
                    if (newY >= 0 && newY < col && newX >= 0 && newX < row
                        && newGrid[newY][newX] == 0
                        && !(newY == col / 2 && newX == row / 2)) {
                        newGrid[newY][newX] = shipId;
                        moved = 1;
                        break;
                    }
                }
                if (!moved) newGrid[i][j] = shipId;
            }
        }
    }

    for (int i = 0; i < col; i++) {
        for (int j = 0; j < row; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

void fire(int x, int y) {
    grid[col/2][row/2] = 1000;
    if (grid[y][x] < 0) {
        printf("\nHit!\n");
        grid[y][x] = 999;
    } else if (grid[y][x] == 1000) {
        printf("Invalid target\n");
        ammo++;
    } else {
        printf("\nMiss\n");
        grid[y][x] = 998;
    }
    displayGrid();
    ammo--;
    printf("\nRemaining Ammo: %d\n", ammo);
}

int gameOver() {
    for (int i = 0; i < col; i++) {
        for (int j = 0; j < row; j++) {
            if (grid[i][j] < 0) return 0;
        }
    }
    return 1;
}

void runGame() {
    char errX[64], errY[64];
    snprintf(errX, sizeof(errX), "Invalid input. Please enter a number between 0 and %d", row-1);
    snprintf(errX, sizeof(errY), "Invalid input. Please enter a number between 0 and %d", col-1);

    int x = getValidInt("Enter x coordinate: ", 3, 0, row-1, errX);
    int y = getValidInt("Enter y coordinate: ", 3, 0, col-1, errY);

    moveShips();
    fire(x, y);
    turnCounter++;
}

int main() {
    srand((unsigned int)time(NULL));

    col = getValidInt("Enter column length: ", 1, 3, MAX_SIZE-1, "Invalid input. Please enter an odd number");
    row = getValidInt("Enter row length: ", 1, 3, MAX_SIZE-1, "Invalid input. Please enter an odd number");

    memset(grid, 0, sizeof(grid));

    int maxShips = (col * row) - 3;
    char shipsErr[128];
    snprintf(shipsErr, sizeof(shipsErr),
        "Invalid input. Please enter a number between 1 and %d", maxShips);
    int ships = getValidInt("Enter number of ships: ", 2, 1, maxShips, shipsErr);

   ammo = col * row;

    for (int i = 0; i < ships; i++) {
        spawnShip();
    }
    displayGrid();
    printf(" \n");

    while (ammo > 0 && !gameOver()) {
        runGame();
    }

    if (gameOver()) printf("You won! All ships destroyed.\nTotal turns: %d\n", turnCounter);
    else printf("Game Over! Ammo depleted.\nTotal turns: %d\n", turnCounter);

    return 0;
}