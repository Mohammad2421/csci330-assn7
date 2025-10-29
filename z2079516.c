/* z2079516.c  (rename 2079516 to your Z-ID)
   Build: gcc -o z2079516 z2079516.c
   Run:   ./z2079516 input.txt
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 4000
#define MAX_LEN   16

/* Ignore punctuation: , . ; ( ) " */
static int is_strip(char c) {
    return (c==','||c=='.'||c==';'||c=='('||c==')'||c=='"');
}

/* Clean word: remove punctuation and lowercase */
static void clean_into(const char *src, char *dst) {
    int j = 0;
    for (int i = 0; src[i] && j < MAX_LEN-1; ++i) {
        unsigned char c = (unsigned char)src[i];
        if (is_strip(c)) continue;
        dst[j++] = (char)tolower(c);
    }
    dst[j] = '\0';
}

/* Swap helper for sorting */
static void swap_str(char a[MAX_LEN], char b[MAX_LEN]) {
    char tmp[MAX_LEN];
    strcpy(tmp, a); strcpy(a, b); strcpy(b, tmp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <input-file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) { perror("cannot open file"); return 1; }

    char stored[MAX_WORDS][MAX_LEN];
    int lenCount[MAX_LEN] = {0};
    int total = 0;
    int longest = 0;

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#') continue;  /* ignore lines starting with # */
        for (char *tok = strtok(line, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n")) {
            char w[MAX_LEN];
            clean_into(tok, w);
            if (w[0] == '\0') continue;

            int L = (int)strlen(w);
            if (L >= MAX_LEN) L = MAX_LEN-1;
            ++lenCount[L];
            if (L > longest) longest = L;

            if (total < MAX_WORDS) strcpy(stored[total++], w);
        }
    }
    fclose(fp);

    /* Find word length that occurs most often */
    int bestLen = 0, bestCnt = 0;
    for (int L = 1; L < MAX_LEN; ++L) {
        if (lenCount[L] > bestCnt || (lenCount[L] == bestCnt && (bestLen == 0 || L < bestLen))) {
            bestLen = L; bestCnt = lenCount[L];
        }
    }

    /* ---- Output section (matches professor’s example) ---- */
    printf("%s contains %d words\n", argv[1], total);
    printf("words of size %d occur the most: %d times\n", bestLen, bestCnt);
    printf("the longest words have %d letters and occur %d times\n", longest, lenCount[longest]);

    /* Collect unique longest words */
    char uniq[MAX_WORDS][MAX_LEN];
    int ucnt = 0;
    for (int i = 0; i < total; ++i) {
        if ((int)strlen(stored[i]) != longest) continue;
        int seen = 0;
        for (int j = 0; j < ucnt; ++j) {
            if (strcmp(stored[i], uniq[j]) == 0) { seen = 1; break; }
        }
        if (!seen) strcpy(uniq[ucnt++], stored[i]);
    }

    /* Sort alphabetically */
    for (int i = 0; i < ucnt-1; ++i)
        for (int j = i+1; j < ucnt; ++j)
            if (strcmp(uniq[i], uniq[j]) > 0) swap_str(uniq[i], uniq[j]);

    /* Print all unique longest words */
    for (int i = 0; i < ucnt; ++i)
        puts(uniq[i]);

    return 0;
}
