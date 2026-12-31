#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

#define NMAX 101
#define MMAX 150002
#define INF 1000000001

int din[NMAX];
int dout[NMAX];

int graf[NMAX][NMAX];

int main() {    
    ifstream fin("harta.in");
    ofstream fout("harta.out");

    int j, i, m, maxin, maxout, nodin, nodout, nr;
    int n, sum;

    fin >> n;

    sum = 0;
    for (i=1; i<=n; i++) {
        fin >> dout[i] >> din[i];

        sum += din[i];
        sum += dout[i];
    }

    m = sum/2;
    
    nr = 0;
    nodin = 1;
    while (nr < m) {
        while (din[nodin] == 0) {    
            nodin++;
        }

        maxout = -1;
        nodout = -1;
        for (i=1; i<=n; i++) {
            if (graf[i][nodin]==0 && i!=nodin) {
                if (maxout < dout[i] || (maxout==dout[i] && din[i]>din[nodout])) {
                    maxout = dout[i];
                    nodout = i;
                }
            }
        }

        graf[nodout][nodin] = 1;
        din[nodin]--;
        dout[nodout]--;
        nr++;
    }

    fout << m << '\n';
    for (i=1; i<=n; i++) {
        for (j=1; j<=n; j++) {
            if (graf[i][j]==1) {
                fout << i << ' ' << j << '\n';
            }
        }
    }
    
    fin.close();
    fout.close();
    return 0;
}