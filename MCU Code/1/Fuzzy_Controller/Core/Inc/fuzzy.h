/*******************************************************************************
* File Name: pre_struct.h  
* Description:
*  This file provides the main structure of different variables.
* 
********************************************************************************/

//****DO NOT CHANGE THE CODE UNLESS NECESSARY****

typedef enum{
	NETWORK_TRIANGULAR	=0,
	NETWORK_TRAPEZOIDAL,
	NETWORK_BSPLINE
}Network_type;

typedef enum{
	MEM_INPUT	=0,
	MEM_OUTPUT,
}MemFun_type;


typedef enum{
	OPERATOR_PRODUCT	=0,
	OPERATOR_MIN,
}Operator_type;

//*****Declaration and type definition of structures*****
typedef int 	mat_col[5];		//Zero order of pointer to column of matrix
typedef double 	mat_col_m[4];			//First order of pointer to column of matrix

typedef struct {
	char 			*name;		//Name of input
	int 			num_func;	//Number of functions in universe of discourse
	mat_col 		*xfunc;		//Parameters of set
	mat_col 		*yfunc;		//Contribution of set to membership functions
	int 			*range;
	double 			*mapped;	//Mapped value for x
	Network_type	network;
	MemFun_type 	type;		//Type of membership function:

} member_func;

//*****Declaration of functions*****
//Link - map_function.c
void grad_derv(member_func A, mat_col_m *y);
void map_func(member_func A, mat_col_m *m, short x);
//Link - f_operators.c
double f_intersection(Operator_type type, double num,...);
double f_union(int type, double num,...);
double f_complement(int type, double set);
//Link - user_param.h
void declaration(void);
//Link - user_rules.h
void user_ruleset(void);
//Link - defuzz.c
double defuzzify(int type, int res, member_func A);
