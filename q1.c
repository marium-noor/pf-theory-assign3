#include <stdio.h>

float calculateRepayment(float loan, float interestRate, int years, int installment, int year) {
if (years == 0 || loan <= 0) {
printf("Loan paid\n");return 0;
 }

 loan = loan + (loan * interestRate /100);
 loan = loan - installment;
 printf("Year: %d Remaining loan: %.2f \n", year, loan);
 return installment + calculateRepayment(loan, interestRate, years - 1, installment, year + 1);
}
int main() {
 float loan = 100000, interestRate = 5, installment = 30000;
 int years = 3;
 float total = calculateRepayment(loan, interestRate, years, installment, 1);
 printf("\nTotal repayment over %d years = %.2f\n", years, total);
 return 0;
}