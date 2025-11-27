#include <stdio.h>

double calcRepayment(double loanamount,double interestr,double installment, double extrapayment, int years,int currenty ){
	
	if (years==0||loanamount<=0){
		return 0; //base case
	}
	
	//now code which will lead to recursive case:
	loanamount=loanamount+(loanamount*interestr);//total loanamount being calc
	
	loanamount=loanamount-installment; //installment amount is being subtr from loanamount
	
	double thisyearpayment=installment + extrapayment;
	
	loanamount=loanamount-thisyearpayment; //calc of loan
	
	
	if (loanamount<0){
		loanamount=0;
	}
	printf("Year %d : Remaining loan=%.2f \n",currenty,loanamount);
	
	return thisyearpayment + calcRepayment(loanamount,interestr,installment,extrapayment,years-1,currenty+1);
}


int main(){
		double loanamount=100000;
	
	double interestr=0.05; //5 %
	
	double installment=30000;
	
	double extrapayment=4000;
	
	int years=3;
	
	printf("Please Find Below Your Loan Repayment Method And Routine:\n");
	
	double totalpaid=calcRepayment(loanamount,interestr,installment,extrapayment,years,1); //current year =1
	
	printf("Total Repayment That You have to make in time period of %d years is = %.2f\n",years,totalpaid);
	
	return 0;
}


//recursion is suitable for this approach and this type of question beacuse this efficiently handles yearly changes, it updates loan every year and it makes sure that the loop stops when years end or loanamount is fulfilled and fully paid.
