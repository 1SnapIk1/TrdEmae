using ll = long long;

struct trie {
    struct node {
        array<ll,26> val;
        bool terminal=false;
        node() {
            fill(val.begin(),val.end(),-1);
        }
    };
    vector <node> tree;

    trie() {
        tree.resize(1);
    }

    void add(string s) {
        ll v=0;
        for (auto i:s) {
            if (tree[v].val[i-'a']==-1) {
                tree[v].val[i-'a']=tree.size();
                tree.push_back(node());
            }
            v=tree[v].val[i-'a'];
        }
        tree[v].terminal=true;
    }
};