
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
  vector<int> balancedSplits(const string& s, vector<string>& queries) {
    int n = s.size();
    int qn = queries.size();
    vector<vector<int>> pre(n + 1, vector<int>(26, 0));
    for (int i = 0; i < n; i++) {
      pre[i + 1] = pre[i];
      pre[i + 1][s[i] - 'a']++;
    }
    auto Cal = [&](int minVal, int maxVal, int mid) -> pair<int, int> {
      int leftNum = 0, rightNum = 0;
      for (int i = minVal; i <= maxVal; i++) {
        if (pre[mid + 1][i] > pre[0][i]) {
          leftNum++;
        }
        if (pre[n][i] > pre[mid + 1][i]) {
          rightNum++;
        }
      }
      return {leftNum, rightNum};
    };

    auto Solver = [&](const int minVal, const int maxVal) -> int {
      MyPrintf("minVal = %d, maxVal = %d\n", minVal, maxVal);
      int l = 0, r = n;  // [l, r)
      while (l < r) {
        int mid = (l + r) / 2;  // [0, mid], (mid, r)
        auto [leftNum, rightNum] = Cal(minVal, maxVal, mid);
        MyPrintf("mid = %d, leftNum = %d, rightNum = %d\n", mid, leftNum, rightNum);
        if (leftNum < rightNum) {
          l = mid + 1;
        } else {
          r = mid;
        }
      }
      auto [leftNum, rightNum] = Cal(minVal, maxVal, r);
      MyPrintf("r = %d, leftNum = %d, rightNum = %d\n", r, leftNum, rightNum);
      return leftNum == rightNum ? r : -1;
    };

    vector<int> ans;
    ans.reserve(qn);
    vector<vector<int>> hash(26, vector<int>(26, n));
    for (auto& q : queries) {
      int l = q[0] - 'a';
      int r = q[1] - 'a';
      if (hash[l][r] != n) {
        ans.push_back(hash[l][r]);
        continue;
      }
      MyPrintf("q = %s\n", q.c_str());
      hash[l][r] = Solver(l, r);
      ans.push_back(hash[l][r]);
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