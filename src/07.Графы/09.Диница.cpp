template<typename T>
class max_flow {
public:
    struct edge {
        int to, rev;
        T capacity, flow;
    };
    struct path {
        T flow;
        std::vector<int> path, edges;
    };
private:
    int n;
    std::vector<std::vector<edge>> g;

    std::vector<int> dist, head;
    int source, sink;
    T smallest;

    bool bfs() {
        dist.assign(n, n);
        dist[source] = 0;
        std::vector<int> que{source};
        for (int ptr = 0; ptr < int(que.size()); ptr++) {
            int v = que[ptr];
            for (const auto &[u, rev, capacity, flow] : g[v]) {
                if (dist[u] > dist[v] + 1 && capacity - flow >= smallest) {
                    dist[u] = dist[v] + 1;
                    que.push_back(u);
                }
            }
        }
        return dist[sink] != n;
    }

    T dfs(int v, T min_delta) {
        if (v == sink) {
            return min_delta;
        }
        for (; head[v] < int(g[v].size()); head[v]++) {
            auto &[u, rev, capacity, flow] = g[v][head[v]];
            if (dist[u] == dist[v] + 1 && capacity - flow >= smallest) {
                if (T delta = dfs(u, std::min(min_delta, capacity - flow))) {
                    flow += delta;
                    g[u][rev].flow -= delta;
                    return delta;
                }
            }
        }
        return 0;
    }
    T decompose_dfs(int v, T f, std::vector<int> &path, std::vector<int> &edges) {
        if (v == sink) {
            path.push_back(sink);
            return f;
        }
        for (; head[v] < int(g[v].size()); head[v]++) {
            auto &[u, rev, capacity, flow] = g[v][head[v]];
            if (flow > 0) {
                if (T delta = decompose_dfs(u, std::min(f, flow), path, edges)) {
                    flow -= delta;
                    g[u][rev].flow += delta;
                    path.push_back(v);
                    edges.push_back(head[v]);
                    return delta;
                }
            }
        }
        return 0;
    }
public:
    max_flow(int n = 0) : n(n), g(n) {}

    int size() const {
        return n;
    }

    int add(int from, int to, T forward_capacity, T backward_capacity = 0) {
        int id = g[from].size();
        g[from].push_back({to, int(g[to].size()) + (from == to), forward_capacity, 0});
        g[to].push_back({from, id, backward_capacity, 0});
        return id;
    }

    template<typename U>
    U solve(int source_, int sink_) {
        source = source_, sink = sink_;
        U flow = 0;
        for (smallest = T(1) << std::__lg(std::numeric_limits<T>::max()); smallest >= 1; smallest >>= 1) {
            while (bfs()) {
                head.assign(n, 0);
                while (T delta = dfs(source, std::numeric_limits<T>::max())) {
                    flow += delta;
                }
            }
        }
        return flow;
    }

    std::vector<path> decompose() {
        std::vector<path> paths;
        std::vector<int> path, edges;
        head.assign(n, 0);
        while (T flow = decompose_dfs(source, std::numeric_limits<T>::max(), path, edges)) {
            std::reverse(path.begin(), path.end());
            std::reverse(edges.begin(), edges.end());
            paths.push_back({flow, path, edges});
            path.clear();
            edges.clear();
        }
        return paths;
    }
};