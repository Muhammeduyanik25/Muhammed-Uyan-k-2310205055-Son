#include <stdio.h>

#define MAX 20

void initMatrix(int mat[][MAX], int n) {
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            mat[i][j] = 0;
}

void createUnweightedUndirected(int mat[][MAX], int *n) {
    int m;
    int i;
    int u, v;

    printf("Dugum sayisini giriniz (n): ");
    scanf("%d", n);  

    printf("Kenar sayisini giriniz (m): ");
    scanf("%d", &m);

    initMatrix(mat, *n);

    printf("Her kenar icin u v seklinde giris yapiniz (0..%d):\n", *n - 1);
    for (i = 0; i < m; i++) {
        printf("%d. kenar (u v): ", i + 1);
        scanf("%d %d", &u, &v); //0 1 

        if (u < 0 || u >= *n || v < 0 || v >= *n) {
            printf("Gecersiz dugum numarasi! Bu kenar atlandi.\n");
            continue;
        }

        mat[u][v] = 1;
        mat[v][u] = 1; // yonssuz oldugu icin simetrik
    }
}

void createWeightedDirected(int mat[][MAX], int *n) {
    int m;
    int i;
    int u, v, w;

    printf("Dugum sayisini giriniz (n): ");
    scanf("%d", n);

    printf("Kenar sayisini giriniz (m): ");
    scanf("%d", &m);

    initMatrix(mat, *n);

    printf("Her kenar icin u v w (agirlik) seklinde giris yapiniz (0..%d):\n", *n - 1);
    for (i = 0; i < m; i++) {
        printf("%d. kenar (u v w): ", i + 1);
        scanf("%d %d %d", &u, &v, &w);

        if (u < 0 || u >= *n || v < 0 || v >= *n) {
            printf("Gecersiz dugum numarasi! Bu kenar atlandi.\n");
            continue;
        }

        mat[u][v] = w;  // yonlu ve agirlikli
    }
}

void printMatrix(int mat[][MAX], int n) {
    int i, j;

    printf("   ");
    for (i = 0; i < n; i++)
        printf("%3d", i);
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("%3d", i);
        for (j = 0; j < n; j++) {
            printf("%3d", mat[i][j]);
        }
        printf("\n");
    }
}

// Yonsuz, agirliksiz graf icin derece
int degreeUndirected(int mat[][MAX], int n, int v) {
    int i;
    int degree = 0;
    for (i = 0; i < n; i++) {
        if (mat[v][i] != 0)
            degree++;
    }
    return degree;
}

// Yonlu, agirlikli graf icin in-degree ve out-degree
void degreeDirected(int mat[][MAX], int n, int v, int *indeg, int *outdeg) {
    int i;
    *indeg = 0;
    *outdeg = 0;

    // out-degree: v satirinda 0 olmayan degerler
    for (i = 0; i < n; i++) {
        if (mat[v][i] != 0)
            (*outdeg)++;
    }

    // in-degree: v sutununda 0 olmayan degerler
    for (i = 0; i < n; i++) {
        if (mat[i][v] != 0)
            (*indeg)++;
    }
}

int main() {
    int unweightedMatrix[MAX][MAX];
    int weightedMatrix[MAX][MAX];

    int n1 = 0;  // agirliksiz yonsuz graf dugum sayisi
    int n2 = 0;  // agirlikli yonlu graf dugum sayisi

    int choice;
    int v;
    int indeg, outdeg;

    do {
        printf("\n=== GRAF LAB MENUSU ===\n");
        printf("1) Agirliksiz, yonsuz graf olustur\n");
        printf("2) Agirlikli, yonlu graf olustur\n");
        printf("3) Komsoluk matrisini yazdir\n");
        printf("4) Derece hesapla\n");
        printf("5) Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createUnweightedUndirected(unweightedMatrix, &n1);
                break;

            case 2:
                createWeightedDirected(weightedMatrix, &n2);
                break;

            case 3: {
                int secim;
                printf("Hangi matris? (1: agirliksiz, 2: agirlikli): ");
                scanf("%d", &secim);
                if (secim == 1 && n1 > 0)
                    printMatrix(unweightedMatrix, n1);
                else if (secim == 2 && n2 > 0)
                    printMatrix(weightedMatrix, n2);
                else
                    printf("Once ilgili graflardan birini olusturmalisiniz.\n");
                break;
            }

            case 4: {
                int secim;
                printf("Hangi graf icin derece? (1: agirliksiz-yonsuz, 2: agirlikli-yonlu): ");
                scanf("%d", &secim);

                if (secim == 1) {
                    if (n1 == 0) {
                        printf("Once agirliksiz-yonsuz graf olusturmalisiniz.\n");
                        break;
                    }
                    printf("Dugum numarasini giriniz (0..%d): ", n1 - 1);
                    scanf("%d", &v);
                    if (v < 0 || v >= n1) {
                        printf("Gecersiz dugum.\n");
                        break;
                    }
                    int d = degreeUndirected(unweightedMatrix, n1, v);
                    printf("%d dugumunun derecesi: %d\n", v, d);
                } else if (secim == 2) {
                    if (n2 == 0) {
                        printf("Once agirlikli-yonlu graf olusturmalisiniz.\n");
                        break;
                    }
                    printf("Dugum numarasini giriniz (0..%d): ", n2 - 1);
                    scanf("%d", &v);
                    if (v < 0 || v >= n2) {
                        printf("Gecersiz dugum.\n");
                        break;
                    }
                    degreeDirected(weightedMatrix, n2, v, &indeg, &outdeg);
                    printf("%d dugumunun in-degree: %d, out-degree: %d\n", v, indeg, outdeg);
                } else {
                    printf("Gecersiz secim.\n");
                }
                break;
            }

            case 5:
                printf("Programdan cikiliyor...\n");
                break;

            default:
                printf("Gecersiz secim!\n");
        }

    } while (choice != 5);

    return 0;
}
