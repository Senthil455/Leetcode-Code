static int are_consecutive(char a, char b) {
    int diff = a - b;
    if (diff < 0) diff = -diff;
    return diff == 1 || diff == 25;
}

char* resultingString(char* s) {
    int n = (int)strlen(s);
    char* stack = (char*)malloc((size_t)n + 1);
    if (!stack) return NULL;

    int top = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (top > 0 && are_consecutive(stack[top - 1], c)) {
            top--;
        } else {
            stack[top++] = c;
        }
    }
    stack[top] = '\0';
    return stack;
}