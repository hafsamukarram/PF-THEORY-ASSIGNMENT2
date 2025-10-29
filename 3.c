#include <stdio.h>

const int R = 3;
const int C = 3;

void U(int (*A)[C], int R, int C);
void Q(int (*A)[C], int R, int C);
void D(int (*A)[C], int R, int C);
void M(int (*A)[C], int R, int C);

int main()
{
    int G[3][3] = {0};
    M(G, R, C);
    return 0;
}

void U(int (*A)[C], int R, int C)
{
    int r, c, f, s;
    printf("Row (0-%d), Col (0-%d): ", R-1, C-1);
    scanf("%d %d", &r, &c);

    if (r < 0 || r >= R || c < 0 || c >= C) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("Flag (0=Power, 1=Overload, 2=Maint): ");
    scanf("%d", &f);
    if (f < 0 || f > 2) {
        printf("Invalid flag.\n");
        return;
    }

    printf("State (1=Set, 0=Clear): ");
    scanf("%d", &s);
    if (s != 0 && s != 1) {
        printf("Invalid state.\n");
        return;
    }

    if (s == 1) {
        A[r][c] |= (1 << f);
    } else {
        A[r][c] &= ~(1 << f);
    }

    printf("Updated (%d, %d).\n", r, c);
}

void Q(int (*A)[C], int R, int C)
{
    int r, c;
    printf("Row (0-%d), Col (0-%d): ", R-1, C-1);
    scanf("%d %d", &r, &c);

    if (r < 0 || r >= R || c < 0 || c >= C) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("\n--- Sector (%d, %d) ---\n", r, c);

    if (A[r][c] & 1) {
        printf("Power: ON\n");
    } else {
        printf("Power: OFF\n");
    }

    if (A[r][c] & 2) {
        printf("Overload: Overloaded\n");
    } else {
        printf("Overload: Normal\n");
    }

    if (A[r][c] & 4) {
        printf("Maintenance: YES\n");
    } else {
        printf("Maintenance: NO\n");
    }
}

void D(int (*A)[C], int R, int C)
{
    int r, c, o, m;
    o = 0;
    m = 0;

    for (r = 0; r < R; r++) {
        for (c = 0; c < C; c++) {
            if (A[r][c] & 2) {
                o++;
            }
            if (A[r][c] & 4) {
                m++;
            }
        }
    }

    printf("Diagnostic:\n");
    printf("Overloaded: %d\n", o);
    printf("Maintenance: %d\n", m);
}

void M(int (*A)[C], int R, int C)
{
    int o;
    while (1) {
        printf("\nMenu\n");
        printf("1. Update\n");
        printf("2. Query\n");
        printf("3. Diagnostic\n");
        printf("4. Exit\n");
        printf("Option: ");

        if (scanf("%d", &o) != 1) {
            printf("Invalid input.\n");
            o = 0;
        }

        switch (o) {
            case 1:
                U(A, R, C);
                break;
            case 2:
                Q(A, R, C);
                break;
            case 3:
                D(A, R, C);
                break;
            case 4:
                return;
            default:
                printf("Invalid option.\n");
        }
    }
}

