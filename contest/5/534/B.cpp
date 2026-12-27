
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
class Solution {
 public:
  ll findPermutationDifference(string s, string t) {
    int n = s.size();
    vector<ll> firstPos(26, -1);
    vector<ll> nextPos(n, -1);
    for (int i = n - 1; i >= 0; i--) {
      int p = t[i] - 'a';
      nextPos[i] = firstPos[p];
      firstPos[p] = i;
    }
    ll ans = 0;
    for (int i = 0; i < n; i++) {
      int p = s[i] - 'a';
      MyPrintf("i=%d c=%c firstPos[%d]=%lld\n", i, s[i], p, firstPos[p]);
      ans += abs(firstPos[p] - i);
      firstPos[p] = nextPos[firstPos[p]];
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