#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <iomanip>

using namespace std;

#define NMAX 17
#define INF 1000000001

double min(double a, double b) {
    if (a<b) {
        return a;
    }
    return b;
}


double dp[1<<(NMAX-1)][NMAX][2]; /// al doilea param e ult segm la care ne uitam, 0 sau 1 in functie de la ce capat ajungem dupa ce il parcurgem
double x[NMAX][2];
double y[NMAX][2];
double dist[NMAX][2][NMAX][2];

int main() {
    ifstream fin("seg.in");
    ofstream fout("seg.out");
    fout << fixed << setprecision(6);
    
    int n, t, tt, a, b, i, k, j, mask, newmask;
    double dx, dy, rez;

    fin >> t;
    for (tt=0; tt<t; tt++) {
        fin >> n;
        for (i=0; i<n; i++) {
            fin >> x[i][0] >> y[i][0] >> x[i][1] >> y[i][1];
        }

        for (i=0; i<n; i++) {
            for (a=0; a<2; a++) {
                for (j=0; j<n; j++) {
                    for (b=0; b<2; b++) {
                        dx = x[i][a] - x[j][b];
                        dy = y[i][a] - y[j][b];
                        dist[i][a][j][b] = sqrt(dx*dx + dy*dy);
                    }
                }
            }
        }

        for (mask=0; mask<=(1<<(n-1))-1; mask++) {
            for (j=0; j<n; j++) {
                dp[mask][j][0] = INF;
                dp[mask][j][1] = INF;
            }
        }

        dp[0][n-1][1] = 0;
        for (mask=0; mask<(1<<(n-1))-1; mask++) {
            for (j=0; j<n-1; j++) {
                if ((mask & (1<<j)) == 0) { 
                    newmask = mask | (1<<j);
                    for (i=0; i<n; i++) {
                        for (a=0; a<2; a++) {
                            dp[newmask][j][1] = min(dp[newmask][j][1], dp[mask][i][a] + dist[i][a][j][0]);
                            dp[newmask][j][0] = min(dp[newmask][j][0], dp[mask][i][a] + dist[i][a][j][1]);
                        }
                    }

                } 
            }
        }

        rez = INF;
        for (i=0; i<n; i++) {
            for (a=0; a<2; a++) {
                rez = min(rez, dp[(1<<(n-1))-1][i][a] + dist[i][a][n-1][0]);
            }
        }
        fout << rez << "\n";
    }
    
    fin.close();
    fout.close();
    return 0;
}