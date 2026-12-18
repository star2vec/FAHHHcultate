#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>

using namespace std;

#define NMAX 50005
#define INF 1000000001

vector<int> graf[NMAX];
vector<int> cost[NMAX];

int d[NMAX];
int pops[NMAX];
int sel[NMAX];

int main() {
    ifstream fin("camionas.in");
    ofstream fout("camionas.out");
    
    int n, m, g, s, i, x, y, c, nod, nou, nouc;

    fin >> n >> m >> g;

    for (i=0; i<m; i++) {
        fin >> x >> y >> c;
        graf[x].push_back(y);
        graf[y].push_back(x);
        if (c < g) {
            cost[x].push_back(1);
            cost[y].push_back(1);
        } else {
            cost[x].push_back(0);
            cost[y].push_back(0);
        }
    }

    for (i=1; i<=n; i++) {
        d[i] = INF;
        pops[i] = 0;
        sel[i] = 0;
    }

    priority_queue<pair<int, int>> q;

    q.push(make_pair(-d[1], 1));
    d[1] = 0;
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
                if (d[nou] > d[nod] + cost[nod][i]) {
                    d[nou] = d[nod] + cost[nod][i];
                    pops[nou] = nod;
                    q.push(make_pair(-d[nou], nou));
                }
            }
        }
    }

    fout << d[n] << '\n';
    
    fin.close();
    fout.close();
    return 0;
}