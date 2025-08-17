#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#include <string.h>

#define SZ 11

int main(void)

{

	char str1[SZ] = "Hello ";

	char str2[SZ] = "World!";

	strcat(str1, str2);

	printf("%s\n", str1);

	return 0;

}