int duplicateInArray(int *nums, int numsSize) { 
 if (nums == NULL || numsSize == 0) { 
 return -1; 
 } 
 for (int i = 0; i < numsSize; i++) { 
 if (nums[i] < 0 || nums[i] >= numsSize) { 
 return -1; 
 } 
 } 
 for (int i = 0; i < numsSize; i++) {  while (nums[i] != i) { 
 if (nums[i] == nums[nums[i]]) { 
 return nums[i]; 
 } 
 int temp = nums[i]; 
 nums[i] = nums[temp]; 
 nums[temp] = temp; 
 } 
 } 
 
 return -1;} 
