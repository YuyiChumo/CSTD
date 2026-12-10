void SA(std::vector<int>& sa, std::vector<int>& rnk, std::vector<int> a) { // sa[i] -> 0-base, rnk[i] -> 1-base
	int n = a.size();
	sa.resize(n);
	rnk.resize(n);
	
	std::vector<int> id(a);
	std::sort(id.begin(), id.end());
	id.erase(std::unique(id.begin(), id.end()), id.end());
	for (int& i : a) { i = std::lower_bound(id.begin(), id.end(), i) - id.begin() + 1; }
	
	std::vector<int> tmp(n);
	id.resize(n);
	
	std::vector<int> cnt(n + 2);
	for (int i = 0; i < n; i++) { cnt[rnk[i] = a[i]]++; }
	for (int i = 1; i <= n; i++) { cnt[i] += cnt[i - 1]; }
	for (int i = n - 1; i >= 0; i--) { sa[--cnt[rnk[i]]] = i; }
	
	for (int w = 1, p = 0; p != n; w *= 2) {
		int cur = 0;
		for (int i = n - w; i < n; i++) { id[cur++] = i; }
		for (int i = 0; i < n; i++) { if (sa[i] >= w) { id[cur++] = sa[i] - w; } }
		
		std::fill(cnt.begin(), cnt.end(), 0);
		for (int i = 0; i < n; i++) { cnt[rnk[i]]++; }
		for (int i = 1; i <= n; i++) { cnt[i] += cnt[i - 1]; }
		for (int i = n - 1; i >= 0; i--) { sa[--cnt[rnk[id[i]]]] = id[i]; }
		
		tmp = rnk;
		p = 0;
		for (int i = 0; i < n; i++) { rnk[sa[i]] = (p += (i == 0 || tmp[sa[i]] != tmp[sa[i - 1]] || (sa[i] + w >= n ? 0 : tmp[sa[i] + w]) != (sa[i - 1] + w >= n ? 0 : tmp[sa[i - 1] + w]))); }
	}
}