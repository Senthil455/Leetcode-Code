#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int key;
    int value;
    bool occupied;
} HashEntry;

static unsigned int hash_int(int key, unsigned int capacity) {
    unsigned int x = (unsigned int)key;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = (x >> 16) ^ x;
    return x & (capacity - 1);
}

static void insert_hash(HashEntry* table, unsigned int capacity, int key, int value) {
    unsigned int idx = hash_int(key, capacity);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            table[idx].value = value;
            return;
        }
        idx = (idx + 1) & (capacity - 1);
    }
    table[idx].key = key;
    table[idx].value = value;
    table[idx].occupied = true;
}

static int find_hash(const HashEntry* table, unsigned int capacity, int key, bool* found) {
    unsigned int idx = hash_int(key, capacity);
    while (table[idx].occupied) {
        if (table[idx].key == key) {
            *found = true;
            return table[idx].value;
        }
        idx = (idx + 1) & (capacity - 1);
    }
    *found = false;
    return -1;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    *returnSize = 2;
    int* result = (int*)malloc(2 * sizeof(int));
    if (!result) {
        *returnSize = 0;
        return NULL;
    }

    unsigned int capacity = 16;
    unsigned int minCap = (unsigned int)numsSize * 2 + 1;
    while (capacity < minCap) {
        capacity <<= 1;
    }

    HashEntry* table = (HashEntry*)calloc(capacity, sizeof(HashEntry));
    if (!table) {
        free(result);
        *returnSize = 0;
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        bool found = false;
        int prevIdx = find_hash(table, capacity, complement, &found);
        if (found) {
            result[0] = prevIdx;
            result[1] = i;
            free(table);
            return result;
        }
        insert_hash(table, capacity, nums[i], i);
    }

    free(table);
    *returnSize = 0;
    return result;
}