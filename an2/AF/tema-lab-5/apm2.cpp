#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>

using namespace std;

#define NMAX 10001
#define MMAX 100001

int sef[NMAX];

struct muchie {
    int m1;
    int m2;
    int cost;
} much[MMAX];

bool cmp(const muchie& a, const muchie& b) {
    return a.cost < b.cost;
}

int find(int i) {
    if (sef[i] == i) {
        return i;
    }
    return sef[i] = find(sef[i]);
}
 
void uneste(int i, int j) {
    int sefi, sefj;
    
    sefi = find(i);
    sefj = find(j);
    
    sef[sefj] = sefi;
}

int viz[NMAX];
int maxx[NMAX];

int father[NMAX];
int cupstr[NMAX];
int depth[NMAX];

vector<int> apm[NMAX];
vector<int> apmc[NMAX];

int main() {
    ifstream fin("apm2.in");
    ofstream fout("apm2.out");
    
    int n, m, q, qq, i, x, y, c, nod, nr, j, nou, maxx, aux;

    fin >> n >> m >> q;
    for (i=1; i<=n; i++) {
        sef[i] = i;
    }
    
    for (i=0; i<m; i++) {
        fin >> x >> y >> c;
        much[i].m1 = x;
        much[i].m2 = y;
        much[i].cost = c;
    }

    sort(much, much+m, cmp);

    nr = 0;
    for (i=0; i<m; i++) {
        x = much[i].m1;
        y = much[i].m2;
        if (find(x)!=find(y)) {
            uneste(x, y);
            apm[x].push_back(y);
            apmc[x].push_back(much[i].cost);
            apm[y].push_back(x);
            apmc[y].push_back(much[i].cost);
            nr++;
        }
    }

    queue<int> qu;
    viz[1] = 1;
    father[1] = 0;
    depth[1] = 0;
    qu.push(1);
    while(!qu.empty()) {
        nod = qu.front();
        qu.pop();
        for (j=0; j<apm[nod].size(); j++) {
            nou = apm[nod][j];
            if (viz[nou]==0) {
                viz[nou] = 1;
                father[nou] = nod;
                depth[nou] = depth[nod]+1;
                cupstr[nou] = apmc[nod][j];
                qu.push(nou);
            }
        }
    }

    for (qq=0; qq<q; qq++) {
        fin >> x >> y;

        maxx = 0;
        while (x!=y) {
            if (depth[x]<depth[y]) {
                aux = x;
                x = y;
                y = aux;
            }
            if (maxx < cupstr[x]) {
                maxx = cupstr[x]; 
            }
            x = father[x];
        }
        
        fout << maxx-1 << '\n';
    }
    
    fin.close();
    fout.close();
    return 0;
}