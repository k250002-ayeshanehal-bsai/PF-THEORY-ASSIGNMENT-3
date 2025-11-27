#include <stdio.h>

double calcRepayment(double loanamount,double interestr,double installment, int years,int currenty ){
	
	if (years==0||loanamount<=0){
		return 0; //base case
	}
	
	//now code which will lead to recursive case:
	loanamount=loanamount+(loanamount*interestr);//total loanamount being calc
	
	loanamount=loanamount-installment; //installment amount is being subtr from loanamount
	
	if (loanamount<0){
		loanamount=0;
	}
	printf("Year %d : Remaining loan=%.2f \n",currenty,loanamount);
	
	return installment + calcRepayment(loanamount,interestr,installment,years-1,currenty+1);
}

int main(){
	double loanamount=100000;
	
	double interestr=0.05; //5 %
	
	double installment=30000;
	
	int years=3;
	
	printf("Please Find Below Your Loan Repayment Method And Routine:\n");
	
	double totalpaid=calcRepayment(loanamount,interestr,installment,years,1); //current year =1
	
	printf("Total Repayment That You have to make in time period of %d years is = %.2f\n",years,totalpaid);
	
	return 0;
}
