char shift(char a, int x){
    return a+x;
}
char* replaceDigits(char* s) {
    int n=strlen(s);
    for(int i=1; i<n; i+=2){
        s[i]=shift(s[i-1],s[i]-'0');
    }
    return s;
}