// CSEN11, WINTER25
// LAB7, Tuesday Section
// Colin Esperanza

#include "lab9.h"

NODE *head = NULL;
NODE *tail = NULL;
pthread_mutex_t lock;
pthread_t autosaver;

int main(int argc, char *argv[])
{
	int option;
	
	// Check if user forgot to put name of file
	if(argc<3)
	{
		printf("\nError: Names of file is missing\n");
		return 1;
	}

	pthread_mutex_init(&lock, NULL);
	pthread_create(&autosaver, NULL, auto_save, argv[2]);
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
		printf("4. Change <hour>:<minutes> for <animal>	\n");
		printf("5. Show all animals in the list backwards \n");
		printf("6. Show contents of binary file         \n\n");

		printf("Enter option: ");
		scanf("%d", &option);

		switch(option)
		{
			case 0:
                                printf("\nExiting program...\n");
				//Cancel the thread
				pthread_cancel(autosaver);
				pthread_mutex_destroy(&lock);
				save_file(argv[1]);
				// Delete all nodes recursively
				delete_all(head);
				head = NULL;
				if(head == NULL)
					printf("All nodes successfully deleted \n");
				else
					printf("Error: not all nodes deleted \n");
				return 0;

			case 1:
				pthread_mutex_lock(&lock);
				insert();
				pthread_mutex_unlock(&lock);
				break;

			case 2:
				pthread_mutex_lock(&lock);
				delete();
				pthread_mutex_unlock(&lock);
				break;

			case 3:
				showall();
				break;

			case 4:
				pthread_mutex_lock(&lock);
				change();
				pthread_mutex_unlock(&lock);
				break;

			case 5:
				printf("----------------------------------\n");
				printf("       Animal Feedings Times      \n");
				printf("----------------------------------\n\n");
				show_backwards(head);
				break;

			case 6:
				pthread_mutex_lock(&lock);
				printf("----------------------------------\n");
                                printf("       Animal Feedings Times      \n");
                                printf("----------------------------------\n\n");
				read_bin(argv[2]);
				pthread_mutex_unlock(&lock);
				break;

			default:
				printf("\nInvalid input. Try again.\n");
		}
	}
	return 0;
}

