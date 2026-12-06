
#ifdef USACO_LOCAL_JUDGE
#include <bits/stdc++.h>

#include "base.h"
using namespace std;
#endif

int debug = 1;
#define MyPrintf(...)               \
  do {                              \
    if (debug) printf(__VA_ARGS__); \
  } while (0)

typedef long long ll;
template <class T>
using min_queue = priority_queue<T, vector<T>, greater<T>>;
template <class T>
using max_queue = priority_queue<T>;
class Solution {
 public:
  int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
    int n = nums.size();
    int m = pre.size();
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
      ans = ans * 10 + i;
    }

    int V = 0;
    for (int i = n - 1; i >= 0; i--) {
      V = V * 10 + nums[i];
    }
    if (V == ans) {
      return 0;
    }

    unordered_map<int, ll> mp;
    min_queue<pair<ll, int>> que;

    auto Flip = [&](const int v, const int p) -> int {
      // v 十进制有 n 位，对低 p 位进行翻转
      int base = 1;
      int lowVal = 0;
      int tmp = v;
      int rv = 0;
      for (int i = 0; i < p; i++) {
        int bit = tmp % 10;
        lowVal = lowVal + bit * base;
        rv = rv * 10 + bit;
        base *= 10;
        tmp /= 10;
      }
      return v - lowVal + rv;
    };

    auto Add = [&](int v, ll c) {
      if (mp.count(v) && mp[v] <= c) {
        return;
      }
      mp[v] = c;
      que.push({c, v});
    };
    Add(V, 0);

    while (!que.empty()) {
      const auto [c, v] = que.top();
      que.pop();
      if (v == ans) {
        return c;
      }
      for (int i = 0; i < m; i++) {
        ll nv = Flip(v, pre[i]);
        Add(nv, c + cost[i]);
      }
    }
    return -1;
  }
};

#ifdef USACO_LOCAL_JUDGE

// void Test(const vector<int>& jump, const int& ans) {
//   // TEST_SMP1(Solution, minJump, ans, jump);
// }

int main() {
  // Test({1, 2, 3}, 6);
  return 0;
}

#endif