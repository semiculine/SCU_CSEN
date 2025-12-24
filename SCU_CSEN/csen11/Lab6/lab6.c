// CSEN11, WINTER25
// LAB6, Tuesday Section
// Colin Esperanza

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define NODE struct node

struct node
{
	char animals[20];
	int times[2];
	NODE *next;
	NODE *prev;
};

NODE *head = NULL;
NODE *tail = NULL;

void insert(void);
void delete(void);
void showall(void);
void change(void);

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
-------------------
Gorilla	2:00
Snake	4:00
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
	int hour, min;
	char enter_animal[20];

	NODE *temp, *p;
	temp = (NODE *)malloc(sizeof(NODE));

	if(temp == NULL)
	{
		printf("Error: malloc");
		return;
	}

	//Read scanf values: <animal> <hour>:<min>
	printf("Enter animal: ");
	scanf("%s", enter_animal);

	p = head;
	while(p != NULL)
	{
		if(strcmp(enter_animal,p->animals)==0)
		{
			printf("\nError: duplicate animal\n");
			return;
		}
		p = p->next;
	}
	
	printf("Enter feeding time: ");
	scanf("%d:%d", &hour, &min);

	strcpy(temp->animals, enter_animal);
	temp->times[0]=hour;
	temp->times[1]=min;

	//first case: empty list
	if(head==NULL)
	{
		temp->next=NULL;
		temp->prev=NULL;
		head=tail=temp;
	}
	//second case: list not empty --> find right spot
	else
	{
		p = head;
		//traverse list 
		while(p != NULL)
		{
			if(p->times[0]>hour||p->times[0]==hour && p->times[1]>min)
				break;
			p = p->next;
		}
		// insert first 
		if(p==head)
		{
			temp->next=p;
			temp->prev=NULL;
			p->prev=temp;
			head=temp;
		}
		// insert last
		else if(p==NULL)
		{
			temp->next=NULL;
			temp->prev=tail;
			tail->next=temp;
			tail=temp;
		}
		// insert middle
		else
		{
			temp->next=p;
			temp->prev=p->prev;
			p->prev=temp;
			temp->prev->next=temp;
		}
	}
	return;
	
}

void delete()
{
	NODE *p;
	char delete_animal[20];

	printf("Delete animal: ");
	scanf("%s", delete_animal);

	//first case: if list empty
	if(head==NULL)
	{
		printf("\nError: Empty list\n");
		return;
	}
	
	p = head;

	//second case: if list not empty
	while(p != NULL)
	{
		if(strcmp(delete_animal,p->animals)==0)
			break;
		p=p->next;
	}	

	//case: not found
	if(p==NULL)
	{
		printf("\nError: '%s' not found\n", delete_animal);
		return;
	}
	
	//case: found
	//first
	if(p==head)
	{
		head=head->next;
		if(head != NULL)
			head->prev=NULL;
		// Indicate list is empty
		else
			tail = NULL; 
	}
	//last
	else if(p==tail)
	{
		tail=tail->prev;
		tail->next=NULL;
	}
	//middle
	else
	{
		p->prev->next=p->next;
		p->next->prev=p->prev;
	}
	free(p);
	printf("\n'%s' succesfully deleted\n", delete_animal);
	return;
}

void showall(void)
{
	NODE *p;
	
	if(head==NULL)
	{
		printf("\nError: Empty list\n");
		return;
	}
	p = head;

	printf("\nAnimal - Feeding Time\n");
	printf("-------------------\n");	
	
	while(p != NULL)
	{
		printf("%s\t%d:%.02d\n", p->animals, p->times[0], p->times[1]);
		p = p->next;	
	}	
	return;
}

void change(void)
{
	char search_animal[20];
	int new_hr, new_min;
	NODE *temp,*p;
	temp = (NODE *)malloc(sizeof(NODE));

	if(temp==NULL)
        {
                printf("\nError: malloc\n");
                return;
        }
	
	if(head==NULL)
	{
		printf("\nError: Empty List\n");
		return;
	}

	printf("Enter animal: ");
	scanf("%s", search_animal);
	
	//traverse list to search
	p = head;
	while(p != NULL)
	{
		// search found
		if(strcmp(search_animal,p->animals)==0)
		{		
			//Update pointers before freeing p
			if(p->prev != NULL)
				p->prev->next=p->next;
			else
				head=p->next;

			if(p->next != NULL)
				p->next->prev=p->prev;
			else
				tail=p->prev;
			free(p);
			break;
		}
		p = p->next;
	}

	// search not found
        if(p==NULL)
        {
                printf("\nError: '%s' not found\n", search_animal);
                return;
        }

	//extract content to temp node
	printf("Change feeding time: ");
        scanf("%d:%d", &new_hr, &new_min);

	strcpy(temp->animals,search_animal);
	temp->times[0]=new_hr;
	temp->times[1]=new_min;
	
	//traverse list again to sort/re-insert temp node
	//first case: empty list
	if(head==NULL)
        {
                temp->next=NULL;
                temp->prev=NULL;
                head=tail=temp;
        }
        //second case: list not empty --> find right spot
        else
        {
		p = head;
		while(p != NULL)
		{
			if(p->times[0]>new_hr||p->times[0]==new_hr && p->times[1]>new_min)
				break;
			p = p->next;
		}
		// insert first
		if(p==head)
		{
			temp->next=p;
			temp->prev=NULL;
			p->prev=temp;
			head=temp;
		}
		// insert last
		else if(p==NULL)
		{
			temp->next=NULL;
			temp->prev=tail;
			tail->next=temp;
			tail=temp;
		}
		// insert middle
		else
		{
			temp->next=p;
			temp->prev=p->prev;
			p->prev=temp;
			temp->prev->next=temp;	
		}
	}        
	return;
}
	
