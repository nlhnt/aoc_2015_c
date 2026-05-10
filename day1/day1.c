#include <stdio.h>
#include <stdlib.h>

static int current_store = 0;

void increment_store(void){
    current_store++;
}

void decrement_store(void){
    current_store--;
}

int get_current_store(void){
    return current_store;
}

static const char *input_file = "input.txt";

int main(){
    FILE *fp = fopen(input_file, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long countA = 0;
    long countB = 0;
    long basement_entry_positions[1024] = {0}; // To store positions of basement entries

    // Use a buffer for efficiency
    char buffer[1024];
    size_t bytesRead;

    // 2. Read the file in chunks
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), fp)) > 0){
        for (size_t i = 0; i < bytesRead; i++) {
            if (buffer[i] == '(') {
                countA++;
                increment_store();
            } else if (buffer[i] == ')') {
                countB++;
                decrement_store();
            }
            if (get_current_store() == -1) {
                // Store the position of the first entry to the basement
                if (basement_entry_positions[0] == 0) {
                    // Position is the total count of characters processed
                    basement_entry_positions[0] = countA + countB;
                }
            }
        }
    }

    // 3. Clean up and close the file
    fclose(fp);

    // 4. Output the results
    /*
    * for the given input, the expected results are:
    * Results:
    * Count of '(': 3640
    * Count of ')': 3360
    * Final store value: 280
    * Position of first basement entry: 1797

    */
    printf("Results:\n");
    printf("Count of '(': %ld\n", countA);
    printf("Count of ')': %ld\n", countB);
    printf("Final store value: %d\n", get_current_store());
    printf("Position of first basement entry: %ld\n", basement_entry_positions[0]);
    return EXIT_SUCCESS;
}
