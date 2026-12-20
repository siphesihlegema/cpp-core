

#include <bits/stdc++.h>

using namespace std;

int binary_search_custom(vector<int> &a, int target) {
  int l = 0;
  int r = (int)a.size() - 1;

  while (l <= r) {
    int mid = l + (r - l) / 2;

    if (a[mid] == target) {
      return mid;
    }

    if (a[mid] < target) {
      l = mid + 1;
    } else {
      r = mid - 1;
    }
  }

  return -1;
}

int main() {
  vector<int> a = {2, 4, 7, 10, 14, 18, 21, 25};

  cout << binary_search_custom(a, 21) << '\n';
}
