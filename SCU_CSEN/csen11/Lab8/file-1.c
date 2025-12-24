#include "lab8.h"

void read_file(char *filename)
{
	FILE *fp;
	NODE *temp;
	NODE local;

	fp = fopen(filename, "r");
	
	if(fp == NULL)
	{
		printf("Note: File contents empty\n");
		return;
	}
	
	while(fscanf(fp, "%s %d:%d", local.animals, &local.times[0], &local.times[1])!=EOF)
	{
		//Allocate memory for new node in list
		temp = (NODE *)malloc(sizeof(NODE));
		if(temp==NULL)
		{
			printf("Error: malloc");
			fclose(fp);
			return;
		}
	
		// Copy data into new node
		strcpy(temp->animals, local.animals);
		temp->times[0] = local.times[0];
		temp->times[1] = local.times[1];
		// Insert into linked list regardless of where new node is
		temp->next = temp->prev = NULL;
		insert_tail(temp);
	}
	fclose(fp);
	return;
}

void save_file(char *filename)
{
	FILE *fp;
	fp = fopen(filename, "w");
	
	if(fp == NULL)
	{
		return;
	}
	
	NODE *p;
	p = head;
	while(p != NULL)
	{
		fprintf(fp, "%s %d:%.02d\n", p->animals, p->times[0], p->times[1]);
		p = p->next;
	}
	fclose(fp);
	return;
}

void insert_tail(NODE *temp)
{
	// If list is empty
	if(head==NULL)
		head = tail = temp;
	else
	{
		//Traverse list to find tail and append after it
		NODE* p;
		p = head;
		while(p->next != NULL)
		{
			p = p->next;
		}
		p->next = temp;
	}
	return;
}

