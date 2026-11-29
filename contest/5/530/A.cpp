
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
  int Reverse(int v) {
    int V = 0;
    while (v) {
      V = V * 10 + v % 10;
      v /= 10;
    }
    return V;
  }

 public:
  int findMirrorException(vector<int>& nums) {
    unordered_set<int> st(nums.begin(), nums.end());
    for (int v : nums) {
      int V = Reverse(v);
      if (!st.count(V)) {
        return v;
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