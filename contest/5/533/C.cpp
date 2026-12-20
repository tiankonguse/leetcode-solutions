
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
const int MOD = 1e9 + 7;
class Solution {
 public:
  int countGoodArrays(vector<int>& nums) {
    int n = nums.size();
    vector<ll> pre(102, 0);
    for (int v = 1; v <= nums[0]; v++) {
      pre[v] = 1;
    }
    vector<ll> now(102, 0);
    for (int i = 1; i < n; i++) {
      for (int v = 1; v <= 100; v++) {
        now[v] = 0;
        if (v <= nums[i]) {
          now[v] = (pre[v - 1] + pre[v] + pre[v + 1]) % MOD;
        }
      }
      pre = now;
    }
    ll ans = 0;
    for (int v = 1; v <= 100; v++) {
      ans = (ans + pre[v]) % MOD;
    }

    return ans;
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