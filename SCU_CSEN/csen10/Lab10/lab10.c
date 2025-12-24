/* 
Colin Esperanza
Hayang Kim
CSEN Lab 515pm-800pm
Lab10
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

void checkCapitalize(char *);
void checkSpace(char *);
void checkPunctuation(char *);

int main(void)
{
	char str[200];

	while(1)
	{
		printf("\n");
		printf("Enter a sentence (up to 200 characters) or type “exit” to quit): ");
                scanf(" %[^\n]", str);
		printf("\n");

		if(strcmp (str, "exit") == 0)
		{
			printf("Exiting program...\n");
			break;
		}
	
		checkCapitalize(str);
                checkSpace(str);
		checkPunctuation(str);

	}	
	return 0;
}

void checkCapitalize(char *p)
{	
	while(*p != '\0')
	{
		if(isalpha(*p))
		{
			if(!isupper(*p))
			{
				printf("Capitalization Error: Sentence must being with a capital letter \n");
				return;
			}
			break;
		}
		p++;
	}
}

void checkSpace(char *p)
{
	while(*p != '\0')
	{
		if(isspace(*p))
		{
			if(isspace(*(p+1)))
			{

				printf("Spacing Error: Consecutive spaces found \n");
				return;
			}
		}
		p++;
	}
}

void checkPunctuation(char *p)
{	 
	while(*p != '\0')
	{
		p++;
	}
	p--;

	if(*p != '.')
	{
		if(*p != '?')
		{
			if(*p != '!')
			{
				printf("Punctuation Error: Missing punctuation mark \n");
				return;
			}
		}
	}
}
