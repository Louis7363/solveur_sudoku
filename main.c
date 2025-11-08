#include <stdio.h>
#include <stdbool.h>
int to_set (int n) {
    if (n == -1)
        return 0;
    return 1<<n;
}

bool full (int s) {
    return s == 511;
}

int line(int m[9][9], int l) {
    int somme=0;
    for (int i = 0; i<9; i++) {
        somme += to_set(m[l][i]);
    }
    return somme;
}

int column(int m[9][9], int c) {
    int somme=0;
    for (int i = 0; i<9; i++) {
        somme += to_set(m[i][c]);
    }
    return somme;
}
int square(int m[9][9], int s) {
    int column = (s%3)*3;
    int ligne = (s/3)*3;
    int somme = 0;
    for (int i = column; i< column+3; i++) {

        for (int j = ligne; j< ligne+3; j++) {
            somme += to_set(m[j][i]);
        }
    }
    return somme;
}
bool valid (int m[9][9]) {
    bool valid = true;
    for(int i = 0; i< 9; i++) {
        valid = valid && full(line(m,i));
        valid = valid && full(column(m,i));
        valid = valid && full(square(m,i));
    }
    return valid;
}

bool backtrack(int m[9][9], int i, int j) {
            if (i>8) {
                for (int i=0;i<9;i++) {
                    for (int j=0; j<9;j++) {
                        printf("%d ",m[i][j]);
                    }
                }
                return true;
            }
            if (m[i][j] != -1)
                return backtrack(m, i + j/8, (j + 1)%9);
            int ligne = line(m,i);
            int colonne = column(m,j);
            int carre = square(m, 3*(i/3) + j/3);
            int interdit = (ligne|colonne|carre);
            for (int k=0; k<9;k++) {
                if ((to_set(k) & interdit) == 0) {
                    m[i][j] = k;
                    if (backtrack(m, i + j/8, (j + 1)%9))
                        return true;

                    m[i][j] = -1;
                }
            }
            return false;
        }




int main(void) {
    int m_ex[9][9] = {
        { -1,-1, 7, -1, 2, -1, -1, -1, 0 },
        { 1, -1, 2, 3, -1, -1, -1, -1, -1 },
        { -1, -1, -1, -1, 1,-1, -1, -1, -1 },
        { -1, -1, -1, -1, 5, 3, -1, 0, -1 },
        { -1, -1, -1, -1, -1, -1, 1, 2, 7 },
        { -1, -1, -1, -1, -1, 6, -1, 3, -1 },
        {3, -1, -1, -1, -1, -1, -1, -1, 4 },
        { -1, 0, -1, -1, -1, -1, 7, -1, -1 },
        { -1, 5, -1, 4, -1, 8, -1, -1, -1 }
    };
   

    backtrack(m_ex,0,0);

    return 0;
}
