#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
using namespace std;

// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// #pragma GCC optimization ("O3")
// #pragma GCC optimization ("unroll-loops")

#define lli long long int 
#define ld long double
#define vi vector<int>
#define vlli vector<lli>
#define vpii vector<pair<int, int>>
#define pb push_back
#define all(__x) __x.begin(),__x.end()

template<typename T> void debug(T _a) {cout << _a << " ";}
template<typename T1, typename T2> void debug(pair<T1, T2> _p) {cout<<"{";debug(_p.first);cout<<": ";debug(_p.second);cout<<"}\n";}
template<typename T> void debug(vector<T> _aa) {for (auto h: _aa) debug(h); cout << endl;}
template<typename T> void debug(deque<T> _aa) {for (auto h: _aa) debug(h); cout << endl;}
template<typename T> void debug(multiset<T> _aa) {for (auto h: _aa) debug(h); cout << endl;}
template<typename T> void debug(set<T> _aa) {for (auto h: _aa) debug(h); cout << endl;}
template<typename T1, typename T2> void debug(map<T1, T2> _mm) {for (auto h: _mm) debug(h);}

// typedef tree<int, null_type, less<int>, 
//             rb_tree_tag, tree_order_statistics_node_update> ordered_set;

const lli INF = 1e18, MOD = 1e9 + 7;
const int N = 1e6;
const int di[] = {-1,0,1,0}, dj[] = {0,1,0,-1};
const string YN[] = {"NO", "YES"};
const double PI = acos(-1);

struct Line {
    lli m, c;
    lli eval(lli x) const {
        return m * x + c;
    }
};

struct Node {
    Line line = {0, INF};
    Node *left = nullptr, *right = nullptr;
};

struct LiChao {
    lli L = 0, R = 0;
    Node* root = nullptr;

    LiChao() {}
    LiChao(lli l, lli r) {
        init(l, r);
    }
    ~LiChao() {
        destroy(root);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    void init(lli l, lli r) {
        destroy(root);
        L = l;
        R = r;
        root = new Node();
    }

    void insert(Node* node, lli l, lli r, lli us, lli ue, Line nw) {
        if (us > r || ue < l || l > r) return;
        lli mid = l + (r - l) / 2;
        if (l >= us && r <= ue) {
            if (nw.eval(mid) < node->line.eval(mid)) swap(node->line, nw);
            if (l == r) return;
            if (nw.eval(l) < node->line.eval(l)) {
                if (!node->left) node->left = new Node();
                insert(node->left, l, mid, us, ue, nw);
            } else if (nw.eval(r) < node->line.eval(r)) {
                if (!node->right) node->right = new Node();
                insert(node->right, mid + 1, r, us, ue, nw);
            }
            return;
        }
        if (us <= mid) {
            if (!node->left) node->left = new Node();
            insert(node->left, l, mid, us, ue, nw);
        }
        if (ue > mid) {
            if (!node->right) node->right = new Node();
            insert(node->right, mid + 1, r, us, ue, nw);
        }
    }

    lli query(Node* node, lli l, lli r, lli x) const {
        if (!node) return INF;
        lli res = node->line.eval(x);
        if (l == r) return res;
        lli mid = l + (r - l) / 2;
        if (x <= mid) return min(res, query(node->left, l, mid, x));
        return min(res, query(node->right, mid + 1, r, x));
    }

    void insert(lli m, lli c) {
        insert(root, L, R, L, R, {m, c});
    }

    void insert(lli us, lli ue, lli m, lli c) {
        if (us > ue) return;
        insert(root, L, R, us, ue, {m, c});
    }

    lli query(lli x) const {
        if (x < L || x > R) return INF;
        return query(root, L, R, x);
    }
};

void solve() {
    int n; cin >> n;
    int l, r; cin >> l >> r;
    
    LiChao lc(l, r);

    while (n--) {
        int m, c; cin >> m >> c;
        lc.insert(m, c);
        int x; cin >> x;
        cout << lc.query(x) << endl;
    }
}

int main() {
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(0);
    cout << fixed << setprecision(9);
    int t = 1; //cin >> t;
    for (int _i = 1; _i <= t; _i++) {
        //cout << "Case #" << _i << ": ";
        solve();
    }
}