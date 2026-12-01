#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NUM_LEN 3
#define MAX_NUM 999
#define BOTTOM_NUMS_LEN 3

struct bottom_num {
   int num;
   int count;
};

int main(void) {
   FILE *fp = fopen("input.txt", "r");
   char buff[NUM_LEN+2];

   int numCounts[MAX_NUM + 1];
   struct bottom_num bottomNums[BOTTOM_NUMS_LEN];

   // Initialise numCounts
   for (int i = 0; i < MAX_NUM + 1; i++) {
      numCounts[i] = 0;
   }

   // Initialise bottomNums
   for (int i = 0; i < BOTTOM_NUMS_LEN; i++) {
      bottomNums[i].num = 0;
      bottomNums[i].count = INT_MAX;
   }

   // Iterate over file
   while (fgets(buff, sizeof(buff), fp)) {
      int num = atoi(buff);
      if (num == 0) continue;

      numCounts[num]++;
   }

   // Iterate over results
   for (int num = 0; num < MAX_NUM + 1; num++) {
      if (numCounts[num] == 0) continue;

      int i = -1;
      while (i + 1 < BOTTOM_NUMS_LEN && numCounts[num] < bottomNums[i+1].count) {
         i++;
      }

      if (i != -1) {
         for (int j = 0; j < i; j++) {
            bottomNums[j].num = bottomNums[j+1].num;
            bottomNums[j].count = bottomNums[j+1].count;
         }

         bottomNums[i].num = num;
         bottomNums[i].count = numCounts[num];
      }
   }

   // Print least common nums
   int product = 1;

   printf("Least common:");
   for (int i = 0; i < BOTTOM_NUMS_LEN; i++) {
      printf(" %d", bottomNums[i].num);
      product *= bottomNums[i].num;
   }
   printf("\nProduct: %d\n", product);

   fclose(fp);

   return 0;
}
