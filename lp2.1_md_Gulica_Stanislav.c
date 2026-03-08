/*
  Lucrarea de laborator nr. 2
  Tema: Algoritmul de cautare in adancime si largime
  Student: Gulica Stanislav

  Fisier: lp2_md_Gulica_Stanislav.c
*/

#include <stdio.h>
#include <stdlib.h>

#define MAXN 100

int n = 0;                        /* numar de varfuri */
int a[MAXN + 1][MAXN + 1];        /* matrice de adiacenta */
char graphName[100] = "Niciun graf incarcat";

/* ===================== UTILITARE GRAF ===================== */

void clearGraph(int N) {
    n = N;
    for (int i = 1; i <= MAXN; i++) {
        for (int j = 1; j <= MAXN; j++) {
            a[i][j] = 0;
        }
    }
}

void addEdge(int u, int v) {
    if (u >= 1 && u <= n && v >= 1 && v <= n) {
        a[u][v] = 1;
    }
}

void printAdjList() {
    if (n == 0) {
        printf("\nNu exista graf incarcat.\n");
        return;
    }

    printf("\n===== LISTA DE ADIACENTA =====\n");
    printf("Graful curent: %s\n", graphName);
    for (int i = 1; i <= n; i++) {
        printf("%d: ", i);
        int ok = 0;
        for (int j = 1; j <= n; j++) {
            if (a[i][j]) {
                printf("%d ", j);
                ok = 1;
            }
        }
        if (!ok) {
            printf("-");
        }
        printf("\n");
    }
}

/* ===================== INCARCARE VARIANTE ===================== */

void loadTreeVariant15() {
    clearGraph(19);

    /* Arborele din imagine */
    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(1, 4);

    addEdge(2, 5);
    addEdge(2, 6);

    addEdge(5, 10);

    addEdge(6, 11);
    addEdge(6, 12);

    addEdge(4, 7);
    addEdge(4, 8);
    addEdge(4, 9);

    addEdge(7, 13);
    addEdge(7, 14);
    addEdge(7, 15);

    addEdge(8, 16);

    addEdge(9, 17);

    addEdge(17, 18);
    addEdge(17, 19);

    snprintf(graphName, sizeof(graphName), "Arbore varianta 15");
    printf("\nArborele variantei 15 a fost incarcat.\n");
}

void loadArbitraryGraphVariant15() {
    clearGraph(10);

    /* Graful arbitrar orientat din imagine */
    addEdge(1, 2);

    addEdge(2, 3);
    addEdge(2, 7);
    addEdge(2, 8);

    addEdge(3, 6);

    addEdge(4, 3);
    addEdge(4, 9);

    addEdge(5, 4);

    addEdge(7, 4);
    addEdge(7, 6);

    addEdge(8, 1);
    addEdge(8, 3);
    addEdge(8, 7);
    addEdge(8, 9);

    addEdge(9, 5);
    addEdge(9, 10);

    addEdge(10, 4);
    addEdge(10, 10);  /* bucla */

    snprintf(graphName, sizeof(graphName), "Graf arbitrar varianta 15");
    printf("\nGraful arbitrar al variantei 15 a fost incarcat.\n");
}

void readManualGraph() {
    int m, u, v, orientat;

    printf("\nIntrodu numarul de varfuri n = ");
    scanf("%d", &n);

    clearGraph(n);

    printf("Graful este orientat? (1 = da, 0 = nu): ");
    scanf("%d", &orientat);

    printf("Introdu numarul de muchii/arce m = ");
    scanf("%d", &m);

    printf("Introdu pe fiecare linie cate o pereche u v:\n");
    for (int i = 1; i <= m; i++) {
        scanf("%d %d", &u, &v);
        addEdge(u, v);
        if (!orientat) {
            addEdge(v, u);
        }
    }

    snprintf(graphName, sizeof(graphName), "Graf introdus manual");
    printf("\nGraful a fost introdus cu succes.\n");
}

/* ===================== DFS ===================== */
/* DFS iterativ cu stiva, conform ideii din curs */

void DFS(int start) {
    if (n == 0) {
        printf("\nNu exista graf incarcat.\n");
        return;
    }
    if (start < 1 || start > n) {
        printf("\nVarf de start invalid.\n");
        return;
    }

    int stack[MAXN + 1];
    int top = 0;
    int visited[MAXN + 1] = {0};

    stack[top++] = start;

    printf("\n===== PARCURGERE DFS =====\n");
    printf("Start: %d\n", start);
    printf("Ordinea vizitarii: ");

    while (top > 0) {
        int u = stack[--top];

        if (!visited[u]) {
            visited[u] = 1;
            printf("%d ", u);

            /* Pentru a vizita in ordine crescatoare,
               introducem in stiva vecinii in ordine descrescatoare */
            for (int v = n; v >= 1; v--) {
                if (a[u][v] && !visited[v]) {
                    stack[top++] = v;
                }
            }
        }
    }
    printf("\n");
}

/* ===================== BFS ===================== */
/* BFS cu coada, conform ideii din curs */

void BFS(int start) {
    if (n == 0) {
        printf("\nNu exista graf incarcat.\n");
        return;
    }
    if (start < 1 || start > n) {
        printf("\nVarf de start invalid.\n");
        return;
    }

    int q[MAXN + 1];
    int left = 0, right = 0;
    int visited[MAXN + 1] = {0};

    q[right++] = start;
    visited[start] = 1;

    printf("\n===== PARCURGERE BFS =====\n");
    printf("Start: %d\n", start);
    printf("Ordinea vizitarii: ");

    while (left < right) {
        int u = q[left++];
        printf("%d ", u);

        for (int v = 1; v <= n; v++) {
            if (a[u][v] && !visited[v]) {
                visited[v] = 1;
                q[right++] = v;
            }
        }
    }
    printf("\n");
}

/* ===================== MENIU ===================== */

void menu() {
    printf("\n========================================\n");
    printf(" LABORATORUL 2 - DFS / BFS\n");
    printf(" Graful curent: %s\n", graphName);
    printf("========================================\n");
    printf("1. Incarca arbore varianta 15\n");
    printf("2. Incarca graf arbitrar varianta 15\n");
    printf("3. Introdu graf manual\n");
    printf("4. Afiseaza lista de adiacenta\n");
    printf("5. Parcurgere DFS(adancime)\n");
    printf("6. Parcurgere BFS(largime)\n");
    printf("0. Iesire\n");
    printf("Alege optiunea: ");
}

int main() {
    int op, start;

    do {
        menu();
        scanf("%d", &op);

        switch (op) {
            case 1:
                loadTreeVariant15();
                break;

            case 2:
                loadArbitraryGraphVariant15();
                break;

            case 3:
                readManualGraph();
                break;

            case 4:
                printAdjList();
                break;

            case 5:
                printf("Introdu varful de start pentru DFS: ");
                scanf("%d", &start);
                DFS(start);
                break;

            case 6:
                printf("Introdu varful de start pentru BFS: ");
                scanf("%d", &start);
                BFS(start);
                break;

            case 0:
                printf("\nProgram inchis.\n");
                break;

            default:
                printf("\nOptiune invalida.\n");
        }

    } while (op != 0);

    return 0;
}