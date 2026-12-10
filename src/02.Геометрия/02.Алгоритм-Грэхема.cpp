vec p0;

bool cmp(vec a, vec b) {
    if (((a - p0) % (b - p0)) == 0) {
        return (a - p0).len2() < (b - p0).len2();
    }
    return (a - p0) % (b - p0) > 0;
}

int main() {
    ll n;
    cin >> n;
    vector<vec> in(n);

    for (int i = 0; i < n; i++) {
        cin >> in[i];
    }

    p0 = {INT64_MAX,INT64_MAX};

    for (int i = 0; i < n; i++) {
        if (in[i].y < p0.y) {
            p0 = in[i];
        } else if (in[i].y == p0.y and in[i].x < p0.x) {
            p0 = in[i];
        }
    }


    sort(in.begin(), in.end(), cmp);

    vector<vec> hull = {p0};

    for (int i = 1; i < n; i++) {
        while (hull.size() >= 2 && (hull.back() - hull[hull.size() - 2]) % (in[i] - hull.back()) <= 0) {
            hull.pop_back();
        }
        hull.push_back(in[i]);
    }
    cout << hull.size() << "\n";
    for (auto i : hull) {
        vec res = i + p0;
        cout << res << "\n";
    }
}
