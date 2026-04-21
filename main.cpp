#include <bits/stdc++.h>
using namespace std;

struct FastIO {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastIO(): idx(0), size(0) {}
    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template<typename T>
    bool nextInt(T &out) {
        char c; T sign = 1; T x = 0;
        c = read();
        if (!c) return false;
        while (c && (c<'0' || c>'9') && c!='-' ) c = read();
        if (!c) return false;
        if (c=='-') { sign = -1; c = read(); }
        for (; c>='0' && c<='9'; c = read()) x = x*10 + (c - '0');
        out = x * sign;
        return true;
    }
} io;

struct SegTree {
    int n;
    vector<int> mx;
    vector<int> lazy;
    SegTree(int n_=0) { init(n_); }
    void init(int n_) {
        n = max(1, n_);
        mx.assign(n<<2, 0);
        lazy.assign(n<<2, 0);
    }
    inline void apply(int p, int v) {
        mx[p] += v;
        lazy[p] += v;
    }
    inline void push(int p) {
        if (lazy[p]) {
            int v = lazy[p];
            apply(p<<1, v);
            apply(p<<1|1, v);
            lazy[p] = 0;
        }
    }
    inline void pull(int p) {
        mx[p] = max(mx[p<<1], mx[p<<1|1]);
    }
    void range_add(int p, int l, int r, int ql, int qr, int v) {
        if (ql <= l && r <= qr) {
            apply(p, v);
            return;
        }
        push(p);
        int m = (l + r) >> 1;
        if (ql <= m) range_add(p<<1, l, m, ql, qr, v);
        if (qr > m) range_add(p<<1|1, m+1, r, ql, qr, v);
        pull(p);
    }
    int range_max(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mx[p];
        push(p);
        int m = (l + r) >> 1;
        int res = INT_MIN;
        if (ql <= m) res = max(res, range_max(p<<1, l, m, ql, qr));
        if (qr > m) res = max(res, range_max(p<<1|1, m+1, r, ql, qr));
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, k, p;
    if (!io.nextInt(x)) return 0;
    io.nextInt(k);
    io.nextInt(p);

    int edges = max(0, x - 1);
    SegTree st(edges);
    string out;
    out.reserve((size_t)p * 2);

    for (int i = 0; i < p; ++i) {
        int u, v, n;
        io.nextInt(u); io.nextInt(v); io.nextInt(n);
        if (v <= u || edges == 0) {
            out.push_back('T');
            out.push_back('\n');
            continue;
        }
        int l = u;
        int r = v - 1;
        if (l < 1) l = 1;
        if (r > edges) r = edges;
        if (l > r) {
            out.push_back('T');
            out.push_back('\n');
            continue;
        }
        int curmax = st.range_max(1, 1, edges, l, r);
        if ((long long)curmax + n <= k) {
            st.range_add(1, 1, edges, l, r, n);
            out.push_back('T');
        } else {
            out.push_back('N');
        }
        out.push_back('\n');
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}

