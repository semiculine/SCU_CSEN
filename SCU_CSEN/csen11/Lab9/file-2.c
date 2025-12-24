#include "lab9.h"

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

void* auto_save(void *arg)
{
	char *filename = (char*)arg;
	while(1)
	{
		sleep(15);
		pthread_mutex_lock(&lock);
		save_bin(filename);
		pthread_mutex_unlock(&lock);
	}
	return NULL;
}

void save_bin(char *filename)
{
	FILE *fp = fopen(filename, "wb");
	if(!fp)
	{
		printf("Error: Cannot open file\n");
		return;
	}
	NODE *p = head;
	while(p)
	{
		fwrite(p, sizeof(NODE), 1, fp);
		p = p->next;
	}
	fclose(fp);
	return;
}

void read_bin(char *filename)
{
	FILE *fp = fopen(filename, "rb");
	if(!fp)
	{
		printf("Error: Cannot open file \n");
		return;
	}

	NODE temp;
	while(fread(&temp, sizeof(NODE), 1, fp))
		printf("%s\t%d:%.02d\n", temp.animals, temp.times[0], temp.times[1]);
	fclose(fp);
}
