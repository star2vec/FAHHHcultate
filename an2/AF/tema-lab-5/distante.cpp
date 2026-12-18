#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>

using namespace std;

#define NMAX 50005
#define INF 1000000001

vector<int> graf[NMAX];
vector<int> cost[NMAX];
int dog[NMAX]; /// distante og lmao

int pops[NMAX]; /// father
int d[NMAX];
int sel[NMAX];

int main() {
    ifstream fin("distante.in");
    ofstream fout("distante.out");
    
    int t, tt, n, m, s, i, x, y, c, nod, nou, ok;

    fin >> t;
    for (tt=0; tt<t; tt++) {
        fin >> n >> m >> s;

        for (i=1; i<=n; i++) {
            fin >> dog[i];
            graf[i].clear();
            cost[i].clear();
        }

        for (i=0; i<m; i++) {
            fin >> x >> y >> c;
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

        priority_queue<pair<int, int>> q;

        q.push(make_pair(-d[s], s));
        d[s] = 0;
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

        /*
        for (i=1; i<=n; i++) {
            cout << d[i] << ' ';
        }
        cout << '\n';
        */
        
        ok = 0;
        for (i=1; i<=n && ok==0; i++) {
            if (d[i] != dog[i]) {
                ok = 1;
            }
        }

        if (ok==0) {
            fout << "DA" << '\n';
        } else {
            fout << "NU" << '\n';
        }
    }
    
    fin.close();
    fout.close();
    return 0;
}