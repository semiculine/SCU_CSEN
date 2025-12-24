//Colin Esperanza
//CSEN10 Lab5
//Monday 515pm-800pm 
#include <stdio.h>
#define PI 3.14159

int main()
{	
	float r;
	float A; 
        float C;

	printf("Welcome to the Circle Area and Circumference Calculator!\n");
        printf("Please enter the radius of your circle (negative value to exit): ");
        scanf("%f", &r);

	if(r<0)
        {
                printf("Exiting the program...");
	}
	else
	{	
		A = (PI * r * r);
		C = (2 * PI * r);
		printf("For your circle with a radius of %.2f.\n", r);
        	printf("The area is %.2f.\n", A);
 	       	printf("The circumference is %.2f.\n", C);
	}

	return 0;
}
