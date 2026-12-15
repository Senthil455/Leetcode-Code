void visited(int r, int c, int rEnd, int cEnd, int **land, int landRows, int landCols) {
    for (int i = r; i < landRows && i < rEnd; i++) {
        for (int j = c; j < landCols && land[i][j] && j < cEnd; j++) {
            land[i][j] = 0;
        }
    }
}

int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
    int m = landSize, n = *landColSize;
    int** result = (int**)malloc(sizeof(int*) * (m * n));
    *returnSize = 0;
    *returnColumnSizes = (int*)malloc(sizeof(int) * (m * n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (land[i][j]) {
                int row = i, col = j;
                while (row + 1 < m && land[row + 1][col]) {
                    row++;
                }
                while (col + 1 < n && land[row][col + 1]) {
                    col++;
                }
                int* farm = (int*)malloc(sizeof(int) * 4);
                farm[0] = i;
                farm[1] = j;
                farm[2] = row;
                farm[3] = col;
                result[*returnSize] = farm;
                (*returnColumnSizes)[*returnSize] = 4;
                (*returnSize)++;
                visited(i, j, row + 1, col + 1, land, m, n);
            }
        }
    }
    return result;
}