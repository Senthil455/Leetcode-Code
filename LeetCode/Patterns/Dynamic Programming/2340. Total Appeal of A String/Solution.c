//  abc
//  a b c 
//  ab bc
//  abc
// a-> 1(col)*3(row) | b=2*2 | c=3*1
//----------------------------
// aac
// a a c
// aa ac
// aac 
// a-> 1*3 | a=1*2 | c=3*1
#define ll long long 
long long appealSum(char * s){
    ll res=0;
    int n=strlen(s);
    int *map=calloc(26,sizeof(int));
    for(int i=0;i<n;i++){
        res+=(ll)(i+1-map[s[i]-'a'])*(ll)(n-i);
        map[s[i]-'a']=i+1;
    }
    free(map);
    return res;
}