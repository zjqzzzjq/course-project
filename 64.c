int count [256]={0}; 
char stream[1011]={0}; 
int idx=0; 
void insert(char ch){ 
 stream[idx++]=ch; 
 count [(unsigned char)ch]++; 
} 
//return the first appearence once char in current stringstream 
char firstAppearingOnce(){ 
 for(int i=0;i<idx ; i++){ 
 if(count [(unsigned char )stream[i]]==1){ 
 return stream[i]; 
 }  
 
 
 
} 
 
 
 
 
return '#'; 
}
 

