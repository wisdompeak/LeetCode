struct BIT {
    int n;
    vector<ll> b1, b2;

    BIT(int n) : n(n), b1(n + 2), b2(n + 2) {}

    void add(vector<ll>& bit, int i, ll v) {
        for (; i <= n; i += i & -i) {
            bit[i] += v;
        }
    }

    ll sum(vector<ll>& bit, int i) {
        ll ret = 0;
        for (; i > 0; i -= i & -i) {
            ret += bit[i];
        }
        return ret;
    }

    // Add v to [l, r], 1-indexed
    void update(int l, int r, ll v) {
        if (l > r) return;

        add(b1, l, v);
        add(b1, r + 1, -v);

        add(b2, l, v * (l - 1));
        add(b2, r + 1, -v * r);
    }

    // Sum of [1, x]
    ll query(int x) {
        return 1LL * x * sum(b1, x) - sum(b2, x);
    }

    // Sum of [l, r]
    ll queryRange(int l, int r) {
        return query(r) - query(l - 1);
    }
};
