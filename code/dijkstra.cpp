struct Edge {
	std::vector<std::vector<std::pair<int, int>>> nodes;
	
	inline void init(int n) { nodes.assign(n, {}); }
	
	inline void add(int a, int b, int c) {
		nodes[a].emplace_back(b, c);
	}
};

void dij(int rt, int n, Edge& g, std::vector<long>& dis) {
	std::priority_queue<std::pair<long, int>> q;
	std::vector<bool> vis(n);
	dis.assign(n, 1e18);
	
	dis[rt] = 0;
	q.emplace(0, rt);
	while (!q.empty()) {
		int u = q.top().second;
		q.pop();
		
		if (vis[u]) { continue; }
		vis[u] = true;
		
		for (auto i : g.nodes[u]) {
			int v = i.first, w = i.second;
			
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!vis[v]) {
					q.emplace(-dis[v], v);
				}
			}
		}
	}
}