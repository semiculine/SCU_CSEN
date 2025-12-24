// includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
	char animals[20];
	int times[2];
	struct node *next;
	struct node *prev;
} NODE;

//funcitons
int main(int, char**);
void insert(void);
void delete(void);
void showall(void);
void change(void);
void read_file(char *);
void save_file(char *);
void insert_tail(NODE *temp);

//External declarations for head and tail
extern NODE *head;
extern NODE *tail;
