// CSEN11, WINTER25
// LAB7, Tuesday Section
// Colin Esperanza

#include "lab7.h"

NODE *head = NULL;
NODE *tail = NULL;

int main(int argc, char *argv[])
{
	int option;
	
	// Check if user forgot to put name of file
	if(argc==1)
	{
		printf("\nError: Name of file is missing\n");
		return 1;
	}


	// Read filename into text file
	read_file(argv[1]);

	while(1)
	{
		// Loop menu and command acceptor
        	printf("\n----------------------------------------\n");
        	printf("         Zoo Feeding Schedule           \n");
        	printf("----------------------------------------\n");
        	printf("0. Quit                                 \n");
        	printf("1. Insert <animal> and <hour>:<minutes> \n");
        	printf("2. Delete <animal>                      \n");
        	printf("3. Show all animals in the list       	\n");
		printf("4. Change <hour>:<minutes> for <animal>	\n\n");
		
		printf("Enter option: ");
		scanf("%d", &option);

		switch(option)
		{
			case 0:
                                printf("\nExiting program...\n");
                                save_file(argv[1]);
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

