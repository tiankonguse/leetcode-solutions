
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
  long long countPairs(vector<int>& nums, int d) {
    unordered_map<int, int> mp;
    int n = nums.size();
    auto DigitSum = [](int v) {
      int sum = 0;
      while (v) {
        sum += v % 10;
        v /= 10;
      }
      return sum;
    };
    ll ans = 0;
    for (int i = 0; i < n; i++) {
      int sum = DigitSum(nums[i]);
      mp[sum]++;
      if (i + d >= n) {
        break;
      }
      int sum2 = DigitSum(nums[i + d]);
      ans += mp[sum2];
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