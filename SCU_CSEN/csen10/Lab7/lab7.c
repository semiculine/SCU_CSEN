// Colin Esperanza
// Hayang Kim
// CSEN10 Lab Mondays515-800pm
// Lab7

#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 20
#define NAME_LENGTH 20
int main()
{
	float enter_num;
	float grades[MAX_STUDENTS];
	
	int answer;
	int i;
	int cnt=0;

	char names[MAX_STUDENTS][NAME_LENGTH];
	char enter_name[20];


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
		printf("9. Quit\n");

		scanf("%d", &answer);

		switch (answer)
		{
			case 1:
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
				break;

			case 2:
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
					printf("Empty list: Enter a name/grade first\n");
				break;

			case 3:
				float sum = 0;
				float avg;
			      	if(cnt>0)
			       	{
					for(i=0;i<cnt;i++)
					{
						sum+=grades[i];
					}
					avg = sum/cnt;
					printf("The average grade is %.2f.\n", avg);
				}
	 			else
					printf("Empty list: Enter a student/grade first.\n");			
				break;

			case 4:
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

				break;

			case 5:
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
					{
						printf("'%s' not found.\n", remove_name);
						break;
					}
				}
				else
					printf("Empty list: Enter student/grade first.\n");
				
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
