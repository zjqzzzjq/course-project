#include <stdio.h>
int searchInsert(int* nums, int numsSize, int target) { 
   int left = 0, right = numsSize;   
   while (left < right) {        
   int mid = left + (right - left) / 2;        
   if (nums[mid] < target) {
              left = mid + 1;       
			   } else {           
			   right = mid;       
			   
			    }   
				 }    
				 return left;
				 }
		int main() {
		int n, target;    
		scanf("%d", &n);   
		int nums[n]; 
		int i;  
		for (i = 0; i < n; i++) {        
		scanf("%d", &nums[i]);    }   
		scanf("%d", &target);   
		printf("%d", searchInsert(nums, n, target));
		return 0;
			}
