#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>

using namespace std;

#define NMAX 50005
#define INF 1000000001
#define MOD 104659
#define EPS 1e-9

vector<int> graf[NMAX];
vector<double> cost[NMAX];

int pops[NMAX]; /// father
int nr[NMAX];
double d[NMAX];
int sel[NMAX];

int main() {
    ifstream fin("dmin.in");
    ofstream fout("dmin.out");
    
    int  n, m, s, i, x, y, c, nod, nou;
    double newdist;

    fin >> n >> m;

    for (i=0; i<m; i++) {
        fin >> x >> y >> c;
        graf[x].push_back(y);
        cost[x].push_back(log(c));
        graf[y].push_back(x);
        cost[y].push_back(log(c));
    }

    for (i=1; i<=n; i++) {
        d[i] = INF;
        pops[i] = 0;
        sel[i] = 0;
    }

    priority_queue<pair<double, int>> q;

    s = 1;
    d[s] = 0;
    nr[s] = 1;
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
                if (d[nou] - EPS > newdist) {
                    d[nou] = newdist;
                    pops[nou] = nod;
                    nr[nou] = nr[nod];
                    q.push(make_pair(-d[nou], nou));
                } else if (fabs(d[nou] - newdist) <= EPS) {
                    nr[nou] = (nr[nou] + nr[nod]) % MOD;
                }
            } 
        }
    }

    for (i=2; i<=n; i++) {
        fout << nr[i] << ' ';
    }
    fout << '\n';
    
    fin.close();
    fout.close();
    return 0;
}