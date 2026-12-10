void exgcd(long a, long b, long &x, long &y) {
	if (b == 0) {
		x = 1; y = 0;
		return ;
	}
	exgcd(b, a % b, y, x);
	y -= (a / b) * x;
}

long inv(long a, long m) {
	long x, y;
	exgcd(a, m, x, y);
	return ((x % m) + m) % m;
}

long CRT(std::vector<std::pair<int, int>>& crt) {
	int n = crt.size();
	long tot = 1, ans = 0;
	for (std::pair<int, int> i : crt) { tot *= i.first; }
	
	for(int i = 0; i < n; i++) {
		int a = crt[i].first, b = crt[i].second;
		long m = tot / a;
		long t = inv(m % a, a);
		ans = (ans + (__int128) m * b % tot * t % tot) % tot;
	}
	return ans;
}