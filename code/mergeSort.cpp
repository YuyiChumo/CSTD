void msort(std::vector<int>& arr, int l, int r) { // 左闭右开
    r--;
    if (l >= r) {
        return ;
    }
    int mid = (l + r) / 2;
    msort(arr, l, mid + 1);
    msort(arr, mid + 1, r + 1);

    std::vector<int> tmp(arr.size());
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (arr[i] <= arr[j]) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }
    while (i <= mid) { tmp[k++] = arr[i++]; }
    while (j <= r) { tmp[k++] = arr[j++]; }
    std::copy(tmp.begin() + l, tmp.begin() + r + 1, arr.begin() + l);
}