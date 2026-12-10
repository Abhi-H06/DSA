#include <stdlib.h>

// GCD function
int igcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// C(n, 2) helper
long long ll_choose2(long long x) {
    if (x < 2) return 0;
    return x * (x - 1) / 2;
}

// Normalize slope to canonical (dy, dx)
void normalize_slope(int dy, int dx, int* out_dy, int* out_dx) {
    if (dx == 0) {
        *out_dy = 1;
        *out_dx = 0;
        return;
    }
    if (dy == 0) {
        *out_dy = 0;
        *out_dx = 1;
        return;
    }
    int g = igcd(dy, dx);
    dy /= g;
    dx /= g;
    if (dx < 0) {
        dy = -dy;
        dx = -dx;
    }
    *out_dy = dy;
    *out_dx = dx;
}

typedef struct {
    int u, v;       // Indices of the points
    int sdy, sdx;   // Normalized slope
    long long c;    // Line constant: sdy*x - sdx*y
    int midx, midy; // Midpoint coordinates (x1+x2, y1+y2)
} Segment;

// Comparator: Sort by Slope, then by Line Constant
int cmpSlopeLine(const void* A, const void* B) {
    const Segment* a = (const Segment*)A;
    const Segment* b = (const Segment*)B;
    if (a->sdy != b->sdy) return (a->sdy < b->sdy ? -1 : 1);
    if (a->sdx != b->sdx) return (a->sdx < b->sdx ? -1 : 1);
    if (a->c != b->c) return (a->c < b->c ? -1 : 1);
    return 0;
}

// Comparator: Sort by Midpoint
int cmpMidpoint(const void* A, const void* B) {
    const Segment* a = (const Segment*)A;
    const Segment* b = (const Segment*)B;
    if (a->midx != b->midx) return (a->midx < b->midx ? -1 : 1);
    if (a->midy != b->midy) return (a->midy < b->midy ? -1 : 1);
    return 0;
}

// Comparator: Sort by Slope (used inside Midpoint grouping)
int cmpSlopeOnly(const void* A, const void* B) {
    const Segment* a = (const Segment*)A;
    const Segment* b = (const Segment*)B;
    if (a->sdy != b->sdy) return (a->sdy < b->sdy ? -1 : 1);
    if (a->sdx != b->sdx) return (a->sdx < b->sdx ? -1 : 1);
    return 0;
}

int countTrapezoids(int** points, int pointsSize, int* pointsColSize) {
    int n = pointsSize;
    if (n < 4) return 0;

    long long M = (long long)n * (n - 1) / 2;
    Segment* segs = (Segment*)malloc(M * sizeof(Segment));
    long long idx = 0;

    // 1. Build all segments
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int x1 = points[i][0];
            int y1 = points[i][1];
            int x2 = points[j][0];
            int y2 = points[j][1];

            int dy = y2 - y1;
            int dx = x2 - x1;
            int sdy, sdx;
            normalize_slope(dy, dx, &sdy, &sdx);

            segs[idx].u = i;
            segs[idx].v = j;
            segs[idx].sdy = sdy;
            segs[idx].sdx = sdx;
            segs[idx].c = (long long)sdy * x1 - (long long)sdx * y1;
            segs[idx].midx = x1 + x2;
            segs[idx].midy = y1 + y2;
            idx++;
        }
    }

    // 2. Count Valid Base Pairs
    qsort(segs, M, sizeof(Segment), cmpSlopeLine);

    long long totalBasePairs = 0;
    long long i = 0;
    while (i < M) {
        long long j = i;
        while (j < M && segs[j].sdy == segs[i].sdy && segs[j].sdx == segs[i].sdx) {
            j++;
        }

        long long k = i;
        long long invalidCollinearPairs = 0;

        while (k < j) {
            long long l = k;
            while (l < j && segs[l].c == segs[k].c) {
                l++;
            }
            long long countInLine = l - k;
            if (countInLine >= 2) invalidCollinearPairs += ll_choose2(countInLine);
            k = l;
        }

        long long slopeCount = j - i;
        if (slopeCount >= 2) {
            long long totalSlopePairs = ll_choose2(slopeCount);
            totalBasePairs += (totalSlopePairs - invalidCollinearPairs);
        }

        i = j;
    }

    // 3. Count Parallelograms
    qsort(segs, M, sizeof(Segment), cmpMidpoint);

    long long totalParallelograms = 0;
    i = 0;
    while (i < M) {
        long long j = i;
        while (j < M && segs[j].midx == segs[i].midx && segs[j].midy == segs[i].midy) {
            j++;
        }

        long long midCount = j - i;
        if (midCount >= 2) {
            long long pairs = ll_choose2(midCount);
            qsort(segs + i, midCount, sizeof(Segment), cmpSlopeOnly);

            long long p = i;
            long long badMidPairs = 0;
            while (p < j) {
                long long q = p;
                while (q < j && segs[q].sdy == segs[p].sdy && segs[q].sdx == segs[p].sdx) {
                    q++;
                }
                long long sameSlopeCount = q - p;
                if (sameSlopeCount >= 2) badMidPairs += ll_choose2(sameSlopeCount);
                p = q;
            }

            totalParallelograms += (pairs - badMidPairs);
        }

        i = j;
    }

    free(segs);
    return (int)(totalBasePairs - totalParallelograms);
}