#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

#define NMAX 101
#define MMAX 5005
#define INF 1000000001


int reach[NMAX][NMAX];
int viz[NMAX];

int prevask[NMAX];

int n;

bool glue(int nod) {
    int nou;

    if (viz[nod]==1) {
        return false;
    }

    viz[nod] = 1;
    for (nou=1; nou<=n; nou++) {
        if (reach[nod][nou] == 1) {
            if (prevask[nou] == 0) {
                prevask[nou] = nod;
                return true;
            } 
            if (glue(prevask[nou])) {
                prevask[nou] = nod;
                return true;
            }
        }
    }
    return false;
}

int main() {    
    ifstream fin("drumuri2.in");
    ofstream fout("drumuri2.out");

    int i, m, x, y, z, rez, nod;

    fin >> n >> m;

    for (i=0; i<m; i++) {
        fin >> x >> y;
        reach[x][y] = 1;
    }

    for (y=1; y<=n; y++) {
        for (x=1; x<=n; x++) {
            for (z=1; z<=n; z++) {
                if (reach[x][y]==1 && reach[y][z]==1) {
                    reach[x][z] = 1;
                }
            }
        }
    }

    rez = n;
    for (nod=1; nod<=n; nod++) {
        for (i=1; i<=n; i++) {
            viz[i] = 0;
        }
        if (glue(nod)) {
            rez--;
        }
    }

    fout << rez;

    
    fin.close();
    fout.close();
    return 0;
}