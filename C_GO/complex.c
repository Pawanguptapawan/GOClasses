#include<stdio.h>
#include<complex.h>
int main(){
    complex double z = 1+3*I;
    printf("%f %f",cimag(z),creal(z));
    

    return 0;
}