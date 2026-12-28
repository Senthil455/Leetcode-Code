int minLights(int* lights, int lightsSize) {
    int n = lightsSize;
    if (n == 0) return 0;
    
    // Difference array for existing bulb coverage
    int* diff = (int*)calloc(n, sizeof(int));
    
    // Step 1: Mark coverage from existing bulbs using difference array
    for (int i = 0; i < n; ++i) {
        if (lights[i] > 0) {
            int l = (i - lights[i] > 0) ? (i - lights[i]) : 0;
            int r = (i + lights[i] < n) ? (i + lights[i]) : (n - 1);
            
            diff[l] += 1;
            if (r + 1 < n) {
                diff[r + 1] -= 1;
            }
        }
    }
    
    // Step 2: Convert difference array to prefix coverage
    for (int i = 1; i < n; ++i) {
        diff[i] += diff[i - 1];
    }
    
    // Step 3: Greedily place additional bulbs from left to right
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        // If position is uncovered (diff[i] == 0) and no existing bulb here
        if (lights[i] == 0 && diff[i] == 0) {
            ans++;                    // Place one additional bulb here
            
            // This bulb covers current and next 2 positions (greedy forward marking)
            diff[i] = 1;
            if (i + 1 < n) diff[i + 1] = 1;
            if (i + 2 < n) diff[i + 2] = 1;
        }
    }
    
    free(diff);
    return ans;
}