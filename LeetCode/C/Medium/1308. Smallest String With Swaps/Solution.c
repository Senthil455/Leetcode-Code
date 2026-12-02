char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = 0;
    while (s[n] != '\0') {
        n++;
    }

    int* parent = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }

    for (int i = 0; i < pairsSize; i++) {
        unite(pairs[i][0], pairs[i][1]);
    }

    int* head = (int*)malloc(n * sizeof(int));
    int* next = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        head[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int root = find(i);
        next[i] = head[root];
        head[root] = i;
    }

    char* res = (char*)malloc((n + 1) * sizeof(char));
    for (int i = 0; i < n; i++) {
        res[i] = s[i];
    }
    res[n] = '\0';

    int* indices = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        if (head[i] != -1) {
            int count = 0;
            int curr = head[i];
            while (curr != -1) {
                indices[count++] = curr;
                curr = next[curr];
            }

            int compareInt(const void* a, const void* b) {
                return (*(int*)a - *(int*)b);
            }

            int charCount[26] = {0};
            for (int a = 0; a < count; a++) {
                charCount[s[indices[a]] - 'a']++;
            }

            qsort(indices, count, sizeof(int), compareInt);

            int charIdx = 0;
            for (int c = 0; c < 26; c++) {
                while (charCount[c] > 0) {
                    res[indices[charIdx++]] = 'a' + c;
                    charCount[c]--;
                }
            }
        }
    }

    free(parent);
    free(head);
    free(next);
    free(indices);

    return res;
}