#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>

using namespace std;

#define NMAX 50005
#define INF 2000000002

#define MINIMAX 5005

long long int pops[NMAX]; /// father
long long int d[NMAX];
int sel[NMAX];

long long int money[NMAX];
long long int f[MINIMAX];
long long int scraps[NMAX]; /// de la resturi lol


int main() {
    ifstream fin("banuti.in");
    ofstream fout("banuti.out");
    
    int n, i, nr;
    long long int maxd, mini, nod, nou;

    fin >> n;

    mini = INF;
    for (i=0; i<n; i++) {
        fin >> money[i];
        if (mini > money[i]) {
            mini = money[i];
        }
    }

    
    for (i=0; i<n; i++) {
        if (f[money[i]%mini]==0) {
            f[money[i]%mini] = money[i];
        } else {
            if (money[i] < f[money[i]%mini]) {
                f[money[i]%mini] = money[i];
            }
        }
    }
    nr = 0;
    for (i=0; i<mini; i++) {
        if (f[i]!=0) {
            scraps[nr] = f[i];
            nr++;
        }
    }
    n = nr;

    for (i=0; i<mini; i++) {
        d[i] = INF;
        pops[i] = 0;
        sel[i] = 0;
    }

    priority_queue<pair<long long, int>> q;

    d[0] = 0;
    q.push(make_pair(0, 0));
    while (!q.empty()) {
        nod = q.top().second;
        q.pop();
        if (sel[nod]==1) {
            continue;
        }
        sel[nod] = 1;

        for (i=0; i<n; i++) {
            nou = (nod+scraps[i])%mini;
            if (sel[nou] == 0 && d[nod] + scraps[i] < d[nou]) {
                d[nou] = d[nod] + scraps[i];
                q.push(make_pair(-d[nou], nou));
            }
        }
    }

    maxd = 0;
    for (i=0; i<mini; i++) {
        if (d[i] > maxd) {
            maxd = d[i];
        } 
    }

    if (maxd==INF) {
        fout << -1;
    } else {
        fout << maxd - mini;
    }
    
    fin.close();
    fout.close();
    return 0;
}