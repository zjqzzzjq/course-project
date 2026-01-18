#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node Node;
struct Node {
    int key;
    int value;
    Node* next;
};

typedef struct HashTable HashTable;
struct HashTable {
    Node** buckets;
    int size;
};

HashTable* createHashTable(int size) {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    ht->size = size;
    ht->buckets = (Node**)malloc(size * sizeof(Node*));
    int i;
    for (i = 0; i < size; i++) {
        ht->buckets[i] = NULL;
    }
    return ht;
}

int hashFunction(int key, int size) {
    if (key < 0) {
        key = -key;
    }
    return key % size;
}

void insert(HashTable* ht, int key, int value) {
    int index = hashFunction(key, ht->size);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = value;
    newNode->next = ht->buckets[index];
    ht->buckets[index] = newNode;
}

int find(HashTable* ht, int key) {
    int index = hashFunction(key, ht->size);
    Node* current = ht->buckets[index];
    while (current != NULL) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return -1;
}

void freeHashTable(HashTable* ht) {
    int i;
    for (i = 0; i < ht->size; i++) {
        Node* current = ht->buckets[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(ht->buckets);
    free(ht);
}

int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    HashTable* ht = createHashTable(numsSize * 2);
    int* result = (int*)malloc(2 * sizeof(int));
    int i;
    
    for (i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        int index = find(ht, complement);
        if (index != -1) {
            result[0] = index;
            result[1] = i;
            *returnSize = 2;
            freeHashTable(ht);
            return result;
        }
        insert(ht, nums[i], i);
    }
    
    *returnSize = 0;
    freeHashTable(ht);
    return NULL;
}

int main() {
    int nums[10000];
    int numsSize = 0;
    int target;
    char buffer[1024];
    
    printf("请输入数组nums（格式：nums = [2, 7, 11, 15]）：");
    scanf("%s", buffer);
    scanf("%s", buffer);
    scanf("%s", buffer);
    
    while (1) {
        int num;
        if (sscanf(buffer, "[%d", &num) == 1) {
            nums[numsSize++] = num;
        } else if (sscanf(buffer, "%d", &num) == 1) {
            nums[numsSize++] = num;
        } else if (sscanf(buffer, "%d,]", &num) == 1) {
            nums[numsSize++] = num;
            break;
        } else if (strcmp(buffer, "]") == 0) {
            break;
        }
        
        scanf("%s", buffer);
    }
    
    printf("请输入目标值target（格式：target = 9）：");
    scanf("%s", buffer);
    scanf("%s", buffer);
    scanf("%d", &target);
    
    int returnSize;
    int* result = twoSum(nums, numsSize, target, &returnSize);
    
    if (returnSize == 2) {
        printf("[%d, %d]\n", result[0], result[1]);
        free(result);
    } else {
        printf("No solution found\n");
    }
    
    return 0;
}
