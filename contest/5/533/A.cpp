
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
  int calculateScore(string word, string chars, vector<int>& limits) {
    unordered_map<char, int> cnt;
    for (auto c : word) {
      cnt[c]++;
    }
    int ans = 0;
    int n = chars.size();
    for (int i = 0; i < n; i++) {
      char c = chars[i];
      int limit = limits[i];
      ans += min(cnt[c], limit);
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