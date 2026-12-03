typedef struct {
    int* data;
    int size;
    int capacity;
} Vector;

void initVector(Vector* v) {
    v->capacity = 4;
    v->size = 0;
    v->data = (int*)malloc(v->capacity * sizeof(int));
}

void pushVector(Vector* v, int val) {
    if (v->size == v->capacity) {
        v->capacity *= 2;
        v->data = (int*)realloc(v->data, v->capacity * sizeof(int));
    }
    v->data[v->size++] = val;
}

void freeVector(Vector* v) {
    free(v->data);
}

int* topoSort(Vector* graph, int* inDegree, int count, int* resultSize) {
    int* order = (int*)malloc(count * sizeof(int));
    int* queue = (int*)malloc(count * sizeof(int));
    int head = 0, tail = 0;

    for (int i = 0; i < count; i++) {
        if (inDegree[i] == 0) {
            queue[tail++] = i;
        }
    }

    int idx = 0;
    while (head < tail) {
        int curr = queue[head++];
        order[idx++] = curr;

        for (int i = 0; i < graph[curr].size; i++) {
            int neighbor = graph[curr].data[i];
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0) {
                queue[tail++] = neighbor;
            }
        }
    }

    free(queue);

    if (idx == count) {
        *resultSize = count;
        return order;
    } else {
        free(order);
        *resultSize = 0;
        return NULL;
    }
}

int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems, int beforeItemsSize, int* beforeItemsColSize, int* returnSize) {
    int groupCount = m;
    for (int i = 0; i < n; i++) {
        if (group[i] == -1) {
            group[i] = groupCount++;
        }
    }

    Vector* itemGraph = (Vector*)malloc(n * sizeof(Vector));
    Vector* groupGraph = (Vector*)malloc(groupCount * sizeof(Vector));
    int* itemInDegree = (int*)calloc(n, sizeof(int));
    int* groupInDegree = (int*)calloc(groupCount, sizeof(int));

    for (int i = 0; i < n; i++) initVector(&itemGraph[i]);
    for (int i = 0; i < groupCount; i++) initVector(&groupGraph[i]);

    for (int curr = 0; curr < n; curr++) {
        for (int j = 0; j < beforeItemsColSize[curr]; j++) {
            int prev = beforeItems[curr][j];

            pushVector(&itemGraph[prev], curr);
            itemInDegree[curr]++;

            if (group[prev] != group[curr]) {
                pushVector(&groupGraph[group[prev]], group[curr]);
                groupInDegree[group[curr]]++;
            }
        }
    }

    int itemOrderSize = 0, groupOrderSize = 0;
    int* itemOrder = topoSort(itemGraph, itemInDegree, n, &itemOrderSize);
    int* groupOrder = topoSort(groupGraph, groupInDegree, groupCount, &groupOrderSize);

    if (!itemOrder || !groupOrder) {
        *returnSize = 0;
        
        for (int i = 0; i < n; i++) freeVector(&itemGraph[i]);
        for (int i = 0; i < groupCount; i++) freeVector(&groupGraph[i]);
        free(itemGraph); free(groupGraph);
        free(itemInDegree); free(groupInDegree);
        if (itemOrder) free(itemOrder);
        if (groupOrder) free(groupOrder);

        return NULL;
    }

    Vector* itemsInGroup = (Vector*)malloc(groupCount * sizeof(Vector));
    for (int i = 0; i < groupCount; i++) initVector(&itemsInGroup[i]);

    for (int i = 0; i < n; i++) {
        int item = itemOrder[i];
        pushVector(&itemsInGroup[group[item]], item);
    }

    int* result = (int*)malloc(n * sizeof(int));
    int resIdx = 0;

    for (int i = 0; i < groupCount; i++) {
        int g = groupOrder[i];
        for (int j = 0; j < itemsInGroup[g].size; j++) {
            result[resIdx++] = itemsInGroup[g].data[j];
        }
    }

    *returnSize = n;

    for (int i = 0; i < n; i++) freeVector(&itemGraph[i]);
    for (int i = 0; i < groupCount; i++) {
        freeVector(&groupGraph[i]);
        freeVector(&itemsInGroup[i]);
    }
    free(itemGraph); free(groupGraph); free(itemsInGroup);
    free(itemInDegree); free(groupInDegree);
    free(itemOrder); free(groupOrder);

    return result;
}