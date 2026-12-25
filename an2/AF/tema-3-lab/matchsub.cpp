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

unordered_map<string, int> enc;

unordered_map<int, vector<int>> graf;
unordered_map<int, vector<int>> idx;
unordered_map<int, int> deg;

vector<int> lant;

int a[NMAX];
int b[NMAX];
int viz[NMAX];

string s[NMAX];

int n, c;

void euler(int nod) {
    int nou, idxop;
    while (graf[nod].size() > 0) {
        nou = graf[nod].back();
        idxop = idx[nod].back();
        graf[nod].pop_back();
        idx[nod].pop_back();
        euler(nou);
        lant.push_back(idxop);
    }   
}

int nrs;
int encode(string s) {
    if (enc.find(s) == enc.end()) {
        nrs++;
        enc[s] = nrs;
    }
    return enc[s];
}


int start;
bool merge(int nod) {
    if (nod==start) {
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
    int n, k, i, ok;

    cin >> n >> k;

    for (i=0; i<n; i++) {
        cin >> s[i];
        a[i] = encode(s[i].substr(0, k-1));
        b[i] = encode(s[i].substr(1, k-1));
        graf[a[i]].push_back(b[i]);
        idx[a[i]].push_back(i);
        deg[a[i]]--;
        deg[b[i]]++;
    }

    start = a[0];
    for (i=0; i<n; i++) {
        if (deg[a[i]]==-1) {
            start = a[i];
        }
    }

    ok = 0;
    for (i=0; i<n && ok==0; i++) {
        if (!merge(a[i]) || !merge(b[i])) {
            ok = 1;
        }
    }

    if (ok==0) {
        euler(start);
        if (lant.size() < n) {
            ok = 1;
        }
    }

    if (ok==1) {
        cout << "-1\n";
    } else {
        cout << s[lant[n-1]].substr(0, k-1);
        for (i=n-1; i>=0; i--) {
            cout << s[lant[i]][k-1];
        }
        cout << "\n";
    }

    
    return 0;
}