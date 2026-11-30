#define MAX_HASH 2999
struct node{
    int id;
    int price;
    struct node* next;
};
typedef struct node node;

typedef struct {
    node** table;
    int cnt;
    int n;
    int discount;
} Cashier;

int val2key(int val){
    return val % MAX_HASH;
}

void addHash(int id, int price, node** table){
    int key = val2key(id);
    node* newNode = (node*)malloc(sizeof(node));
    newNode->id = id;
    newNode->price = price;
    newNode->next = table[key];
    table[key] = newNode;
}

int checkPrice(int id, node** table){
    int key = val2key(id);
    for(node* cur = table[key];cur!=NULL;cur=cur->next){
        if(cur->id == id) return cur->price;
    }
    printf("unexpected\n");
    return -1;
}

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));
    node** table = (node**)calloc(MAX_HASH,sizeof(node*));
    for(int i = 0;i<productsSize;i++){
        addHash(products[i],prices[i],table);
    }
    obj->table = table;
    obj->discount = discount;
    obj->n = n;
    obj->cnt = 0;
    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    node** table = obj->table;
    double totPrice = 0.0;
    bool hasDiscount = false;
    obj->cnt++;
    if(obj->cnt == obj->n){
        obj->cnt = 0;
        hasDiscount = true;
    }
    for(int i = 0;i<productSize;i++){
        int a = amount[i];
        int price = checkPrice(product[i],table);
        totPrice += (double)(a * price);
    }
    if(hasDiscount){
        totPrice = totPrice * ((100.0 - (double)(obj->discount)) / 100.0);
    }
    return totPrice;
}

void cashierFree(Cashier* obj) {
    node** table = obj->table;
    for(int i = 0;i<MAX_HASH;i++){
        for(node* cur=table[i];cur!=NULL;){
            node* temp = cur;
            cur=cur->next;
            free(temp);
        }
    }
    free(table);
}

/**
 * Your Cashier struct will be instantiated and called as such:
 * Cashier* obj = cashierCreate(n, discount, products, productsSize, prices, pricesSize);
 * double param_1 = cashierGetBill(obj, product, productSize, amount, amountSize);
 
 * cashierFree(obj);
*/