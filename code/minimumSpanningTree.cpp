struct Node {
	int x, y, w;
	
	Node(int a, int b, int c) : x(a), y(b), w(c) {}
	
	bool operator < (const Node& b) const { return w < b.w; }
};

struct Edge {
	std::vector<Node> vec;
	
	inline void add(int a, int b, int c) { vec.emplace_back(a, b, c); }
};

struct DSU {
	std::vector<int> fa;
	
	void init(int n) {
		fa.resize(n);
		for (int i = 0; i < n; i++) { fa[i] = i; }
	}
	
	int find(int x) { if (fa[x] != x) fa[x] = find(fa[x]); return fa[x]; }
	bool check(int a, int b) { return find(a) != find(b); }
	void merge(int a, int b) { fa[find(a)] = find(b); }
};

long mst(int n, Edge& g) {
	DSU dsu;
	dsu.init(n);
	std::sort(g.vec.begin(), g.vec.end());
	
	int cnt = 0;
	long ans = 0;
	for (final auto& node : g.vec) {
		if (dsu.check(node.x, node.y)) {
			dsu.merge(node.x, node.y);
			
			ans += node.w;
			if (++cnt == n - 1) {
				return ans;
			}
		}
	}
	
	return -1;
}