int firstMatchingIndex(char* s) {
    int len=strlen(s);
    for(int i=0; i<len; i++){
        if(s[i]==s[len-i-1]){
            return i;
        }
    }
    return -1;
}