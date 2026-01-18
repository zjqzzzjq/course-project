#include <stdio.h> 
#include <stdlib.h> 
#define max_V 1001 
int main(){ 
 int N,V; 
 int vi,wi,si; 
 int max_wi=0; 
 scanf("%d %d",&N,&V); 
 int dp[max_V]={0}; 
 int i,j; 
 int k; 
 for(i=0;i<=N;i++){ 
 scanf("%d %d %d",&vi,&wi,&si); 
 for(k=1;k<=si;k*=2){ 
 for(j=V;j>=k*vi;j--){ 
 if(dp[j-k*vi]+wi*k>dp[j]){ 
 dp[j]=dp[j-k*vi]+k*wi; 
 } 
 
 } 
 si-=k; 
 }if(si>0){ 
 for(j=V;j>=si*vi;j--){  if(dp[j-si*vi]+si*wi>dp[j]){ 
 dp[j]=dp[j-si*vi]+si*wi; 
 } 
 } 
 } 
 } 
 printf("%d\n",dp[V]); 
 return 0; 
} 
 
