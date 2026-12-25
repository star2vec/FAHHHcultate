#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>

using namespace std;

#define NMAX 2002
#define MMAX 10001
#define KMAX 16
#define INF 1000000001

vector<int> graf[NMAX];
vector<int> cost[NMAX];

int d[NMAX];

int dc[KMAX][KMAX];
int d1[KMAX];
int dn[KMAX];
int dp[1<<KMAX][KMAX];
int sel[NMAX];

int c[KMAX];

int n, m;

void dijkstra(int s) {
    int i, nod, nou, newdist;
    for (i=1; i<=n; i++) {
        d[i] = INF;
        sel[i] = 0;
    }

    priority_queue<pair<int, int>> q;

    d[s] = 0;
    q.push(make_pair(-d[s], s));
    while (!q.empty()) {
        nod = q.top().second;
        q.pop();
        if (sel[nod]==1) {
            continue;
        }
        sel[nod] = 1;

        for (i=0; i<graf[nod].size(); i++) {
            nou = graf[nod][i];
            if (sel[nou]==0) {
                newdist = d[nod] + cost[nod][i];
                if (d[nou] >= newdist) {
                    d[nou] = newdist;
                    q.push(make_pair(-d[nou], nou));
                } 
            } 
        }
    }
}

int main() {
    ifstream fin("ubuntzei.in");
    ofstream fout("ubuntzei.out");
    
    int s, i, x, y, nod, nou, z, k, j, mask;
    int newdist, rez;

    fin >> n >> m;

    fin >> k;
    for (i=0; i<k; i++) {
        fin >> c[i];
    }

    for (i=0; i<m; i++) {
        fin >> x >> y >> z;
        graf[x].push_back(y);
        cost[x].push_back(z);
        graf[y].push_back(x);
        cost[y].push_back(z);
    }

    dijkstra(1);
    if (k==0) {
        fout << d[n] << "\n";
    } else {
        for (i=0; i<k; i++) {
            d1[i] = d[c[i]];
        }

        for (i=0; i<k; i++) {
            dijkstra(c[i]);
            for (j=0; j<k; j++) {
                dc[i][j] = d[c[j]];
            }
            dn[i] = d[n];
        }

        for (mask=0; mask<(1<<k); mask++) {
            for (i=0; i<k; i++) {
                dp[mask][i] = INF;
            }
        }
        for (i=0; i<k; i++) {
            dp[1<<i][i] = d1[i];
        }
        for (mask=0; mask<(1<<k); mask++) {
            for (i=0; i<k; i++) {
                if (dp[mask][i] < INF) {
                    for (j=0; j<k; j++) {
                        if ((mask & (1<<j)) == 0) {
                            dp[mask|(1<<j)][j] = min(dp[mask|(1<<j)][j], dp[mask][i]+dc[i][j]);
                        }
                    }
                }
            }
        }

        rez = INF;
        for (i=0; i<k; i++) {
            if (rez > dp[(1<<k)-1][i] + dn[i]) {
                rez = dp[(1<<k)-1][i] + dn[i];
            }
        }
        fout << rez << '\n';
    }
    
    fin.close();
    fout.close();
    return 0;
}