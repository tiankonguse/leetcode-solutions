
#ifdef USACO_LOCAL_JUDGE
#include <bits/stdc++.h>
// 976 / 996 个通过的测试用例 overflow: 100000 * 100000

#include "base.h"
using namespace std;
#endif

int debug = 1;
#define MyPrintf(...)               \
  do {                              \
    if (debug) printf(__VA_ARGS__); \
  } while (0)

typedef long long ll;
class Solution {
  ll GetVal(vector<ll>& dp, int i) {
    int n = dp.size();
    if (i < 0 || i >= n) return 0;
    return dp[i];
  };

 public:
  ll maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, ll boost) {
    int n = positions.size();
    vector<ll> L(n, -1), R(n, n), L2(n, -1), R2(n, n);
    for (int l = 0, r = 0, r2 = 0; l < n; l++) {
      while (r < n && positions[r] - positions[l] < gap) {
        r++;
      }
      while (r2 < n && positions[r2] - positions[l] < gap * 2) {
        r2++;
      }
      R[l] = r;
      R2[l] = r2;
    }
    for (int r = n - 1, l = n - 1, l2 = n - 1; r >= 0; r--) {
      while (l >= 0 && positions[r] - positions[l] < gap) {
        l--;
      }
      while (l2 >= 0 && positions[r] - positions[l2] < gap * 2) {
        l2--;
      }
      L[r] = l;
      L2[r] = l2;
    }

    vector<ll> dpPre(n, 0);
    vector<ll> dpAfter(n, 0);
    ll ans = 0;
    for (int i = 0; i < n; i++) {
      const ll v = revenue[i];
      dpPre[i] = max(GetVal(dpPre, i - 1), v + GetVal(dpPre, L[i]));
    }
    ans = dpPre[n - 1];
    for (int i = n - 1; i >= 0; i--) {
      const ll v = revenue[i];
      dpAfter[i] = max(GetVal(dpAfter, i + 1), v + GetVal(dpAfter, R[i]));
    }
    for (int i = 0; i < n; i++) {
      const ll v = revenue[i] * boost;
      ll tmp = v + GetVal(dpPre, L2[i]) + GetVal(dpAfter, R2[i]);
      ans = max(ans, tmp);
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