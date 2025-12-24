// CSEN11, WINTER25
// LAB2, Tuesday Section
// Colin Esperanza

#include <stdio.h>
#include <string.h>

#define MAX_ANIMALS 10
#define MAX_TIMES 10

char animals[MAX_ANIMALS][20];
int times[MAX_TIMES][2];
int cnt = 0;

void insert(void);
void delete(void);
void showall(void);

int main(void)
{
	int option;
	int i;

	while(1)
	{
		// Loop menu and command acceptor
        	printf("\n----------------------------------------\n");
        	printf("         Zoo Feeding Schedule           \n");
        	printf("----------------------------------------\n");
        	printf("0. Quit                                 \n");
        	printf("1. Insert <animal> and <hour>:<minutes> \n");
        	printf("2. Delete <animal>                      \n");
        	printf("3. Show all animals in the list       \n\n");
		
		printf("Enter option: ");
		scanf("%d", &option);

		switch(option)
		{
			case 0:
                                printf("\nExiting program...\n");
                                return 0;

			case 1: 
				insert();
				break;

			case 2:
				delete();
				break;

			case 3:
				showall();
				break;

			default:
				printf("\nInvalid input. Try again.\n");
		}
	}

	return 0;
}

void insert(void)
{
	int i = 0;
	int pos = 0;
	int hour, minute;
	char animal_name[20];

	//Display error if list is full
	if(cnt==MAX_ANIMALS)
		printf("Max animals and times reached.\n");
	else
	{
		printf("Enter animal: ");
		scanf("%s", animal_name);
		
		//Traverse string array to find if user-input and entry are identical
		for(i=0;i<cnt;i++)
                {
                        if(strcmp(animals[i],animal_name)==0)
                        {
                                printf("\nError: Repeat animal - '%s'\n", animal_name);
                                return;
                        }
                }

		printf("Enter feeding time <hour>:<minute>: ");
		scanf("%d:%d", &hour, &minute);

		//Traverse integer array
		for(i=0;i<cnt;i++)
		{
			/*Increment position until hour and/or minute is later 
			(numerically greater) than an entry in the array
		      	*/
			if(hour<times[i][0]||(hour==times[i][0] && minute<times[i][1]))
			{
				break;
			}	
			pos++;
		}
		
		//Move entries down to open a space for found position
		for(i=cnt;i>pos;i--)
		{
			times[i][0]=times[i-1][0];
			times[i][1]=times[i-1][1];
			strcpy(animals[i],animals[i-1]);
		}

		//Insert new user-input entries into found position
		times[pos][0]=hour;
		times[pos][1]=minute;
		strcpy(animals[pos],animal_name);
		//Increment number of animals in list
		cnt++;
		
	}			
	return;
}

void delete(void)
{
	int i;
	//Position value if match is not found
	int pos = -1;
	char delete_animal[20];

	if(cnt>0)
	{
		printf("\nDelete animal: \n");
		scanf("%s", delete_animal);
		
		//Traverse string array to find position 
		//where an entry and user-input are identical 
		for(i=0;i<cnt;i++)
		{
			if(strcmp(animals[i],delete_animal)==0)
			{
				pos = i;
				break;
			}
		}
	
		if(pos !=-1)
		{
			//Starting from found position
			//Move entries up to close the space
			for(i=pos;i<cnt;i++)
			{
				times[i][0]=times[i+1][0];
				times[i][1]=times[i+1][1];
				strcpy(animals[i],animals[i+1]);
			}
			//Decrement number of animals in list
			cnt--;
		}
		else
			printf("\nError: '%s' not found.\n", delete_animal);
	}

	else
		printf("\nError: Empty list.\n");

	return;
}

void showall(void)
{
	int i;

	if(cnt>0)
	{
		printf("\nAnimal - Feeding Time\n");
		printf("-------------------\n");	
	
		for(i=0;i<cnt;i++)	
		{
			printf("%s\t%d:%02d\n", animals[i],times[i][0],times[i][1]);
		}
	}
	else
	{
		printf("\nError: Empty list.\n");
	}
	return;
}

