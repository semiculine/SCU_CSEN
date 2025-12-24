// includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

typedef struct node
{
	char animals[20];
	int times[2];
	struct node *next;
	struct node *prev;
} NODE;

// list and file functions
int main(int, char**);
void insert(void);
void delete(void);
void showall(void);
void change(void);
void show_backwards(NODE *p);
void delete_all(NODE *p);
void read_file(char *);
void save_file(char *);
void insert_tail(NODE *temp);

//thread functions
void read_bin(char *);
void save_bin(char *);
void* auto_save(void *arg);

extern pthread_mutex_t lock;
extern pthread_t autosaver;

//External declarations for head and tail
extern NODE *head;
extern NODE *tail;
