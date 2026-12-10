void exgcd(long a, long b, long &x, long &y) {
	if (b == 0) {
		x = 1; y = 0;
		return ;
	}
	exgcd(b, a % b, y, x);
	y -= (a / b) * x;
}