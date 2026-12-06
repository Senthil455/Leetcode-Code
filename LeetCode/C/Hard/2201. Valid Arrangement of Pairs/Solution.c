/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
typedef struct node{
    int leaf;
    struct node* next[10];
} map;

typedef struct Node{
    int val;
    struct Node* next;
} list;

list* insert(int val,list* next){
    list* new=malloc(sizeof(list));
    new->val=val;
    new->next=next;
    return new;
}

int find(int copy,int val,int* pos,map* buck,int* values){
    if(!val){
        if(!buck->leaf){
            buck->leaf=++(*pos);
            values[*pos]=copy;
        }
        return buck->leaf;
    } 
    int next=val%10;
    if(!buck->next[next]) buck->next[next]=calloc(1,sizeof(map));
    return find(copy,val/10,pos,buck->next[next],values);
}

list* pop(list* head){
    list* temp=head;
    head=head->next;
    free(temp);
    return head;
}

int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    map* buck=calloc(1,sizeof(map));
    int values[pairsSize+2];
    list** adj=calloc(pairsSize+2,sizeof(list*));
    int* indegree=calloc(pairsSize+2,4),*outdegree=calloc(pairsSize+2,4);
    int pos=0;
    for(int i=0;i<pairsSize;i++){
        int start=find(pairs[i][0],pairs[i][0],&pos,buck,values),end=find(pairs[i][1],pairs[i][1],&pos,buck,values);
        adj[start]=insert(end,adj[start]);
        outdegree[start]++;
        indegree[end]++;
    }
    *returnSize=pairsSize;
    *returnColumnSizes=pairsColSize;
    int start=1;
    for(int i=1;i<=pos;i++){
        if(outdegree[i]==indegree[i]+1){
            start=i;
            break;
        }
    }
    int search[pairsSize+1];
    list* stack=0;
    stack=insert(start,stack);
    int count=0;
    while(stack){
        int node=stack->val;
        if(adj[node]) {
            int next=adj[node]->val;
            adj[node]=pop(adj[node]);
            stack=insert(next,stack);
        }
        else{
            search[count++]=node;
            stack=pop(stack);
        }
    }
    for(int i=count-2;i>=0;i--){
        pairs[count-i-2][0]=values[search[i+1]];
        pairs[count-i-2][1]=values[search[i]];
    }
    return pairs;
}