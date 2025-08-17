// MANIPULATING SOURCE
#define _CRT_SECURE_NO_WARNINGS
#define BUFFER_SIZE 80
#include "manipulating.h"   //Include: <stdio.h>, <string.h> and the void manipulating(void)

void manipulating() {
/* Version 1: to concatenate strings */
    printf("*** Start of Concatenating Strings Demo ***\n"); // Prints a message to indicate the start of the demo
    char string1[BUFFER_SIZE]; // Declares a character array to hold the first string
    char string2[BUFFER_SIZE]; // Declares a character array to hold the second string
    do {
        printf("Type the 1st string (q - to quit):\n"); // Prompts user to input the first string
        fgets(string1, BUFFER_SIZE, stdin); // Reads the first string from the standard input
        string1[strlen(string1) - 1] = '\0'; // Removes the newline character from the input
        if ((strcmp(string1, "q") != 0)) { // Checks if the input string is not 'q' to continue
            printf("Type the 2nd string:\n"); // Prompts user to input the second string
            fgets(string2, BUFFER_SIZE, stdin); // Reads the second string from the standard input
            string2[strlen(string2) - 1] = '\0'; // Removes the newline character from the input
            strcat(string1, string2); // Concatenates the second string onto the end of the first string
            printf("Concatenated string is \'%s\'\n", string1); // Prints the concatenated string
        }
    } while (strcmp(string1, "q") != 0); // Continues the loop until the input string is 'q'
    printf("*** End of Concatenating Strings Demo ***\n\n"); // Prints a message to indicate the end of the demo

/* Version 2 */
//>> insert here
    // Display a message indicating the start of the Concatenating Strings Demo
printf("*** Start of Comparing Strings Demo ***\n");

//declaring a variable 'compare1' of type char which has size of BUFFER_SIZE
char compare1 [BUFFER_SIZE]; 
//declaring a variable 'compare2' of type char which has size of BUFFER_SIZE
char compare2 [BUFFER_SIZE];
//declare variable 'result' of int type to store the result of string comparison
int result;
// start a do-while loop to continuously get user input and compare strings
do {
    // Prompt the user to input the first string or 'q' to quit
    printf ("Type the 1st string to compare (q - to quit): \n");
   // Get the user input for the first string and store it in compare1 
    fgets (compare1, BUFFER_SIZE, stdin);
    // Remove the newline character at the end of compare1 
    compare1[strlen (compare1) - 1] = '\0';
    // Check if the user input is not 'q' to quit
    if (strcmp (compare1,"q") != 0) {
        // Prompt the user to input the second string 
        printf ("Type the 2nd string to compare: \n");
        // Get the user input for the first string and store it in compare2 
        fgets (compare2, BUFFER_SIZE, stdin);
        // Remove the newline character at the end of compare2
        compare2 [strlen (compare2) - 1] = '\0';
        // Compares strings 'compare1' and 'compare2' and store the result
        result = strcmp (compare1, compare2) ;
        //conditions to check if result is less than 0
        if (result < 0) 
            // Display a message indicating compare1 string is less than compare2 string
            printf ("\'%s\'string is less than \'%s\'\n", compare1, compare2);
        //conditions to check if result is equal to 0,
        else if (result == 0)
            // Display a message indicating compare1 string is equal to compare2 string
            printf("\'%s\' string is equal to \'s\'\n", compare1, compare2);
        // If neither of the above conditions is true
        else
            // Display a message indicating compare1 string is greater than compare2 string
            printf("\'%s\'string is greater than \'%s\'\n", compare1, compare2);
        }    
} while (strcmp (compare1,"q") != 0) ;// continue the loop until the user inputs 'q'

// Display a message indicating the end of the Concatenating Strings Demo
printf("*** End of Comparing strings Demo ***\n\n");

/* Version 3 */
//V3
// Display a message indicating the start of the Concatenating Strings Demo
printf("*** Start of Searching Strings Demo ***\n");
//declaring a variable 'haystack' of type char which has size of BUFFER_SIZE
char haystack[BUFFER_SIZE];
//declaring a variable 'needle' of type char which has size of BUFFER_SIZE
char needle[BUFFER_SIZE];
// Pointer to store the occurrence of the substring in the haystack
char* occurrence = NULL;

// loop to repeatedly prompt the user for input until 'q' is entered
do {
    // Prompt the user to input string or 'q' to quit
    printf("Type the string (q - to quit):\n");
    // Get the user input for the  string and store it in haystack
    fgets(haystack, BUFFER_SIZE, stdin);
    // Remove the newline character at the end of haystack
    haystack[strlen(haystack) - 1] = '\0';
    // Check if the entered string is not 'q'
    if (strcmp(haystack, "q") != 0) {
        // Prompt the user to input a substring
        printf("Type the substring: \n");
        // Get the user input for the  string and store it in needle
        fgets(needle, BUFFER_SIZE, stdin);
        // Remove the newline character at the end of needle
        needle[strlen(needle) - 1] = '\0';
        // Search for the occurrence of the substring in the input string
        occurrence = strstr(haystack, needle);
        // Check if the substring is found in the input string
        if (occurrence)
            // Display a message indicating the substring 'needle' and its position in the main string 'haystack'
            printf("\'%s\' found at %d position\n", needle, (int)(occurrence - haystack));
        else
            // Display a message indicating the substring 'needle' was not found
            printf("Not found\n");
    }
} while (strcmp(haystack, "q") != 0); // continue looping until 'q' is enetered

// Display a message indicating the end of the Concatenating Strings Demo
printf("*** End of Searching Strings Demo ***\n\n");
}

int main()
{
	manipulating();
	return 0;
}