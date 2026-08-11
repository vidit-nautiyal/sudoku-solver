#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <string.h>

#define N 9
#define UNDO_STACK_SIZE 100
#define MAX_NAME_LEN 50
#define MAX_ENTRIES 3

typedef struct {
    char name[MAX_NAME_LEN];
    int timeTaken;  // in seconds
    char date[20];
} ScoreEntry;

int grid[N][N];
int original[N][N];
int undoStack[UNDO_STACK_SIZE][N][N];
int redoStack[UNDO_STACK_SIZE][N][N];
int undoTop = -1;
int redoTop = -1;

char difficultyLevel[10] = "easy";

void copyGrid(int dest[N][N], int src[N][N]) {
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            dest[i][j] = src[i][j];
}

void pushUndo() {
    if (undoTop < UNDO_STACK_SIZE - 1) {
        undoTop++;
        copyGrid(undoStack[undoTop], grid);
    }
}

void pushRedo() {
    if (redoTop < UNDO_STACK_SIZE - 1) {
        redoTop++;
        copyGrid(redoStack[redoTop], grid);
    }
}

void undo() {
    if (undoTop >= 0) {
        pushRedo();
        copyGrid(grid, undoStack[undoTop]);
        undoTop--;
    }
}

void redo() {
    if (redoTop >= 0) {
        pushUndo();
        copyGrid(grid, redoStack[redoTop]);
        redoTop--;
    }
}

bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num || grid[x][col] == num)
            return false;

    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[startRow + i][startCol + j] == num)
                return false;

    return true;
}

bool solveSudoku(int grid[N][N]) {
    int row = -1, col = -1;
    bool empty = false;

    for (int i = 0; i < N && !empty; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                empty = true;
                break;
            }

    if (!empty)
        return true;

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid))
                return true;
            grid[row][col] = 0;
        }
    }

    return false;
}

bool checkForMistakes(int grid[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] != 0 && !isSafe(grid, i, j, grid[i][j]))
                return false;
    return true;
}

void highlightInvalidCells(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] != 0 && !isSafe(grid, i, j, grid[i][j])) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
                printf("%d ", grid[i][j]);
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
            } else {
                printf("%d ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

void provideHint(int grid[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (grid[i][j] == 0)
                for (int num = 1; num <= 9; num++)
                    if (isSafe(grid, i, j, num)) {
                        grid[i][j] = num;
                        printf("[Hint] Try placing %d at Row %d, Col %d\n", num, i + 1, j + 1);
                        return;
                    }
}

void saveToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("[X] Could not write to file.\n");
        return;
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            fprintf(file, "%d ", grid[i][j]);
        fprintf(file, "\n");
    }

    fclose(file);
    printf("[OK] Puzzle saved to %s\n", filename);
}

int loadFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("[X] Failed to open file: %s\n", filename);
        return 0;
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            fscanf(file, "%d", &grid[i][j]);

    fclose(file);
    return 1;
}

void selectDifficulty() {
    int choice;
    printf("\nChoose difficulty:\n");
    printf("1. Easy\n2. Medium\n3. Hard\n> ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: strcpy(difficultyLevel, "easy"); loadFromFile("easy.txt"); break;
        case 2: strcpy(difficultyLevel, "medium"); loadFromFile("medium.txt"); break;
        case 3: strcpy(difficultyLevel, "hard"); loadFromFile("hard.txt"); break;
        default:
            printf("Invalid choice. Exiting.\n");
            exit(1);
    }

    printf("[OK] Puzzle loaded successfully!\n");
}

void inputAndValidate(int grid[N][N]) {
    printf("Enter your Sudoku puzzle (use 0 for empty cells):\n");
    for (int i = 0; i < N; i++) {
        printf("Row %d (9 values): ", i + 1);
        for (int j = 0; j < N; j++)
            scanf("%d", &grid[i][j]);
    }
    highlightInvalidCells(grid);
}

void displayLeaderboard(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return;

    printf("\n--- Leaderboard (%s) ---\n", difficultyLevel);
    ScoreEntry entry;
    int rank = 1;
    while (fread(&entry, sizeof(ScoreEntry), 1, fp) == 1 && rank <= 3) {
        printf("%d. %s - %ds - %s\n", rank++, entry.name, entry.timeTaken, entry.date);
    }

    fclose(fp);
}

void updateLeaderboard(const char *filename, ScoreEntry newEntry) {
    ScoreEntry entries[MAX_ENTRIES];
    int count = 0;

    FILE *fp = fopen(filename, "rb");
    if (fp) {
        while (fread(&entries[count], sizeof(ScoreEntry), 1, fp) == 1 && count < MAX_ENTRIES)
            count++;
        fclose(fp);
    }

    entries[count++] = newEntry;

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (entries[j].timeTaken < entries[i].timeTaken) {
                ScoreEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }

    if (count > MAX_ENTRIES) count = MAX_ENTRIES;
    fp = fopen(filename, "wb");
    for (int i = 0; i < count; i++)
        fwrite(&entries[i], sizeof(ScoreEntry), 1, fp);
    fclose(fp);
}

int main() {
    
    
    
    
    

    printf("=== Sudoku Solver with Leaderboard ===\n");

    selectDifficulty();
    inputAndValidate(grid);

    if (!checkForMistakes(grid)) {
        printf("[!] Mistakes detected! Please fix them.\n");
        getch();
        
        return 1;
    }

    char hintChoice;
    printf("Would you like a hint? (y/n): ");
    scanf(" %c", &hintChoice);
    if (hintChoice == 'y' || hintChoice == 'Y') {
        provideHint(grid);
    }

    time_t start = time(NULL);

    if (solveSudoku(grid)) {
        time_t end = time(NULL);
        int timeTaken = (int)(end - start);

        printf("[OK] Puzzle Solved in %d seconds!\n", timeTaken);
        highlightInvalidCells(grid);

        char saveChoice;
        printf("Do you want to save this puzzle to a file? (y/n): ");
        scanf(" %c", &saveChoice);
        if (saveChoice == 'y' || saveChoice == 'Y') {
            saveToFile("output.txt");
        }

        char name[MAX_NAME_LEN];
        printf("Enter your name for leaderboard: ");
        printf("Enter your name: ");
        scanf("%s", name);

        

        ScoreEntry newEntry;
        strncpy(newEntry.name, name, MAX_NAME_LEN);
        newEntry.timeTaken = timeTaken;
        time_t now = time(NULL);
        strftime(newEntry.date, sizeof(newEntry.date), "%Y-%m-%d", localtime(&now));

        char leaderboardFile[50];
        sprintf(leaderboardFile, "leaderboard_%s.txt", difficultyLevel);
        updateLeaderboard(leaderboardFile, newEntry);
        displayLeaderboard(leaderboardFile);

    } else {
        printf("[X] No solution exists.\n");
    }

    
    getch();
    
    return 0;
} 