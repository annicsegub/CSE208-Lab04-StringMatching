#include <stdio.h>
#include <string.h>

#define MAXN 2000010

char seq[MAXN], pat[MAXN], text[2 * MAXN];
int lps[MAXN];
int res[MAXN];

void buildLPS(const char *p, int m) {
    lps[0] = 0;
    int len = 0;
    for (int i = 1; i < m; ) {
        if (p[i] == p[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];           
        } else {
            lps[i++] = 0;
        }
    }
}

int kmpSearch(const char *t, int n, const char *p, int m) {
    int count = 0, j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j])
            j = lps[j - 1];
        if (t[i] == p[j])
            j++;
        if (j == m) {
            res[count++] = i - m + 1;
            j = lps[j - 1];                
        }
    }
    return count;
}

void printResult(const char *label, int count) {
    printf("%s", label);
    if (count == 0) { printf("Not Found\n"); return; }
    for (int i = 0; i < count; i++) {
        printf("%d", res[i]);
        if (i < count - 1) printf(" ");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen(argc > 1 ? argv[1] : "input.txt", "r");
    if (!fp) fp = stdin;                  

    fscanf(fp, "%s", seq);
    fscanf(fp, "%s", pat);
    if (fp != stdin) fclose(fp);

    int n = (int)strlen(seq);
    int m = (int)strlen(pat);

    buildLPS(pat, m);

    int cnt = kmpSearch(seq, n, pat, m);
    printResult("Linear Matching: ", cnt);

    memcpy(text, seq, n);
    memcpy(text + n, seq, m - 1);
    int tlen = n + m - 1;
    cnt = kmpSearch(text, tlen, pat, m);
    printResult("Circular Matching: ", cnt);

    return 0;
}