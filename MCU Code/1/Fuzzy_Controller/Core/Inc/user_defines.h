/*******************************************************************************
* File Name: user_param.h  
*
* Description:
*  This file contains assignment of Membership Functions and Rules.
* 
********************************************************************************/

//*****Declarations of Membership functions parameters*****
#define CO2_SETPOINT				100 		// *1000 PPM
#define CO2_STEP						25			// *1000 PPM
#define TEMP_SETPOINT				250			// *0.1 C
#define TEMP_STEP						40			// *0.1 C
#define HUMIDITY_SETPOINT		50			// %RH
#define HUMIDITY_STEP				20			// %RH
#define DAMPER_MEDIUM	   		50			// %control Signal
#define DAMPER_STEP					20			// %control Signal
#define HEATER_MEDIUM	   		50			// %PWM
#define HEATER_STEP					20			// %PWM


//*****Declarations of ranges : Don't change until necessary*****
#define CO2_MIN				0			// *1000 PPM
#define CO2_MAX				200			// *1000 PPM
#define TEMP_MIN			0			// *0.1 C
#define TEMP_MAX			500			// *0.1 C
#define HUMIDITY_MIN		0			// %RH
#define HUMIDITY_MAX		100			// %RH
#define DAMPER_MIN			-25 		// %control Signal
#define DAMPER_MAX			125			// %control Signal
#define HEATER_MIN			-25			// %PWM
#define HEATER_MAX			125			// %PWM


//***** Input 1: Input_CO2*****
member_func Input_CO2;
//Term: V.Low,Low,Medium,High,V.high
int 	i1_xfunc[5][5];
int 	i1_yfunc[5][5] = {{1,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,1,1}};
int 	i1_range[2] = {CO2_MIN,CO2_MAX};
double 	i1_mapped[5];

//***** Input 2: Input_Temp*****
member_func Input_Temp;
//Term: V.Low,Low,Medium,High,V.high
int 	i2_xfunc[5][5];
int 	i2_yfunc[5][5] = {{1,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,1,1}};
int 	i2_range[2] = {TEMP_MIN,TEMP_MAX};
double 	i2_mapped[5];


//***** Input 3: Input_Humidity*****
member_func Input_Humidity;
//Term: V.Low,Low,Medium,High,V.high
int 	i3_xfunc[5][5];
int 	i3_yfunc[5][5] = {{1,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,1,1}};
int 	i3_range[2] = {HUMIDITY_MIN,HUMIDITY_MAX};
double 	i3_mapped[5];

//***** Output:  Output_Damper*****
member_func Output_Damper;
//Term: V.Close,Close,Medium,Open,V.Open
int 	o1_xfunc[5][5];
int 	o1_yfunc[5][5] = {{1,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,1,1}};
int 	o1_range[2] = {DAMPER_MIN,DAMPER_MAX};
double 	o1_mapped[5];

//***** Output:  Output_Heater*****
member_func Output_Heater;
//Term: Off,Low,Medium,High,V.high
int 	o2_xfunc[5][5];
int 	o2_yfunc[5][5] = {{1,1,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,1,1}};
int 	o2_range[2] = {HEATER_MIN,HEATER_MAX};
double 	o2_mapped[5];

//***** Output:  Output_Valve*****
member_func Output_Valve;
//Term: Close,Open
int 	o3_xfunc[2][5] = {{-25,0,25,50,75},{25,50,75,100,125}};
int 	o3_yfunc[2][5] = {{1,1,1,0,0},{0,0,1,1,1}};
int 	o3_range[2] = {0,100};
double 	o3_mapped[2];

//***** Output:  Output_Spray*****
member_func Output_Spray;
//Term: OFF,ON
int 	o4_xfunc[2][5] = {{-25,0,25,50,75},{25,50,75,100,125}};
int 	o4_yfunc[2][5] = {{1,1,1,0,0},{0,0,1,1,1}};
int 	o4_range[2] = {0,100};
double 	o4_mapped[2];

//***** Output:  Output_Drier*****
member_func Output_Drier;
//Term: OFF,ON
int 	o5_xfunc[2][5] = {{-25,0,25,50,75},{25,50,75,100,125}};
int 	o5_yfunc[2][5] = {{1,1,1,0,0},{0,0,1,1,1}};
int 	o5_range[2] = {0,100};
double 	o5_mapped[2];




double m[5][4];	//1st order membership function of fuzzy set


/*******************************************************************************
*  Declaration of membership functions and their values.
********************************************************************************/

void declaration(void)
{

	Input_CO2.name = 			"Input_CO2\0";
	Input_CO2.num_func = 		5;
	Input_CO2.xfunc = 			i1_xfunc;
	Input_CO2.yfunc = 			i1_yfunc;
	Input_CO2.range = 			i1_range;
	Input_CO2.mapped = 			i1_mapped;
	Input_CO2.network = 		NETWORK_TRIANGULAR;
	Input_CO2.type = 			MEM_INPUT;
	
	Input_Temp.name = 			"Input_Temp\0";
	Input_Temp.num_func = 		5;
	Input_Temp.xfunc = 			i2_xfunc;
	Input_Temp.yfunc = 			i2_yfunc;
	Input_Temp.range = 			i2_range;
	Input_Temp.mapped = 		i2_mapped;
	Input_Temp.network = 		NETWORK_TRIANGULAR;
	Input_Temp.type = 			MEM_INPUT;
	
	Input_Humidity.name =		"Input_Humidity\0";
	Input_Humidity.num_func = 	5;
	Input_Humidity.xfunc = 		i3_xfunc;
	Input_Humidity.yfunc = 		i3_yfunc;
	Input_Humidity.range = 		i3_range;
	Input_Humidity.mapped = 	i3_mapped;
	Input_Humidity.network = 	NETWORK_TRIANGULAR;
	Input_Humidity.type = 		MEM_INPUT;


	Output_Damper.name = 		"Output_Damper\0";
	Output_Damper.num_func = 	5;
	Output_Damper.xfunc = 		o1_xfunc;
	Output_Damper.yfunc = 		o1_yfunc;
	Output_Damper.range = 		o1_range;
	Output_Damper.mapped = 		o1_mapped;
	Output_Damper.network = 	NETWORK_TRIANGULAR;
	Output_Damper.type = 		MEM_OUTPUT;

	Output_Heater.name = 		"Output_Heater\0";
	Output_Heater.num_func = 	5;
	Output_Heater.xfunc = 		o2_xfunc;
	Output_Heater.yfunc = 		o2_yfunc;
	Output_Heater.range = 		o2_range;
	Output_Heater.mapped = 		o2_mapped;
	Output_Heater.network = 	NETWORK_TRIANGULAR;
	Output_Heater.type = 		MEM_OUTPUT;

	Output_Valve.name = 		"Output_Valve\0";
	Output_Valve.num_func = 	2;
	Output_Valve.xfunc = 		o3_xfunc;
	Output_Valve.yfunc = 		o3_yfunc;
	Output_Valve.range = 		o3_range;
	Output_Valve.mapped = 		o3_mapped;
	Output_Valve.network = 		NETWORK_TRAPEZOIDAL;
	Output_Valve.type = 		MEM_OUTPUT;

	Output_Spray.name = 		"Output_Spray\0";
	Output_Spray.num_func = 	2;
	Output_Spray.xfunc = 		o4_xfunc;
	Output_Spray.yfunc = 		o4_yfunc;
	Output_Spray.range = 		o4_range;
	Output_Spray.mapped = 		o4_mapped;
	Output_Spray.network = 		NETWORK_TRAPEZOIDAL;
	Output_Spray.type = 		MEM_OUTPUT;

	Output_Drier.name = 		"Output_Drier\0";
	Output_Drier.num_func = 	2;
	Output_Drier.xfunc = 		o5_xfunc;
	Output_Drier.yfunc = 		o5_yfunc;
	Output_Drier.range = 		o5_range;
	Output_Drier.mapped = 		o5_mapped;
	Output_Drier.network = 		NETWORK_TRAPEZOIDAL;
	Output_Drier.type = 		MEM_OUTPUT;


	//Initializing membership functions
	for(int i=0;i<5;i++)
	{
		for(int j=-4;j<1;j++)
		{
			Input_CO2.xfunc[i][j+4] = 		CO2_SETPOINT + (CO2_STEP * (i+j+2));
			Input_Temp.xfunc[i][j+4] = 		TEMP_SETPOINT + (TEMP_STEP * (i+j));
			Input_Humidity.xfunc[i][j+4] = 	HUMIDITY_SETPOINT + (HUMIDITY_STEP * (i+j));
			Output_Damper.xfunc[i][j+4] = 	DAMPER_MEDIUM + (DAMPER_STEP * (i+j));
			Output_Heater.xfunc[i][j+4] = 	HEATER_MEDIUM + (HEATER_STEP * (i+j));

			//Normalize Membership functions to range values
			if(Input_CO2.xfunc[i][j+4] > Input_CO2.range[1])  Input_CO2.xfunc[i][j+4]=Input_CO2.range[1];
			else if(Input_CO2.xfunc[i][j+4] < Input_CO2.range[0])  Input_CO2.xfunc[i][j+4]=Input_CO2.range[0];

			if(Input_Temp.xfunc[i][j+4] > Input_Temp.range[1])  Input_Temp.xfunc[i][j+4]=Input_Temp.range[1];
			else if(Input_Temp.xfunc[i][j+4] < Input_Temp.range[0])  Input_Temp.xfunc[i][j+4]=Input_Temp.range[0];

			if(Input_Humidity.xfunc[i][j+4] > Input_Humidity.range[1])  Input_Humidity.xfunc[i][j+4]=Input_Humidity.range[1];
			else if(Input_Humidity.xfunc[i][j+4] < Input_Humidity.range[0])  Input_Humidity.xfunc[i][j+4]=Input_Humidity.range[0];

			if(Output_Damper.xfunc[i][j+4] > Output_Damper.range[1])  Output_Damper.xfunc[i][j+4]=Output_Damper.range[1];
			else if(Output_Damper.xfunc[i][j+4] < Output_Damper.range[0])  Output_Damper.xfunc[i][j+4]=Output_Damper.range[0];

			if(Output_Heater.xfunc[i][j+4] > Output_Heater.range[1])  Output_Heater.xfunc[i][j+4]=Output_Heater.range[1];
			else if(Output_Heater.xfunc[i][j+4] < Output_Heater.range[0])  Output_Heater.xfunc[i][j+4]=Output_Heater.range[0];
		}
	}

	Output_Damper.xfunc[0][3]=0;
	Output_Heater.xfunc[0][3]=0;

	Input_CO2.xfunc[0][0]= 		CO2_MIN;
	Input_CO2.xfunc[4][4]= 		CO2_MAX;

	Input_Temp.xfunc[0][0]= 	TEMP_MIN;
	Input_Temp.xfunc[4][4]= 	TEMP_MAX;

	Input_Humidity.xfunc[0][0]= HUMIDITY_MIN;
	Input_Humidity.xfunc[4][4]= HUMIDITY_MAX;

	Output_Damper.xfunc[0][0]=	DAMPER_MIN;
	Output_Damper.xfunc[4][4]= 	DAMPER_MAX;

	Output_Heater.xfunc[0][0]=	HEATER_MIN;
	Output_Heater.xfunc[4][4]=	HEATER_MAX;


}


/*******************************************************************************
*  User-defined fuzzy rules
*  User can set your own rules in this linker file.
*  3 fuzzy operators are supported (union, intersection and compliment).
********************************************************************************/

void user_ruleset(void)
{
	double result;			//For internal comparison

	//**************************************************************************
	//***********************  Rules for CO2 control ***************************
	//..........................................................................
	//***** Rules 1 - IF Input_CO2 is V.LOW THEN Output_Damper is V.Close ******
	result = f_union(0,1,Input_CO2.mapped[0]);
	Output_Damper.mapped[0] = f_union(0,2,Output_Damper.mapped[0],result);
	//***** OR *****
	//***** Rules 2 - IF Input_CO2 is LOW THEN Output_Damper is Close **********
	result = f_union(0,1,Input_CO2.mapped[1]);
	Output_Damper.mapped[1] = f_union(0,2,Output_Damper.mapped[1],result);
	//***** OR *****
	//***** Rules 3 - IF Input_CO2 is Medium THEN Output_Damper is Medium ******
	result = f_union(0,1,Input_CO2.mapped[2]);
	Output_Damper.mapped[2] = f_union(0,2,Output_Damper.mapped[2],result);
	//***** OR *****
	//***** Rules 4 - IF Input_CO2 is High THEN Output_Damper is Open **********
	result = f_union(0,1,Input_CO2.mapped[3]);
	Output_Damper.mapped[3] = f_union(0,2,Output_Damper.mapped[3],result);
	//***** OR *****
	//***** Rules 5 - IF Input_CO2 is V.High THEN Output_Damper is V.Open ******
	result = f_union(0,1,Input_CO2.mapped[4]);
	Output_Damper.mapped[4] = f_union(0,2,Output_Damper.mapped[4],result);
	//**************************************************************************




	//**************************************************************************
	//***********************  Rules for Temp control **************************
	//..........................................................................
	//***** Rules 1 - IF Input_Temp is V.LOW THEN Output_Heater is V.High ******
	//***** and Output_Valve is Close ******************************************
	result = f_union(0,1,Input_Temp.mapped[0]);
	Output_Heater.mapped[4] = f_union(0,2,Output_Heater.mapped[4],result);
	Output_Valve.mapped[0] = f_union(0,2,Output_Valve.mapped[0],result);
	//***** OR *****
	//***** Rules 2 - IF Input_Temp is LOW THEN Output_Heater is Medium ********
	//***** and Output_Valve is Close ******************************************
	result = f_union(0,1,Input_Temp.mapped[1]);
	Output_Heater.mapped[2] = f_union(0,2,Output_Heater.mapped[2],result);
	Output_Valve.mapped[0] = f_union(0,2,Output_Valve.mapped[0],result);
	//***** OR *****
	//***** Rules 3 - IF Input_Temp is Medium THEN Output_Heater is V.Low ******
	//***** and Output_Valve is Close ******************************************
	result = f_union(0,1,Input_Temp.mapped[2]);
	Output_Heater.mapped[0] = f_union(0,2,Output_Heater.mapped[0],result);
	Output_Valve.mapped[0] = f_union(0,2,Output_Valve.mapped[0],result);
	//***** OR *****
	//***** Rules 4 - IF Input_Temp is High THEN Output_Heater is V.Low  *******
	//***** and Output_Valve is Open *******************************************
	result = f_union(0,1,Input_Temp.mapped[3]);
	Output_Heater.mapped[0] = f_union(0,2,Output_Heater.mapped[0],result);
	Output_Valve.mapped[1] = f_union(0,2,Output_Valve.mapped[1],result);
	//***** OR *****
	//***** Rules 5 - IF Input_Temp is V.High THEN Output_Heater is V.Low  *****
	//***** and Output_Valve is Open *******************************************
	result = f_union(0,1,Input_Temp.mapped[4]);
	Output_Heater.mapped[0] = f_union(0,2,Output_Heater.mapped[0],result);
	Output_Valve.mapped[1] = f_union(0,2,Output_Valve.mapped[1],result);
	//**************************************************************************



	//**************************************************************************
	//***********************  Rules for Humidity control **********************
	//..........................................................................
	//***** Rules 1 - IF Input_Humidity is V.LOW THEN Output_Spray is Open *****
	//***** and Output_Drier is Close ******************************************
	result = f_union(0,1,Input_Humidity.mapped[0]);
	Output_Spray.mapped[1] = f_union(0,2,Output_Spray.mapped[1],result);
	Output_Drier.mapped[0] = f_union(0,2,Output_Drier.mapped[0],result);
	//***** OR *****
	//***** Rules 2 - IF Input_Humidity is LOW THEN Output_Spray is Open *******
	//***** and Output_Drier is Close ******************************************
	result = f_union(0,1,Input_Humidity.mapped[1]);
	Output_Spray.mapped[1] = f_union(0,2,Output_Spray.mapped[1],result);
	Output_Drier.mapped[0] = f_union(0,2,Output_Drier.mapped[0],result);
	//***** OR *****
	//***** Rules 3 - IF Input_Humidity is Medium THEN Output_Spray is Close ***
	//***** and Output_Drier is Close ******************************************
	result = f_union(0,1,Input_Humidity.mapped[2]);
	Output_Spray.mapped[0] = f_union(0,2,Output_Spray.mapped[0],result);
	Output_Drier.mapped[0] = f_union(0,2,Output_Drier.mapped[0],result);
	//***** OR *****
	//***** Rules 4 - IF Input_Humidity is High THEN Output_Spray is Close  ****
	//***** and Output_Drier is Open *******************************************
	result = f_union(0,1,Input_Humidity.mapped[3]);
	Output_Spray.mapped[0] = f_union(0,2,Output_Spray.mapped[0],result);
	Output_Drier.mapped[1] = f_union(0,2,Output_Drier.mapped[1],result);
	//***** OR *****
	//***** Rules 5 - IF Input_Humidity is V.High THEN Output_Spray is Close  **
	//***** and Output_Drier is Open *******************************************
	result = f_union(0,1,Input_Humidity.mapped[4]);
	Output_Spray.mapped[0] = f_union(0,2,Output_Spray.mapped[0],result);
	Output_Drier.mapped[1] = f_union(0,2,Output_Drier.mapped[1],result);
	//**************************************************************************


}


