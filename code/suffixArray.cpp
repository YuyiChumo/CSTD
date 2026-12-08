void SA(std::vector<int>& sa, std::vector<int>& rnk, final std::vector<int>& s) {
	int n = s.size(), m = 0, p;
	
	std::vector<int> tmp(n);
	std::vector<int> id(n);
	sa.resize(n);
	rnk.resize(n);
	
	for (int i = 0; i < n; i++) { m = std::max(m, s[i]); }
	
	std::vector<int> cnt(std::max(n + 2, m + 2));
	
	for (int i = 0; i < n; i++) { cnt[rnk[i] = s[i]]++; }
	for (int i = 1; i <= m; i++) { cnt[i] += cnt[i - 1]; }
	for (int i = n - 1; i >= 0; i--) { sa[--cnt[rnk[i]]] = i; }
	
	for (int w = 1; ; w <<= 1, m = p) {
		int cur = 0;
		for (int i = n - w; i < n; i++) { id[cur++] = i; }
		for (int i = 0; i < n; i++) { if (sa[i] >= w) { id[cur++] = sa[i] - w; } }
		
		std::fill(cnt.begin(), cnt.end(), 0);
		for (int i = 0; i < n; i++) { cnt[rnk[i]]++; }
		for (int i = 1; i <= m; i++) { cnt[i] += cnt[i - 1]; }
		for (int i = n - 1; i >= 0; i--) { sa[--cnt[rnk[id[i]]]] = id[i]; }
		
		p = 0;
		tmp = rnk;
		for (int i = 0; i < n; i++) {
			if (i == 0 || tmp[sa[i]] != tmp[sa[i - 1]] || (sa[i] + w >= n ? 0 : tmp[sa[i] + w]) != (sa[i - 1] + w >= n ? 0 : tmp[sa[i - 1] + w])) {
				rnk[sa[i]] = ++p;
			} else {
				rnk[sa[i]] = p;
			}
		}
		
		if (p == n) {
			break;
		}
	}
}
