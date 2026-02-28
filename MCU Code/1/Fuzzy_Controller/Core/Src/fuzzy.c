/*******************************************************************************
* File Name: f_operators.c  
*
* Description:
*  This file contains the main source code of fuzzy relations/operations 
* 
********************************************************************************/

#include "fuzzy.h"
#include "main.h"
#include <stdio.h>
#include <stdarg.h>

/****************************************************************************** 
* Function Name: f_intersection
*******************************************************************************
*
* Summary:
*  Calculation of membership value using intersection relations 
*  (triangular norms)
* 
* Parameters:  
*  type: Type of operators
* 		 0 - Product operator
* 		 1 - MIN operator
*  num:  Total number of fuzzy sets to be calculate
*  ...:  Fuzzy sets
*
* Return: 
*  double: Intersection of fuzzy set
*
*******************************************************************************/
double f_intersection(Operator_type type, double num,...)
{
	va_list ap;						//Declaration of variable list
	double data;
	int i = 0;						//Index
	float result = 1;
	
	va_start(ap, num);					//Initialise variable list of ap with arg1
	switch (type)
	{
		case 0:
		for (i = 0; i < num; i++) result *= va_arg(ap,double);
		break;
		
		case 1:
		for (i = 0; i < num; i++)
			if ((data = va_arg(ap,double)) < result) result = data;
		break;
	}
	va_end(ap);
	return result;
}

/****************************************************************************** 
* Function Name: f_union
*******************************************************************************
*
* Summary:
*  Calculation of membership value using union relations
*  (triangular co-norms)
* 
* Parameters:  
*  type: Type of operators (Reserved for future version)
* 		 0 - MAX operator
*  num:  Total number of fuzzy sets to be calculate
*  ...:  Fuzzy sets
*
* Return: 
*  double: Intersection of fuzzy set
*
*******************************************************************************/
double f_union(int type, double num,...)
{
	va_list ap;						//Declaration of variable list
	double data;
	int i = 0;						//Index
	float result = 0;
	
	va_start(ap, num);					//Initialise variable list of ap with arg1
	for (i = 0; i < num; i++)
		if ((data = va_arg(ap,double)) > result) result = data;
	va_end(ap);
	return result;
}

/****************************************************************************** 
* Function Name: f_complement
*******************************************************************************
*
* Summary:
*  Calculation of complement membership value of fuzzy expression
* 
* Parameters:  
*  type: Type of operators (Reserved for future version)
* 		 0 - Inverse function (f(x) = 1 - x)
*  set:  Fuzzy set
*
* Return: 
*  double: Intersection of fuzzy set
*
*******************************************************************************/
double f_complement(int type, double set)
{
	double result = 0;
	return result = 1 - set;
}




/******************************************************************************
* Function Name: grad_derv
*******************************************************************************
*
* Summary:
*  Calculate gradient of fuzzy set
*
* Parameters:
*  member_func: Struct of fuzzy set
*  mat_col_m: Matrix of gradient
*
* Return:
*  void
*
*******************************************************************************/
void grad_derv(member_func A, mat_col_m *m)
{
	int delta_x = 0;
	int delta_y = 0;
	static int i_row = 0;
	static int i_col = 0;

	for(i_row = 0; i_row < A.num_func; i_row++)
	{
		for(i_col = 0; i_col < 4; i_col++)
		{
			delta_y = A.yfunc[i_row][i_col+1]-A.yfunc[i_row][i_col];
			delta_x = A.xfunc[i_row][i_col+1]-A.xfunc[i_row][i_col];

			if(!delta_x)						//Avoid division by 0
				{
					if(delta_y) m[i_row][i_col] = 0xFFFF;
					else m[i_row][i_col] = 0;
				}
			else m[i_row][i_col] = (float)delta_y/(float)delta_x;
		}
	}
}

/******************************************************************************
* Function Name: map_func
*******************************************************************************
*
* Summary:
*  Map datasets to fuzzy output (To be used after grad_derv). Mapped data is
*  stored in A.mapped.
*
* Parameters:
*  member_func: Struct of fuzzy set
*  mat_col_m: Matrix of gradient
*  x: Dataset
*
* Return:
*  void
*
*******************************************************************************/
void map_func(member_func A, mat_col_m *m, short x)
{
	static int i_row = 0;
	static int i_col = 0;
	static float in_A = 0;
	static float in_B = 0;

	for (i_row = 0; i_row < A.num_func; i_row++)
	{
		for (i_col = 0; i_col < 4; i_col++)
		{
			if ((x >= A.xfunc[i_row][i_col]) && (x <= A.xfunc[i_row][i_col+1])) //Execute only if x is within the range
			{
				in_A = m[i_row][i_col]*(x - A.xfunc[i_row][i_col]) + A.yfunc[i_row][i_col];
				if (in_A > 1) in_A = 1;		//Saturate values to 1
				if (in_A > in_B) in_B = in_A;
			}
		}
		A.mapped[i_row] = in_B;
		in_B = 0;
	}
}


/******************************************************************************
* Function Name: defuzzify
*******************************************************************************
*
* Summary:
*  Defuzzification of fuzzy set
*
* Parameters:
*  type: Type of defuzzification methods (Reserved for future version)
* 	 0 - Centroid
*  res: Resolution
*  member_func:  Struct of fuzzy set
*
* Return:
*  double: Crisp value
*
*******************************************************************************/
double defuzzify(int type, int res, member_func A)
{
	double c_value = 0;		//Crisp value
	double bin = 0;
	int i_row = 0;
	int i_res = 0;
	double k[A.num_func][4];	//Gradient
	double x1,x2,y;
	double end_y = 0;
	double sum_yx = 0;
	double sum_y = 0;
	int pointer[A.num_func];

	bin = (double)(A.range[1] - A.range[0])/res;		//Calculate bin
	grad_derv(A, k);					//Calculate gradient

	for (i_row = 0; i_row < A.num_func; i_row++)		//Padding with 0
		pointer[i_row] = 0;

	for (i_res = 0; i_res < res+1; i_res++)
	{
		x1 = (double)bin*(double)i_res;

		for(i_row = 0; i_row < A.num_func; i_row++)
		{
			if ((x1 > A.xfunc[i_row][pointer[i_row]+1]) && (pointer[i_row] < 4))
				pointer[i_row]++;

			//Execute only if x1 falls within the span
			if ((x1 >= A.xfunc[i_row][pointer[i_row]]) && (x1 <= A.xfunc[i_row][pointer[i_row]+1]))
			{
				x2 = x1 - (double)A.xfunc[i_row][pointer[i_row]];
				y = k[i_row][pointer[i_row]]*x2 + (double)A.yfunc[i_row][pointer[i_row]];
				//Uncomment to view equations
				//printf("%f = %f * %f + %d, ",y,k[i_row][pointer[i_row]],x2,A.yfunc[i_row][pointer[i_row]]);

				if (y > 1) y = 1;					//Saturate values to 1
				if (y > A.mapped[i_row]) y = A.mapped[i_row];		//Saturated values to mapped fuzzy set
				if (y > end_y) end_y = y;				//Compare value within terms
			}
		}
		sum_yx += (end_y*x1);
		sum_y += end_y;
		//Uncomment the following code view fuzzy area
		//printf("f(x) = %f when x = %f\r\n",end_y,x1);
		end_y = 0;								//Clear result;
	}

	c_value = sum_yx/sum_y;

	if(c_value > A.range[1]) c_value = A.range[1];		// Check for maximum value of Range
	if(c_value < A.range[0]) c_value = A.range[0];		// Check for minimum value of Range

	return c_value;
}
