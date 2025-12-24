#include "lab8.h"

void insert(void)
{
        NODE *temp, *p;
        temp = (NODE *)malloc(sizeof(NODE));
	if(temp == NULL)
	{
		printf("\nError: malloc\n");
		return;
	}

	p = head;
	char enter_animal[20];
	int hour, min;

	printf("Enter animal and feeding time: ");
	scanf("%s %d:%d", enter_animal, &hour, &min);

	while(p != NULL)
	{
		if(strcmp(enter_animal, p->animals)==0)
		{
			printf("\nError: Repeat animal\n");
			return;
		}
		p = p->next;
	}
	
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

void delete_all(NODE *p)
{
	if(p == NULL)
		return;
	delete_all(p->next);
	free(p);
	return;
}

void show_backwards(NODE *p)
{
	if(p == NULL)
		return;
	show_backwards(p->next);
	printf("%s\t%d:%.02d\n", p->animals, p->times[0], p->times[1]);
	return;
}
