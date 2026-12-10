vi tree;
int N = 1;
vi push;
#define NEU NEU_SUM // нейтральный элемент
#define NEU_SUM 0
#define NEU_MIN (int)(1e9 + 5)
#define NO NEU_MIN // невозможный элемент push

void build(vi &a) {
    int n = a.size();
    while (n > N) N <<= 1;
    tree.resize(N << 1, NEU);
    for (int i = 0; i < n; i++)
        tree[N + i] = a[i];
    for (int i = N - 1; i >= 1; i--)
        tree[i] = tree[i * 2] + tree[i * 2 + 1];
    push.resize(N << 1, NO);
}

void do_push(int v, int tl, int tr) {// [l, r)
    if (push[v] == NO) return;
    tree[v] = (tr - tl) * push[v];
    if (tl + 1 != tr) {
        push[2 * v] = push[v];
        push[2 * v + 1] = push[v];
    }
    push[v] = NO;
}

int get(int v, int tl, int tr, int ql, int qr) {// [l, r)
    do_push(v, tl, tr);
    if (ql <= tl && tr <= qr) return tree[v];
    if (ql >= tr || qr <= tl) return NEU;
    int m = (tl + tr) / 2;
    return get(2 * v, tl, m, ql, qr) + get(2 * v + 1, m, tr, ql,
                                           qr);
}

int get(int l, int r) {
    // [l, r]
    return get(1, 0, N, l, r + 1);
}

void upd(int v, int tl, int tr, int ql, int qr, int x) {//[l, r)
        do_push(v, tl, tr);
    if (ql <= tl && tr <= qr) {
        push[v] = x;
        do_push(v, tl, tr);
        return;
    }
    if (ql >= tr || qr <= tl) return;
    int m = (tl + tr) / 2;
    upd(2 * v, tl, m, ql, qr, x);
    upd(2 * v + 1, m, tr, ql, qr, x);
    tree[v] = tree[2 * v] + tree[2 * v + 1];
}

void upd(int l, int r, int x) {// [l, r]
    return upd(1, 0, N, l, r + 1, x);
}

void upd(int i, int x) { upd(i, i, x); }
