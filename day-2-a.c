#include <stdio.h>
#include <stdlib.h>

#define COLOURS_LENGTH 6
   
char colours[COLOURS_LENGTH] = "roygbv";

int getIndex(char colour) {
   for (int i = 0; i < COLOURS_LENGTH; i++) {
      if (colour == colours[i]) return i;
   }
   return -1;
}

int main(void) {
   FILE *fp = fopen("input.txt", "r");
   char ch;
   int total = 0;
   int prevIndex = 0; // Robot starts at red

   while ((ch = fgetc(fp)) != EOF) {
      int index = getIndex(ch);

      if (index == -1) continue;
      
      if (index <= prevIndex) {
         total += 6;
      }

      total += index - prevIndex;
      prevIndex = index;
   }

   printf("Total distance: %d", total);

   fclose(fp);

   return 0;
}

