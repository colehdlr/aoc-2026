#include <stdio.h>

#define GRID_SIZE 141

int getNumSquaresAt(char grid[GRID_SIZE][GRID_SIZE + 2], int startX, int startY) {
   int numSquares = 0;
   int horizontals[GRID_SIZE] = {0};
   int tip = 0;

   for (int x = startX + 1; x < GRID_SIZE; x++) {
      if (grid[startY][x] ==  '#') {
         horizontals[tip] = x;
         tip++;
      }
   }

   for (int y = startY + 1; y < GRID_SIZE; y++) {
      if (grid[y][startX] ==  '#') {
         for (int i = 0; i < tip; i++) {
            if (grid[y][horizontals[i]] == '#'
                  && y - startY == horizontals[i] - startX) numSquares++;
         }
      }
   }

   return numSquares;
}

int main(void) {
   FILE *fp = fopen("input.txt", "r");
   char grid[GRID_SIZE][GRID_SIZE + 2];
   int numSquares = 0;

   // Save grid to file
   for (int i = 0; i < GRID_SIZE; i++) {
      fgets(grid[i], sizeof(grid), fp);
   }

   // Compute squares
   for (int y = 0; y < GRID_SIZE; y++) {
      for (int x = 0; x < GRID_SIZE; x++) {
         if (grid[y][x] == '#') {
            numSquares += getNumSquaresAt(grid, x, y);
         }
      }
   }

   printf("%d", numSquares);
   fclose(fp);

   return 0;
}
