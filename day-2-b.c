#include <stdio.h>
#include <stdlib.h>

#define COLOURS_LENGTH 6
   
char colours[COLOURS_LENGTH] = "roygbv";
int counts[COLOURS_LENGTH] = {0};

int getIndex(char colour) {
   for (int i = 0; i < COLOURS_LENGTH; i++) {
      if (colour == colours[i]) return i;
   }
   return -1;
}

int main(void) {
   FILE *fp = fopen("input.txt", "r");
   char ch;

   while ((ch = fgetc(fp)) != EOF) {
      int index = getIndex(ch);

      if (index == -1) continue;
      
      counts[index]++;
   }

   fclose(fp);

   // Clear file
   fp = fopen("input.txt", "w");
   fclose(fp);
   
   // Add sorted
   fp = fopen("input.txt", "a");

   for (int i = 0; i > -COLOURS_LENGTH; i--) {
      int colourIndex = i;
      if (i < 0) colourIndex += 6;
         
      for (int j = 0; j < counts[colourIndex]; j++) {
         fprintf(fp, "%c", colours[colourIndex]);
      }
   }

   fclose(fp);

   return 0;
}
