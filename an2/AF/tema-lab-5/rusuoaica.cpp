#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

#define NMAX 100001
#define MMAX 400004

int sef[NMAX];
int rez1[NMAX];
int rez2[NMAX];

struct muchie {
    int m1;
    int m2;
    int cost;
} much[MMAX];

bool cmp(const muchie& a, const muchie& b) {
    return a.cost < b.cost;
}

int find(int i) {
    if (sef[i] == i) {
        return i;
    }
    
    return sef[i] = find(sef[i]);
}
 
void uneste(int i, int j) {
    int sefi, sefj;
    
    sefi = find(i);
    sefj = find(j);
    
    sef[sefj] = sefi;
}

int main() {
    ifstream fin("rusuoaica.in");
    ofstream fout("rusuoaica.out");
    
    int n, i, a, m, x, y, c, nr, total, pay;

    fin >> n >> m >> a;

    for (i=1; i<=n; i++) {
        sef[i] = i;
    }

    total = 0;
    for (i=0; i<m; i++) {
        fin >> x >> y >> c;
        much[i].m1 = x;
        much[i].m2 = y;
        much[i].cost = c;
        total += c;
    }  
    
    sort(much, much+m, cmp);

    pay = -total;
    nr = 0;
    for (i=0; i<m && much[i].cost <= a; i++) {
        x = much[i].m1;
        y = much[i].m2;
        if (find(x)!=find(y)) {
            uneste(x, y);
            pay += 2*much[i].cost;
            nr++;
        }
    }

    pay += a * (n-nr-1);

    fout << pay << '\n';

    fin.close();
    fout.close();
    return 0;
}