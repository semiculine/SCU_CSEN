// file name: count.c
// author: Colin Esperanza
// date: 4/1/2025
// program description: Reads words from a text file where name is given in the first and only command-line argument.
// The program displays the total number of words in the file (a sequence of non-white space characters)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 30

int main(int argc, char *argv[])
{
	FILE *fp;
	char word[MAX_WORD_LENGTH];
	int count = 0;

	// check if user forgot file name
	if(argc == 1)
	{
		printf("Error: Name of file name is missing\n");
		return 1;
	}

	// read filename into text file
	fp = fopen(argv[1], "r");

	// returns if file is empty
	if(fp == NULL)
		return 0;

	// traverse through text file and count strings
	while(fscanf(fp, "%s", word) == 1)
		count++;
	
	printf("\nThere are %d words in %s.\n\n", count, argv[1]);
	fclose(fp);
	
	return 0;
}
