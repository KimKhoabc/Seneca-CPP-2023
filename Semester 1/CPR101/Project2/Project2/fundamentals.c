#define _CRT_SECURE_NO_WARNINGS 
#define BUFFER_SIZE  80 // Defines the size of the buffer as 80 characters
#define NUM_INPUT_SIZE 10 // Defines the size of the input numbers as 10 characters
#include "fundamentals.h" // Includes a header file named "fundamentals.h"

void fundamentals(void) {
	/* Version 1 - Input a string, search a position and give the letter to the user */
	printf("*** Start of Indexing Strings Demo ***\n");
	char buffer1[BUFFER_SIZE]; // Declares an array 'buffer1' of characters with a size of BUFFER_SIZE (80)
	char numInput[NUM_INPUT_SIZE]; // Declares an array 'numInput' of characters with a size of NUM_INPUT_SIZE (10)
	size_t position; // Declares a variable 'position' of type size_t
	do {
		printf("Type not empty string (q - to quit):\n"); // Asks the user to input a non-empty string or 'q' to quit
		fgets(buffer1, BUFFER_SIZE, stdin); // Reads a string from the keyboard into 'buffer1'
		buffer1[strlen(buffer1) - 1] = '\0'; // Removes the newline character at the end of the string input

		if (strcmp(buffer1, "q") != 0) { // Checks if the input string is not equal to "q"
			printf("Type the character position within the string:\n"); // Asks the user to input a character position
			fgets(numInput, NUM_INPUT_SIZE, stdin); // Reads a string from the standard input into 'numInput'
			numInput[strlen(numInput) - 1] = '\0';
			position = atoi(numInput); // Converts the input string to an integer and assigns it to 'position'
			if (position >= strlen(buffer1)) { // Checks if the entered position is greater than or equal to the length of the string
				position = strlen(buffer1) - 1; // Sets 'position' to the maximum available index in the string
				printf("Too big... Position reduced to max. available\n"); // Prints a message indicating that the position was reduced
			}
			printf("The character found at %d position is \'%c\'\n", // Prints the character at the specified position in the string
				(int)position, buffer1[position]);
		}
	} while (strcmp(buffer1, "q") != 0); // Continues the loop until the input string is "q"
	printf("*** End of Indexing Strings Demo ***\n\n");

	/* Version 2 */
	//>> insert here


	/* Version 3 */
	//>> insert here

}

int main() {
	fundamentals();
}
