/*******************************************************************************
* File Name: main.c
*
* Description:
*  This file provides the main source code of embedded fuzzy logic.
*
********************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "fuzzy.h"
#include "user_defines.h"


/*******************************************************************************
*  The main.c has included an example on how to use the fuzzy logic source code.
*  The <main(.)> function should be modified to meet different embedded 
*  programming environment.
********************************************************************************/

//Input variables
int i1_d = 89;					//Any value between 0 and 100

int main(int argc, char **argv)
{

	double c_value1 = 0;			//Crisp value
	double c_value = 0;			//Crisp value
	

	declaration();

//	for(int i=0 ; i<5; i+=1)
//	{
//
//		for(int j=0 ; j<5; j++)
//		{
//			printf("%d\t",Input_CO2.xfunc[i][j]);
//		}
//		printf("\r\n");
//	}

	for(i1_d=0 ; i1_d < 200; i1_d+=1)
	{
		grad_derv(Input_CO2, m);
		map_func(Input_CO2, m, i1_d);

		user_ruleset();

		c_value = defuzzify(0, 8, Output_Damper);

		grad_derv(Output_Damper, m);
		map_func(Output_Damper, m, c_value);

		printf("i1_d= %d\t\tc_value= %f \r\n",i1_d,c_value);
	}


	for(i1_d=0 ; i1_d < 500; i1_d+=5)
	{
		grad_derv(Input_Temp, m);
		map_func(Input_Temp, m, i1_d);

		user_ruleset();

		c_value = defuzzify(0, 8, Output_Heater);

		grad_derv(Output_Heater, m);
		map_func(Output_Heater, m, c_value);


		c_value1 = defuzzify(0, 8, Output_Valve);

		grad_derv(Output_Valve, m);
		map_func(Output_Valve, m, c_value1);

		printf("i1_d= %d\t\tHeater= %f \t Valve= %f\r\n",i1_d,c_value,c_value1);
	}



	for(i1_d=0 ; i1_d < 100; i1_d+=1)
	{

		grad_derv(Input_Humidity, m);
		map_func(Input_Humidity, m, i1_d);

		user_ruleset();

		c_value = defuzzify(0, 8, Output_Spray);

		grad_derv(Output_Spray, m);
		map_func(Output_Spray, m, c_value);


		c_value1 = defuzzify(0, 8, Output_Drier);

		grad_derv(Output_Drier, m);
		map_func(Output_Drier, m, c_value1);

		printf("i1_d= %d\t\t Spray= %f \t Drier= %f\r\n",i1_d,c_value,c_value1);
	}



	return 0;
}
