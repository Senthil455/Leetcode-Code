#include <stdbool.h>
#include <stdlib.h>

static int dsu_find(int* parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

static void dsu_unite(int* parent, int* rank, int a, int b) {
    int ra = dsu_find(parent, a);
    int rb = dsu_find(parent, b);
    if (ra == rb) {
        return;
    }
    if (rank[ra] < rank[rb]) {
        int tmp = ra;
        ra = rb;
        rb = tmp;
    }
    parent[rb] = ra;
    if (rank[ra] == rank[rb]) {
        rank[ra]++;
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
bool* friendRequests(int n, int** restrictions, int restrictionsSize, int* restrictionsColSize,
                     int** requests, int requestsSize, int* requestsColSize, int* returnSize) {
    (void)restrictionsColSize;
    (void)requestsColSize;

    if (returnSize == NULL) {
        return NULL;
    }
    *returnSize = 0;

    if (n <= 0 || requestsSize < 0) {
        return NULL;
    }

    bool* ans = (bool*)malloc((size_t)(requestsSize > 0 ? requestsSize : 1) * sizeof(bool));
    int* parent = (int*)malloc((size_t)n * sizeof(int));
    int* rank = (int*)malloc((size_t)n * sizeof(int));
    if (ans == NULL || parent == NULL || rank == NULL) {
        free(ans);
        free(parent);
        free(rank);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    for (int j = 0; j < requestsSize; j++) {
        int u = requests[j][0];
        int v = requests[j][1];
        int ru = dsu_find(parent, u);
        int rv = dsu_find(parent, v);

        if (ru == rv) {
            ans[j] = true;
            continue;
        }

        bool allowed = true;
        for (int i = 0; i < restrictionsSize; i++) {
            int rx = dsu_find(parent, restrictions[i][0]);
            int ry = dsu_find(parent, restrictions[i][1]);
            if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                allowed = false;
                break;
            }
        }

        if (allowed) {
            dsu_unite(parent, rank, ru, rv);
            ans[j] = true;
        } else {
            ans[j] = false;
        }
    }

    free(parent);
    free(rank);
    *returnSize = requestsSize;
    return ans;
}