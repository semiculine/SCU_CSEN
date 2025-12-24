// CSEN11, WINTER25
// LAB2, Tuesday Section
// Colin Esperanza

#include <stdio.h>
#include <string.h>

#define MAX_ANIMALS 10
#define MAX_TIMES 10
#define INFO struct info

typedef union
{
	int coordinates[2];
	char place[10];

}EXTRA_INFO;

struct info
{
	char animals[20];
	int times[2];
	int location; // zero - cage coordinates; one - place
	EXTRA_INFO extra;
};

INFO schedule[MAX_ANIMALS];
int cnt = 0;

void insert(void);
void delete(void);
void showall(void);
void change(void);

int main(void)
{
	int option;
	
	while(1)
	{
		// Loop menu and command acceptor
        	printf("\n----------------------------------------\n");
        	printf("         Zoo Feeding Schedule           \n");
        	printf("----------------------------------------\n");
        	printf("0. Quit                                 \n");
        	printf("1. Insert <animal> and <hour>:<minutes><0 or 1><cage coordinates or place>\n");
        	printf("2. Delete <animal>                      \n");
        	printf("3. Show all animals in the list       	\n");
		printf("4. Change <hour>:<minutes> for <animal>	\n\n");
		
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

			case 4:
				change();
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
                        if(strcmp(schedule[i].animals,animal_name)==0)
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
			if(hour<schedule[i].times[0]||(hour==schedule[i].times[0]&&schedule[i].times[1]))
				break;
			pos++;
		}
		
		//Move entries down to open a space for found position
		for(i=cnt;i>pos;i--)
		{
			schedule[i].times[0]=schedule[i-1].times[0];
			schedule[i].times[1]=schedule[i-1].times[1];
			strcpy(schedule[i].animals, schedule[i-1].animals);
			
			schedule[i].location=schedule[i-1].location;
			if(schedule[i].location==0)
                        	schedule[i].extra.coordinates[0]=schedule[i-1].extra.coordinates[1];
                        else
                        	strcpy(schedule[i].extra.place, schedule[i-1].extra.place);

		}

		printf("Enter <0 or 1>: ");
		scanf("%d", &schedule[pos].location);
		
		if(schedule[pos].location==0)
		{
			printf("Enter cage coordinate: ");
			scanf("%d,%d", &schedule[pos].extra.coordinates[0], &schedule[pos].extra.coordinates[1]);
		}
		else
		{
			printf("Enter place: ");
			scanf("%s", schedule[pos].extra.place);
		}

		//Insert new user-input entries into found position
		schedule[pos].times[0]=hour;
		schedule[pos].times[1]=minute;
		strcpy(schedule[pos].animals, animal_name);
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
			if(strcmp(schedule[i].animals, delete_animal)==0)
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
				schedule[i].times[0]=schedule[i+1].times[0];
				schedule[i].times[1]=schedule[i+1].times[1];
				strcpy(schedule[i].animals, schedule[i+1].animals);
				schedule[i].location=schedule[i+1].location;
				if(schedule[i].location==0)
                                	schedule[i].extra.coordinates[0]=schedule[i+1].extra.coordinates[1];
                                else
                              		strcpy(schedule[i].extra.place, schedule[i+1].extra.place);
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
	INFO *p;
	p = schedule;

	if(cnt>0)
	{
		printf("\nAnimal - Feeding Time\n");
		printf("-------------------\n");	
	
		for(i=0;i<cnt;i++,p++)
		{
			printf("%s\t%d:%02d ", p->animals, p->times[0], p->times[1]);

			if(p->location==0)
				printf("cage: %d,%d\n", p->extra.coordinates[0], p->extra.coordinates[1]);
			else
				printf("%s\n", p->extra.place);
		}	
	}
	else
		printf("\nError: Empty list.\n");
	return;
}

void change(void)
{
	char search_animal[20];
	int shift;
	int pos = -1;
	int i, new_hr, new_min;

	if(cnt>0)
	{
		printf("Enter animal: ");
        	scanf("%s", search_animal);

		// Extract entry
		for(i=0;i<cnt;i++)
		{
			if(strcmp(schedule[i].animals,search_animal)==0)
			{
				printf("Enter new feeding time <hour>:<minute>: ");
				scanf("%d:%d", &new_hr, &new_min);
				pos = i;

				//Starting from found position
				//Move entries up to delete animal and time
				for(i=pos;i<cnt;i++)
				{
					schedule[i].times[0]=schedule[i+1].times[0];
					schedule[i].times[1]=schedule[i+1].times[1];
                                	strcpy(schedule[i].animals, schedule[i+1].animals);
					schedule[i].location=schedule[i+1].location;
					if(schedule[i].location==0)
					{
						schedule[i].extra.coordinates[0]=schedule[i+1].extra.coordinates[0];
						schedule[i].extra.coordinates[1]=schedule[i+1].extra.coordinates[1];
					}
					else
						strcpy(schedule[i].extra.place, schedule[i+1].extra.place);
						
				}
				cnt--;
			}
		}

		if(pos==-1)
		{
			printf("\nError: '%s' not found.\n", search_animal);
			return;
		}
		else
		{
			// Restart position to reinsert entry
			pos = 0;

			for(i=0;i<cnt;i++)
                	{
                        	/*Increment position until hour and/or minute is later
				(numerically greater) than an entry in the array
				*/
				if(new_hr<schedule[i].times[0]||(new_hr==schedule[i].times[0]&&new_min<schedule[i].times[1]))

					break;

				pos++;
			}

			//Move entries down to open a space for found position
			for(i=cnt;i>pos;i--)
			{
				schedule[i].times[0]=schedule[i-1].times[0];
				schedule[i].times[1]=schedule[i-1].times[1];
				strcpy(schedule[i].animals,schedule[i-1].animals);
				schedule[i].location=schedule[i-1].location;
				if(schedule[i].location==0)
				{
                                	schedule[i].extra.coordinates[0]=schedule[i-1].extra.coordinates[0];
					schedule[i].extra.coordinates[1]=schedule[i-1].extra.coordinates[1];
				}
                                else
                                	strcpy(schedule[i].extra.place, schedule[i-1].extra.place);
			}

			printf("Enter <0 or 1>: ");
                	scanf("%d", &schedule[pos].location);
                	
			if(schedule[pos].location==0)
                	{
                        	printf("Enter cage coordinate: ");
                        	scanf("%d,%d", &schedule[pos].extra.coordinates[0], &schedule[pos].extra.coordinates[1]);
                	}
                	else
                	{
                        	printf("Enter place: ");
                        	scanf("%s", schedule[pos].extra.place);
                	}

			//Insert new user-input entry into found position
			schedule[pos].times[0]=new_hr;
			schedule[pos].times[1]=new_min;
			strcpy(schedule[pos].animals,search_animal);
			cnt++;
		}
	}
	              
	else
	
		printf("\nError: Empty List.\n");

	return;
}





