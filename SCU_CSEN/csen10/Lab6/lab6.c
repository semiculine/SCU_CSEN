// Colin Esperanza
// Hayang Kim
// CSEN10 Lab Mondays515-800pm
// Lab6

#include <stdio.h>
#define MAX_STUDENTS 20

int main()
{
	int answer;
	float enter_num;
	float grades[MAX_STUDENTS];
	int i;
	int cnt=0;

	for(i=0;i<MAX_STUDENTS;i++)
		grades[i] = -1;

	for(i=0;i<MAX_STUDENTS;i++){
		if(grades[i] != -1)
			cnt++;
	}			

	
	while (1) 
	{
		printf("\n");	
		printf("----------------MENU-----------------\n");
		printf(" The Student Grades Management System \n");
		printf("-------------------------------------\n");
		printf("1. Enter a student grade\n");
		printf("2. Display all entered grades\n");
		printf("3. Calculate the average grade\n");
		printf("4. Find the highest and lowest grade\n");
		printf("9. Quit\n");

		scanf("%d", &answer);

		switch (answer)
		{
			case 1:
				printf("Enter a grade: ");
				scanf("%f", &enter_num);
				for(i=0;i<MAX_STUDENTS;i++)
				{
					if (cnt==MAX_STUDENTS)
					{
						printf("Max students reached\n");
						break;
					}
					else if (grades[i] == -1)
					{
						grades[i]=enter_num;
						printf("Student %d - Grade added\n", i + 1);
						cnt++;
						break;
					}
				}					
				break;

			case 2:
				if(cnt>0)
				{
					for(i=0;i<cnt;i++)
					{
						printf("Student %d -- %.2f\n", i + 1, grades[i]);
					}
				}
				else
					printf("Empty list - must enter a grade first\n");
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
					printf("Empty list - must enter a grade first.\n");			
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
					printf("Empty list - must enter a grade first.\n");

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
