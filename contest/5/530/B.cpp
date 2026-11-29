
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
const ll mod = 1e9 + 7;
class Solution {
 public:
  int countValidStrings(int n, int k) {
    ll ans = 1;
    for (int i = 0; i < k; i++) {
      ans = (ans * 26) % mod;
    }
    for (int i = k; i < n; i++) {
      ans = (ans * 25) % mod;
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