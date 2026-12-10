#include <stdlib.h>

int compareInts(const void* a, const void* b) {
    int int_a = *((int*)a);
    int int_b = *((int*)b);
    if (int_a < int_b) return -1;
    if (int_a > int_b) return 1;
    return 0;
}

int countTrapezoids(int** points, int pointsSize, int* pointsColSize) {
    long long MOD = 1000000007;
    
    int* ys = (int*)malloc(pointsSize * sizeof(int));
    for (int i = 0; i < pointsSize; i++) {
        ys[i] = points[i][1];
    }
    
    qsort(ys, pointsSize, sizeof(int), compareInts);
    
    long long ans = 0;
    long long pref = 0;
    
    int i = 0;
    while (i < pointsSize) {
        int j = i;
        while (j < pointsSize && ys[j] == ys[i]) {
            j++;
        }
        
        long long cnt = j - i;
        
        if (cnt >= 2) {
            long long curr = (cnt * (cnt - 1)) / 2;
            curr %= MOD;
            
            ans = (ans + (curr * pref) % MOD) % MOD;
            
            pref = (pref + curr) % MOD;
        }
        
        i = j;
    }
    
    free(ys);
    return (int) ans;
}