#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

#define NMAX 1000001

int nxt[NMAX];

int find(int x) {
    int dr, aux;
    dr = x;
    while (nxt[dr] != dr) {
        dr = nxt[dr];
    }
    while (nxt[x]!=dr) {
        aux = nxt[x];
        nxt[x] = dr;
        x = aux;
    }
    return dr;
}
 
int a[NMAX];
int b[NMAX];
int c[NMAX];

int cul[NMAX];

int main() {
    ifstream fin("curcubeu.in");
    ofstream fout("curcubeu.out");
    
    int n, i, st, dr, x;

    fin >> n;

    for (i=1; i<=n; i++) {
        nxt[i] = i;
    }

    fin >> a[1] >> b[1] >> c[1];
    for (i=2; i<=n-1; i++) {
        a[i] = (1LL*a[i-1]*i)%n;
        b[i] = (1LL*b[i-1]*i)%n;
        c[i] = (1LL*c[i-1]*i)%n;
    }

    for (i=n-1; i>=1; i--) {
        st = min(a[i], b[i]);
        dr = max(a[i], b[i]);

        x = find(st);
        while (x <= dr) {
            cul[x] = c[i];
            nxt[x] = x+1;
            x = find(x+1);
        }
    }

    for (i=1; i<=n-1; i++) {
        fout << cul[i] << '\n';
    }

    fin.close();
    fout.close();
    return 0;
}