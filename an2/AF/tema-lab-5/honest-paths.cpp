#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>

using namespace std;

#define NMAX 500005
#define INF 1e18

vector<int> graf[NMAX];
vector<int> cost[NMAX];

int pops[NMAX]; /// father
long long int d[NMAX];
int sel[NMAX];

long long int wgt[NMAX];
int rez[NMAX];
int ord[NMAX];
int nxt[NMAX];


int main() {
    int  n, m, s, i, x, y, c, nod, nou, maxi, maxnod, now, nr, j;
    long long int newdist;

    cin >> n >> m;

    for (i=0; i<m; i++) {
        cin >> x >> y >> c;
        graf[x].push_back(y);
        cost[x].push_back(c);
        graf[y].push_back(x);
        cost[y].push_back(c);
    }

    for (i=1; i<=n; i++) {
        d[i] = INF;
        pops[i] = 0;
        sel[i] = 0;
    }

    priority_queue<pair<long long int, int>> q;

    s = n;
    d[s] = 0;
    q.push(make_pair(-d[s], s));
    nr = 0;
    while (!q.empty()) {
        nod = q.top().second;
        q.pop();
        if (sel[nod]==1) {
            continue;
        }
        sel[nod] = 1;
        ord[nr] = nod;
        nr++;

        for (i=0; i<graf[nod].size(); i++) {
            nou = graf[nod][i];
            if (sel[nou]==0) {
                newdist = d[nod] + cost[nod][i];
                if (d[nou] > newdist) {
                    d[nou] = newdist;
                    pops[nou] = nod;
                    q.push(make_pair(-d[nou], nou));
                } else if (d[nou] == newdist) {
                    pops[nou] = nod;
                }
            } 
        }
    }

    for (j=0; j<n; j++)  {
        nod = ord[j];
        for (i=0; i<graf[nod].size(); i++) {
            nou = graf[nod][i];
            if (d[nou] > d[nod] && wgt[nod] + cost[nod][i] > wgt[nou]) {
                wgt[nou] = wgt[nod] + cost[nod][i];
                nxt[nou] = nod;
            }
        }
    }

    maxnod = n;
    for (i=1; i<=n; i++) {
        if (wgt[i] > wgt[maxnod]) {
            maxnod = i;
        }
    }

    nr = 0;
    now = maxnod;
    while (now != 0) {
        rez[nr] = now;
        now = nxt[now];
        nr++;
    }

    cout << wgt[maxnod] << ' ' << nr << '\n';
    for (i=0; i<nr; i++) {
        cout << rez[i] << ' ';
    }

    return 0;
}