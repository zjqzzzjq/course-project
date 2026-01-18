#include <stdio.h>
double Power(double base, int exponent) {
   if(base==0.0){
       return 0.0;
   }
   if(exponent==0.0){
       return 1;
   }
   unsigned  int abs_exponent;
   if (exponent < 0) {
    abs_exponent = (unsigned int)(-exponent);
    } else {
        abs_exponent = (unsigned int)exponent;
    }
    double result = 1.0;
    while (abs_exponent > 0) {
    if (abs_exponent & 1) {
            result *= base;
        }
       base *= base;
        abs_exponent >>= 1;
    }
    if (exponent < 0) {
        result = 1.0 / result;
    }

    return result;
}
 int main (){
 	double n;
 	double base;
 	int exponent;
 	scanf("%lf %d",&base,&exponent);
	 n=Power(base,exponent);
	 printf("%.2lf",n);
	 return 0;
 	
 	
 }
 
