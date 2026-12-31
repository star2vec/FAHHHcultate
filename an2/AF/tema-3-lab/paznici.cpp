#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

#define NMAX 27
#define INF 1000000001

int a[NMAX][NMAX];
int viz[NMAX];
int covered[NMAX];
int col[NMAX];

int prevask[NMAX];
int without[NMAX];

int n, m;

bool glue(int l) {
    int c;

    if (viz[l]==1) {
        return false;
    }

    viz[l] = 1;
    for (c=1; c<=m; c++) {
        if (a[l][c] == 1) {
            if (prevask[c] == 0) {
                prevask[c] = l;
                return true;
            } 
            if (glue(prevask[c])) {
                prevask[c] = l;
                return true;
            }
        }
    }
    return false;
}

void cover(int l) {
    int c;

    without[l] = 1;
    for (c=1; c<=m; c++) {
        if (a[l][c]==1 && col[c]==0) {
            col[c] = 1;
            if (without[prevask[c]]==0) {
                cover(prevask[c]);
            }
        }
    }
}

int main() {    
    ifstream fin("paznici.in");
    ofstream fout("paznici.out");

    int i, rez, l, c, ll;
    char ch;

    fin >> n >> m;

    for (l=1; l<=n; l++) {
        for (c=1; c<=m; c++) {
            fin >> ch;
            a[l][c] = ch-'0';   
        }
    }

    for (l=1; l<=n; l++) {
        for (ll=1; ll<n; ll++) {
            viz[ll] = 0;
        }
        if (glue(l)) {
            covered[l] = 1;
        }
    }

    for (l=1; l<=n; l++) {
        if (covered[l]==0 && without[l]==0) {
            cover(l);
        }
    }

    for (l=1; l<=n; l++) {
        if (without[l]==0) {
            fout << char('A'+l-1);
        }
    }
    for (c=1; c<=m; c++) {
        if (col[c] == 1) {
            fout << char('a'+c-1);
        } 
    }
    
    fin.close();
    fout.close();
    return 0;
}