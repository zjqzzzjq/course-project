#include <stdio.h> 
#include <stdlib.h> 
#define max_V 1001 
int main (){ 
 int N,V; 
 int vi,wi; 
 int max_wi=0; 
 scanf("%d %d",&N,&V); 
 int dp[max_V]={0}; 
 int i;int j; 
 for(i=0;i<=N;i++){ 
 scanf("%d %d",&vi,&wi); 
 for(j=vi;j<=V;j++){ 
 if(dp[j-vi]+wi>dp[j]){ 
 dp[j]=dp[j-vi]+wi; 
 } 
 } 
 } 
 printf("%d",dp[V]); 
 return 0; 
} 

