#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <vector>
#include <unordered_map>

using namespace std;

#define NMAX 100001
#define INF 1000000001

unordered_map<int, vector<int>> graf;
unordered_map<int, vector<int>> idx;
unordered_map<int, int> deg;

vector<int> lant;

int a[NMAX];
int b[NMAX];
int w[NMAX];
int viz[NMAX];

int n, c;
int nrf;
int lastfail;

void euler(int nod) {
    int nou, idxop, i;
    while (graf[nod].size() > 0) {
        nou = graf[nod].back();
        idxop = idx[nod].back();
        graf[nod].pop_back();
        idx[nod].pop_back();
        euler(nou);
        lant.push_back(idxop);
    }   

    if (nrf > 0 && nod != lastfail) {
        lastfail = nod;
        for (i=0; i<n; i++) {
            if (w[i]==0 && a[i]!=nod && viz[i]==0) {
                viz[i] = 1;
                lant.push_back(i+1);
                nrf--;
            }
        }
    }
}

bool merge(int nod) {
    if (nod==c) {
        if (deg[nod]==0 || deg[nod]==-1) {
            return true;
        }
    }
    if (deg[nod]==0 || deg[nod]==1) {
        return true;
    }
    return false;
}

int main() {    
    int j, i, m, ok;
    int newdist, rez;

    cin >> n >> c;

    nrf = 0;
    for (i=0; i<n; i++) {
        cin >> a[i] >> b[i] >> w[i];
        if (w[i]==1) {
            graf[a[i]].push_back(b[i]);
            idx[a[i]].push_back(i+1);
            deg[a[i]]--;
            deg[b[i]]++;
            m++;
        } else {
            nrf++;
        }
        
    }

    ok = 0;
    for (i=0; i<n && ok==0; i++) {
        if (w[i]==1) {
            if (!merge(a[i]) || !merge(b[i])) {
                ok = 1;
            }
        }
    }

    if (ok==0) {
        lastfail = -1;
        euler(c);
        if (lant.size() < n) {    
            ok = 1;
        }
    }

    if (ok==1) {
        cout << "No\n";
    } else {
        cout << "Yes\n";
        for (i=n-1; i>=0; i--) {
            cout << lant[i] << " ";
        }
        cout << "\n";
    }
    
    return 0;
}