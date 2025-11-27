#include <stdio.h>

int calculateFuel(int fuelamount, int consumptionamount, int rechargeamount, int solarbonus, int planet, int totalPlanets){
	
	//below is the base case of when fuel ends we'l return 0
	
	if (fuelamount<=0){
		
		printf("There is no fuel, hence the fuel cannot be calcultaed! \n");
		return 0;
	}
	
	if (planet>totalPlanets){
		printf("All the planets have been visited-- The mission is successful!\n");
		return 1; // 1 shows success of mission
	}
	
	//now code leading to recursive code.
	
	fuelamount =fuelamount-consumptionamount;
	
	fuelamount=fuelamount+rechargeamount;
	
	if (planet %4 ==0){
		fuelamount=fuelamount +solarbonus;
	}
	
	if (fuelamount<0){
		fuelamount=0;
	}
	
	printf("For the Planet %d --- Fuel Amount Remaining is: %d \n \n",planet,fuelamount);
	
	
	//below is the code for the recursive case of the code:
	
	return calculateFuel(fuelamount,consumptionamount,rechargeamount,solarbonus,  planet+1 , totalPlanets);
	
}


int main(){
	
	int fuelamount;
	int consumptionamount;
	int rechargeamount;
	int solarbonus;
	int planet;
	int totalPlanets;
	
	printf("Enter the fuelamount:\n");
	scanf("%d",&fuelamount);
	
	printf("Enter consumptionamount:\n");
	scanf("%d",&consumptionamount);
	
	printf("Enter the rechargeamount:\n");
	scanf("%d",&rechargeamount);
	
	printf("Enter the solarbonus:\n");
	scanf("%d",&solarbonus);
	
	printf("Enter the planet number:\n");
	scanf("%d",&planet);
	
	printf("Enter the number of totalplanets:\n");
	scanf("%d",&totalPlanets);
	
	
	int result=calculateFuel(fuelamount,consumptionamount,rechargeamount,solarbonus, planet, totalPlanets);
	
	if (result==1){
		printf("The mission was successful!\n");
	}
	else{
		printf("The mission was not successful!\n");
	}
	
	return 0;
	
	
}
