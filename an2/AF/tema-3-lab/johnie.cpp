#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

#define NMAX 50005
#define MMAX 150002
#define INF 1000000001

vector<int> graf[NMAX];
vector<int> idx[NMAX];

int deg[NMAX];
int lant[2*NMAX];
int nrl;

vector<int> bar0;

int a[MMAX];
int b[MMAX];
int viz[MMAX];

int n, m, nre;

void euler(int nod) {
    int nr;
    while (graf[nod].size() > 0) {
        nr = graf[nod].back();
        graf[nod].pop_back();
        if (viz[nr]==0) {
            viz[nr] = 1;
            euler(a[nr] + b[nr] - nod);     
        }
    }
    lant[nrl] = nod;
    nrl++;
}

int main() {    
    ifstream fin("johnie.in");
    ofstream fout("johnie.out");

    int j, i, m, ok, x, y, nr0, min0, last0;
    int newdist, rez;

    fin >> n >> m;

    for (i=0; i<m; i++) {
        fin >> a[i] >> b[i];
        graf[a[i]].push_back(i);
        graf[b[i]].push_back(i);
        deg[a[i]]++;
        deg[b[i]]++;
    }

    nre = m;
    for (i=1; i<=n; i++) {
        if (deg[i]%2==1) {
            nre++;
            a[nre] = 0;
            b[nre] = i;
            graf[0].push_back(nre);
            graf[i].push_back(nre);
        }
    }

    for (i=0; i<=n; i++) {
        if (graf[i].size() > 0) {
            euler(i);
            lant[nrl] = 0;
            nrl++;
        }
    }

    bar0.push_back(-1);
    for (i=0; i<nrl; i++) {
        if (lant[i]==0) {
            bar0.push_back(i);
        }
    }

    nr0 = 0;
    for (i=0; i<bar0.size()-1; i++) {
        if (bar0[i+1] - bar0[i] > 1) {
            nr0++;
        }
    }

    fout << nr0 << '\n';
    for (i=0; i<bar0.size()-1; i++) {
        if (bar0[i+1] - bar0[i] > 1) {
            fout << bar0[i+1] - bar0[i] - 1;
            for (j=bar0[i]+1; j<bar0[i+1]; j++) {
                fout << ' ' << lant[j];
            }
            fout << '\n';
        }
    }
    
    fin.close();
    fout.close();
    return 0;
}