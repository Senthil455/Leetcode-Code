#include<string.h>
#include<stdlib.h>
int scoreOfString(char* s) {
    int out=0, n= strlen(s);
    for(int i=1; i<n ; i++){
        out+=abs(s[i-1] - s[i]);
    }
    return out;
}