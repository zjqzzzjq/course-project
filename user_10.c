
#include <stdio.h>
#include <stdlib.h>

// 定义哈希表节点
typedef struct Node {
    int key;
    int value;
    struct Node* next;
} Node;

// 定义哈希表
typedef struct {
    Node** buckets;
    int size;
} HashTable;

// 创建哈希表
HashTable* createHashTable(int size) {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    ht->size = size;
    ht->buckets = (Node**)malloc(size * sizeof(Node*));
    for (int i = 0; i < size; i++) {
        ht->buckets[i] = NULL;
    }
    return ht;
}

// 哈希函数
int hashFunction(int key, int size) {
    // 处理负数
    if (key < 0) {
        key = -key;
    }
    return key % size;
}

// 插入键值对
void insert(HashTable* ht, int key, int value) {
    int index = hashFunction(key, ht->size);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = value;
    newNode->next = ht->buckets[index];
    ht->buckets[index] = newNode;
}

// 查找键对应的索引
int find(HashTable* ht, int key) {
    int index = hashFunction(key, ht->size);
    Node* current = ht->buckets[index];
    while (current != NULL) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return -1; // 未找到
}

// 释放哈希表内存
void freeHashTable(HashTable* ht) {
    for (int i = 0; i < ht->size; i++) {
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

// 两数之和主函数
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    // 创建哈希表，大小为numsSize的2倍，减少碰撞
    HashTable* ht = createHashTable(numsSize * 2);
    int* result = (int*)malloc(2 * sizeof(int));
    
    for (int i = 0; i < numsSize; i++) {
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
    // 读取输入
    int nums[10000];
    int numsSize = 0;
    int target;
    char buffer[1024];
    
    // 读取数组
    printf("请输入数组nums（格式：nums = [2, 7, 11, 15]）：");
    scanf("%s", buffer); // 读取 "nums"
    scanf("%s", buffer); // 读取 "="
    scanf("%s", buffer); // 读取 "[2,"
    
    // 解析数组元素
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
    
    // 读取target
    printf("请输入目标值target（格式：target = 9）：");
    scanf("%s", buffer); // 读取 "target"
    scanf("%s", buffer); // 读取 "="
    scanf("%d", &target);
    
    // 调用函数
    int returnSize;
    int* result = twoSum(nums, numsSize, target, &returnSize);
    
    // 输出结果
    if (returnSize == 2) {
        printf("[%d, %d]\n", result[0], result[1]);
        free(result);
    } else {
        printf("No solution found\n");
    }
    
    return 0;
}
