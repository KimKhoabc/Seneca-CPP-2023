/*/////////////////////////////////////////////////////////////////////////
						Assignment 1 - Milestone 3
Full Name  : Khoa Nguyen Kim
Student ID#: 104574231
Email      : kknguyen8@myseneca.ca
Section    : ZII

Authenticity Declaration:
I declare this submission is the result of my own work and has not been
shared with any other student or 3rd party content provider. This submitted
piece of work is entirely of my own creation.
/////////////////////////////////////////////////////////////////////////*/

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>

#include "core.h"

//////////////////////////////////////
// USER INTERFACE FUNCTIONS
//////////////////////////////////////

// Clear the standard input buffer
void clearInputBuffer(void)
{
    // Discard all remaining char's from the standard input buffer:
    while (getchar() != '\n')
    {
        ; // do nothing!
    }
}

// Wait for user to input the "enter" key to continue
void suspend(void)
{
    printf("<ENTER> to continue...");
    clearInputBuffer();
    putchar('\n');
}


//////////////////////////////////////
// USER INPUT FUNCTIONS
//////////////////////////////////////

int inputInt(void)
{
	char newLine = 'x';
	int value;
	while (1)
	{
		if (newLine == '\n')
		{
			return value;
		}
		else
		{
			scanf("%d%c", &value, &newLine);
			if (newLine == '\n')
			{
				;
			}
			else
			{
				clearInputBuffer();
				printf("Error! Input a whole number: ");
			}
		}
	}
}

int inputIntPositive(void)
{
	int value = -1;
	while (value < 1)
	{
		scanf("%d", &value);
		if (value < 1)
		{
			printf("ERROR! Value must be > 0: ");
		}
	}
	return value;
}

int inputIntRange(int lowerBound, int upperBound)
{
	int value;
	char newLine = 'x';
	int flag = 1;

	while (flag == 1)
	{
		scanf("%d%c", &value, &newLine);
		if (newLine == '\n')
		{
			if (value < lowerBound || value > upperBound)
			{
				printf("ERROR! Value must be between %d and %d inclusive: ", lowerBound, upperBound);
			}
			else flag = 0;
		}
		else
		{
			clearInputBuffer();
			printf("Error! Input a whole number: ");
		}
	}
	return value;
}

char inputCharOption(const char validChars[])
{
	int i, flag = 0;
	char input;
	do
	{
		scanf(" %c", &input);

		for (i = 0; validChars[i] != '\0'; i++)
		{
			if (input == validChars[i])
			{
				flag++;
			}
		}
		if (flag == 0)
		{
			printf("ERROR: Character must be one of [%s]: ", validChars);
		}
	} while (flag == 0);
	clearInputBuffer();
	return input;
}

void inputCString(char* string, int minLength, int maxLength)
{
	char input[100];

	do
	{
		scanf(" %99[^\n]", input);
		int count = strlen(input);

		if ((minLength == maxLength && count != maxLength) || (count < minLength || count > maxLength))
		{
			if (minLength == maxLength)
				printf("Invalid 10-digit number! Number: ");

			else if (count > maxLength)
				printf("ERROR: String length must be no more than %d chars: ", maxLength);

			else
				printf("ERROR: String length must be between %d and %d chars: ", minLength, maxLength);

			clearInputBuffer();
		}
		else
			strcpy(string, input);

	} while (strlen(input) < minLength || strlen(input) > maxLength);
}

void displayFormattedPhone(const char* phone)
{
	int length = 10;
	int flag = 0;
	int i;

	if (phone == NULL)
	{
		printf("(___)___-____");
	}
	else
	{
		int count = strlen(phone);

		if (count != length)
		{
			printf("(___)___-____");
		}
		else
		{
			for (i = 0; i < length; i++)
			{
				if (phone[i] < '0' || phone[i] > '9')
				{
					flag = 1;
				}
			}

			if (flag != 0)
			{
				printf("(___)___-____");
			}
			else
			{
				printf("(%c%c%c)%c%c%c-%c%c%c%c",
					phone[0], phone[1], phone[2],
					phone[3], phone[4], phone[5],
					phone[6], phone[7], phone[8], phone[9]);
			}
		}
	}
}


//////////////////////////////////////
// UTILITY FUNCTIONS
//////////////////////////////////////

