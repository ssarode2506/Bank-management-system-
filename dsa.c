#include <stdio.h>
#include <string.h>

#define CAP 100
int T[CAP + 1]; // 1-based indexing

// ---------- Function Declarations ----------
void buildLevelOrder(int L[], int n);
void inorder(int i);
void preorder(int i);
void postorder(int i);
int leafCount(int i);
void ancestors(int i);
int isValid(int idx);

// ---------- Function Definitions ----------

void buildLevelOrder(int L[], int n) {
    for (int i = 1; i <= CAP; i++)
        T[i] = -1;
    for (int i = 1; i <= n && i <= CAP; i++)
        T[i] = L[i - 1];
}

void inorder(int i) {
    if (i > CAP || T[i] == -1) return;
    inorder(2 * i);
    printf("%d ", T[i]);
    inorder(2 * i + 1);
}

void preorder(int i) {
    if (i > CAP || T[i] == -1) return;
    printf("%d ", T[i]);
    preorder(2 * i);
    preorder(2 * i + 1);
}

void postorder(int i) {
    if (i > CAP || T[i] == -1) return;
    postorder(2 * i);
    postorder(2 * i + 1);
    printf("%d ", T[i]);
}

int leafCount(int i) {
    if (i > CAP || T[i] == -1) return 0;
    int left = 2 * i, right = 2 * i + 1;
    if ((left > CAP || T[left] == -1) && (right > CAP || T[right] == -1))
        return 1;
    return leafCount(left) + leafCount(right);
}

void ancestors(int i) {
    int first = 1;
    while (i >= 2) {
        i = i / 2;
        if (T[i] != -1) {
            if (!first) printf(" ");
            printf("%d", T[i]);
            first = 0;
        }
    }
    printf("\n");
}

int isValid(int idx) {
    if (idx >= 1 && idx <= CAP && T[idx] != -1)
        return 1;
    return 0;
}

// ---------- MAIN ----------
int main() {
    int n;
    printf("Enter the capacity of tree (CAP): ");
    scanf("%d", &n);

    int L[n];
    printf("Enter %d elements (use -1 for NULL):\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &L[i]);

    buildLevelOrder(L, n);

    int Q;
    printf("Enter number of queries: ");
    scanf("%d", &Q);
    getchar(); // clear newline after number input

    for (int q = 0; q < Q; q++) {
        char line[50];
        printf("Enter query %d: ", q + 1);
        fgets(line, sizeof(line), stdin);

        // remove trailing newline
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "TRAVERSAL IN", 12) == 0) {
            printf("IN → ");
            inorder(1);
            printf("\n");
        } 
        else if (strncmp(line, "TRAVERSAL PRE", 13) == 0) {
            printf("PRE → ");
            preorder(1);
            printf("\n");
        } 
        else if (strncmp(line, "TRAVERSAL POST", 14) == 0) {
            printf("POST → ");
            postorder(1);
            printf("\n");
        } 
        else if (strncmp(line, "LEAFCOUNT", 9) == 0) {
            printf("LEAFCOUNT → %d\n", leafCount(1));
        } 
        else if (strncmp(line, "ANCESTORS", 9) == 0) {
            int idx;
            sscanf(line, "ANCESTORS %d", &idx);
            printf("ANCESTORS %d → ", idx);
            ancestors(idx);
        } 
        else if (strncmp(line, "ISVALID", 7) == 0) {
            int idx;
            sscanf(line, "ISVALID %d", &idx);
            printf("ISVALID %d → %s\n", idx, isValid(idx) ? "TRUE" : "FALSE");
        } 
        else {
            printf("Invalid query!\n");
        }
    }

    return 0;
}
1