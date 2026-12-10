struct Edge {
	std::vector<std::vector<std::pair<int, int>>> nodes;
	
	inline void init(int n) { nodes.assign(n, {}); }
	
	inline void add(int a, int b, int c) {
		nodes[a].emplace_back(b, c);
	}
};

void spfa(int rt, int n, Edge& g, std::vector<long>& dis) {
	std::queue<int> q;
	std::vector<bool> inque(n);
	dis.assign(n, 1e18);
	
	dis[rt] = 0;
	q.emplace(rt);
	inque[rt] = true;
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		
		inque[u] = false;
		
		for (auto i : g.nodes[u]) {
			int v = i.first, w = i.second;
			
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!inque[v]) {
					q.emplace(v);
					inque[v] = true;
				}
			}
		}
	}
}