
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
// 辗转相除法
// 复杂度 O(log(min(a,b)))
ll Gcd(ll a, ll b) {
  while (a != 0) {
    ll tmp = a;
    a = b % a;
    b = tmp;
  }
  return b;
}
ll And(ll a, ll b) {
  return a & b;  //
}
class Solution {
  // {l,r,v} gcd(i...l) = gcd(i...r) = v
  vector<vector<tuple<int, int, ll>>> gcdRange;
  // {l,r,v} and(i...l) = and(i...r) = v
  vector<vector<tuple<int, int, ll>>> andRange;
  vector<int> nums;
  int n;
  void InitGcd() {
    gcdRange.resize(n);
    for (int i = n - 1; i >= 0; i--) {
      ll v = nums[i];
      int l = i, r = i;  // 最多循环 log(n) 次
      if (i + 1 < n) {
        for (auto [L, R, V] : gcdRange[i + 1]) {
          ll newV = Gcd(v, V);
          if (newV != v) {
            gcdRange[i].push_back({l, r, v});
            v = newV;
            l = L;
            r = R;
          } else {
            r = R;
          }
        }
      }
      gcdRange[i].push_back({l, r, v});
    }
  }
  void InitAnd() {
    andRange.resize(n);
    for (int i = n - 1; i >= 0; i--) {
      ll v = nums[i];
      int l = i, r = i;  // 最多循环 log(n) 次
      if (i + 1 < n) {
        for (auto [L, R, V] : andRange[i + 1]) {
          ll newV = And(v, V);
          if (newV != v) {
            andRange[i].push_back({l, r, v});
            v = newV;
            l = L;
            r = R;
          } else {
            r = R;
          }
        }
      }
      andRange[i].push_back({l, r, v});
    }
  }

 public:
  ll countSubarrays(vector<int>& nums_) {
    nums.swap(nums_);
    n = nums.size();
    InitGcd();
    InitAnd();
    ll ans = 0;
    for (int i = 0; i < n; i++) {  //
      int gcdN = gcdRange[i].size();
      int andN = andRange[i].size();
      int gcdP = 0, andP = 0;
      while (gcdP < gcdN && andP < andN) {
        auto [gcdL, gcdR, gcdV] = gcdRange[i][gcdP];
        auto [andL, andR, andV] = andRange[i][andP];
        if (gcdV == andV) {
          ll maxL = max(gcdL, andL);
          ll minR = min(gcdR, andR);
          if (maxL <= minR) {
            ans += minR - maxL + 1;
          }
        }
        if (gcdR < andR) {
          gcdP++;
        } else {
          andP++;
        }
      }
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