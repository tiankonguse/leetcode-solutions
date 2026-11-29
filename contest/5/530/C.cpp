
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
const int MaxN = 1e5 + 10;
class Solution {
  ll GetVal(vector<ll>& dp, int i) {
    int n = dp.size();
    if (i < 0 || i >= n) return 0;
    return dp[i];
  };

 public:
  ll maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, ll boost) {
    int n = positions.size();
    vector<ll> vals(MaxN, 0);
    for (int i = 0; i < n; i++) {
      vals[positions[i]] = revenue[i];
    }

    vector<ll> dpPre(MaxN, 0);
    vector<ll> dpAfter(MaxN, 0);
    ll ans = 0;
    for (int i = 0; i < MaxN; i++) {
      const ll v = vals[i];
      dpPre[i] = max(GetVal(dpPre, i - 1), v + GetVal(dpPre, i - gap));
    }
    ans = dpPre[MaxN - 1];
    for (int i = MaxN - 1; i >= 0; i--) {
      const ll v = vals[i];
      dpAfter[i] = max(GetVal(dpAfter, i + 1), v + GetVal(dpAfter, i + gap));
    }
    for (int i = 0; i < MaxN; i++) {
      const ll v = vals[i] * boost;
      ll tmp = v + GetVal(dpPre, i - 2 * gap) + GetVal(dpAfter, i + 2 * gap);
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