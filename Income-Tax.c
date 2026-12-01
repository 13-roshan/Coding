#include <stdio.h>
int main() {
    double income, taxable;
    double tax = 0, rebate = 0, surcharge = 0, final_tax;
    printf("Enter income : ");
    scanf("%lf", &income);
    taxable = income - 50000;
    if (taxable < 0) {
        taxable = 0;
    }

    if (taxable <= 250000) {
        tax = 0;
    } 
    else if (taxable <= 500000) {
        tax = (taxable - 250000) * 0.05;
    } 
    else if (taxable <= 1000000) {
        tax = 12500 + (taxable - 500000) * 0.20;
    } 
    else {
        tax = 112500 + (taxable - 1000000) * 0.30;
    }
    if (tax > 0 && tax < 10000) {
        rebate = tax;
    }
    if (income > 5000000) {
        surcharge = (tax - rebate) * 0.10;
    }
    final_tax = tax - rebate + surcharge;
    printf("Annual Amount: %.2lf\n", income);
    printf("Taxable Amount: %.2lf\n", taxable);
    printf("Tax before surcharge rebate: %.2lf\n", tax);
    printf("Rebate: %.2lf\n", rebate);
    printf("Surcharge: %.2lf\n", surcharge);
    printf("Final Tax: %.2lf\n", final_tax);

    return 0;
}