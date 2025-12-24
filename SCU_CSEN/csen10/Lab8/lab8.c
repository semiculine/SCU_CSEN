// Colin Esperanza
// Hayang Kim
// CSEN10 Lab Mondays515-800pm
// Lab8

#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 20
#define NAME_LENGTH 20

void add_student(void);
void display_all(void);
void calculate_average(void);
void calculate_high_low(void);
void delete_byname(void);
void show_lowgrades(void);
void order_list(void);
void firstletter(void);

char names[MAX_STUDENTS][NAME_LENGTH];
char enter_name[20];
float grades[MAX_STUDENTS];
float enter_num;
int cnt = 0;
int i;
int answer;

int main()
{
	for(i=0;i<MAX_STUDENTS;i++)
		grades[i] = -1;

	for(i=0;i<MAX_STUDENTS;i++)
	{
		if((grades[i] != -1) && (names[i][0] != '\0'))
			cnt++;
	}			

	while (1) 
	{
		printf("\n");	
		printf("----------------MENU-----------------\n");
		printf(" The Student Grades Management System \n");
		printf("-------------------------------------\n");
		printf("1. Enter a student name and their grade\n");
		printf("2. Display all student names and grades\n");
		printf("3. Calculate the average grade\n");
		printf("4. Find the highest and lowest grade\n");
		printf("5. Delete student name and grade\n");
		printf("6. Show students with a grade lower than\n");
		printf("7. Order list alphabetically and show\n");
		printf("8. Show names that start with letter\n");
		printf("9. Quit\n");

		scanf("%d", &answer);

		switch (answer)
		{
			case 1:
				add_student();		
				break;

			case 2:
				display_all();
				break;

			case 3:
				calculate_average();
				break;

			case 4:
				calculate_high_low();
				break;

			case 5:
				delete_byname();	
				break;

			case 6:
				show_lowgrades();
				break;

			case 7:
				order_list();
				break;
			
			case 8:
				firstletter();
				break;

			case 9:
				printf("Exiting program...\n");
				return 0;

			default:
				printf("------------------------\n");
				printf("Invalid input. Try again.\n");
				printf("------------------------\n");

		}

	}

	return 0;
}

void add_student(void)
{
	if (cnt==MAX_STUDENTS)
 	{
		printf("Max student names and grades reached\n");
	}
	else
      	{
		printf("Enter a name: ");
		scanf("%s", enter_name);
		
		for(i=0;i<MAX_STUDENTS;i++)
		{
         		if (names[i][0] == '\0')
                        {
                        	strcpy(names[cnt], enter_name);
                                break;
                       	}
               	}

                printf("Enter a grade: ");
               	scanf("%f", &enter_num);

              	for(i=0;i<MAX_STUDENTS;i++)
               	{
              		if (grades[i] == -1)
            		{
             			grades[i]=enter_num;
                 		cnt++;
                 		break;
         		}
		}	
	}
	return;
}

void display_all(void)
{
	if(cnt>0)
    	{
		for(i=0;i<cnt;i++)
		{
			printf("%d - ", i + 1);
			printf("%s -- ", names[i]);
			printf("%.2f\n", grades[i]);
        	}
	}
      	else
	{
  		printf("Empty list: Enter a name/grade first\n");
	}
	return;
}

void calculate_average(void)
{
	float sum = 0;                                                                              float avg;                                                                                  if(cnt>0)                                                                                   {                                                                                                   
		for(i=0;i<cnt;i++)   
		{                                                                                                   sum+=grades[i];                                        
		}                                                                          
		avg = sum/cnt;                                                                              printf("The average grade is %.2f.\n", avg);
	}

	else
	{		
		printf("Empty list: Enter a student/grade first.\n");
	}
	return;
}

void calculate_high_low(void)
{

	float max = grades[0];
	float min = grades[0];

	if(cnt>0)
	{
		for(i=0;i<cnt;i++)
		{
			if(grades[i]>max)
				max = grades[i];
			if(grades[i]<min)
				min = grades[i];
		}
		printf("The highest grade is %.2f.\n", max);
		printf("The lowest grade is %.2f.\n", min);
	}
	else
		printf("Empty list: Enter a student/grade first.\n");
	return;
}

void delete_byname(void)
{	
	if(cnt>0)
     	{
		char remove_name[NAME_LENGTH];
		int removeIndex = -1;

		printf("Enter a name to delete: ");
		scanf("%s", remove_name);

		for(i=0;i<cnt;i++)
		{
			if(strcmp(names[i], remove_name) == 0)
			{
				removeIndex = i;
				break;
			}
		}

		if(removeIndex!=-1)
		{
			for(i=removeIndex;i<cnt;i++)
			{
				strcpy(names[i], names[i+1]);
				grades[i] = grades[i+1];
				break;
			}
			printf("'%s' has been removed.\n", remove_name);
			cnt--;
		}

		else
			printf("'%s' not found.\n", remove_name);
	}

	else
	{
		printf("Empty list: Enter student/grade first.\n");	
	}
	return;
}

void show_lowgrades(void)
{
	if(cnt>0)
	{
		int lower_than;
		int j = 0;

		printf("Enter a grade: ");
		scanf("%d", &lower_than);
		printf("Students with grades lower than %d: \n", lower_than);

		for(i=0;i<cnt;i++)
		{
			if(grades[i]<lower_than)
			{
				printf("%d - ", j + 1);
				printf("%s -- ", names[i]);
				printf("%.2f\n", grades[i]);
				j++;
			}
		}
	}

	else
	{
		printf("Empty list: Enter student/grade first.\n");
	}			
	return;
}

void order_list(void)  
{
	if(cnt>0)
	{
		int j;
		int temp;
		char str_temp[20];

		for(i=0;i<cnt-1;i++)
		{
			for(j=i+1;j<cnt;j++)
			{
				if(strcmp(names[i],names[j])>0)
				{
					strcpy(str_temp, names[i]);
					strcpy(names[i], names[j]);  
					strcpy(names[j], str_temp);

					temp = grades[i];
					grades[i] = grades[j];
					grades[j] = temp;

				}
			}
		}
		
		for(i=0;i<cnt;i++)
		{
			printf("%d - ", i + 1);
			printf("%s -- ", names[i]);
			printf("%.2f\n", grades[i]);
		}
	}

	else 
	{
		printf("Empty list: Enter student/grade first.\n");
	}
	return;
}

void firstletter(void)
{
	if(cnt>0)
	{
		char enter_Letter;
		printf("Enter a letter: ");
		scanf(" %c", &enter_Letter);
		
		printf("Students whose name starts with '%c': \n", enter_Letter);
		for(i=0;i<cnt;i++)
		{
			if(names[i][0] == enter_Letter)
			{
				printf("%s\n", names[i]);
			}
		}
	}
	
	else
	{
		printf("Empty list: Enter student/grade first.\n");
	}
	return;
}

