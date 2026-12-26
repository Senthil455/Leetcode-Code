/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    int max=bulbs[0];
    for(int i=0;i<bulbsSize; i++){
        if(max<bulbs[i]) max=bulbs[i];
    }
    int * out=calloc(max+1, sizeof(int));
    for(int i=0; i<bulbsSize; i++){
        if(out[bulbs[i]]==0) out[bulbs[i]]=1;
        else out[bulbs[i]]=0;
    }
    int * o=calloc(bulbsSize, sizeof(int));
    int k=0;
    for(int i=0; i<max+1; i++){
        if(out[i]==1) o[k++]=i;
    }
    free(out);
    *returnSize=k;
    return o;
}