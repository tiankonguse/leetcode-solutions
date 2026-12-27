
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

/*
线段树：区间修改，区间查询

输入数组： vector<int> str; [0, n-1]

SegTree segTree;
segTree.Init(str); // 内部会对数组进行右移，转化为 [1,n]
segTree.Build();
segTree.Update(l, r, val); // 区间 [l,r] 都加上 val, 数据范围 [1,n]
segTree.QueryMax/QueryMin/QuerySum 区间查询, 数据范围 [1,n]
*/

// 1.Build(); 2.query(a,b) 3.update(a,b)
#define lson l, m, rt << 1
#define rson m + 1, r, rt << 1 | 1
const int maxn = 1e5 + 10;
const int kMaxVal = 10e8;

int maxNM;

typedef long long ll;
struct SegTree {
  vector<ll> sign;              // 延迟标记
  vector<ll> sumVal;            // 记录区间和
  vector<pair<ll, ll>> ranges;  // 节点对应的区间

  void Init(int n) {
    maxNM = n + 1;
    sign.resize(maxNM << 2, 0);
    sumVal.resize(maxNM << 2);
    ranges.resize(maxNM << 2);
  }

  // 合并函数，按需进行合并
  void PushUp(int rt, int l, int r) {
    sumVal[rt] = sumVal[rt << 1] + sumVal[rt << 1 | 1];  //
  }
  int Num(pair<ll, ll> p) { return p.second - p.first + 1; }
  void PushDown(int rt) {
    if (sign[rt]) {
      sign[rt << 1] += sign[rt];
      sign[rt << 1 | 1] += sign[rt];
      sumVal[rt << 1] += sign[rt] * Num(ranges[rt << 1]);
      sumVal[rt << 1 | 1] += sign[rt] * Num(ranges[rt << 1 | 1]);
      sign[rt] = 0;
    }
  }
  void Build(int l = 1, int r = maxNM, int rt = 1) {
    sign[rt] = 0;
    ranges[rt] = {l, r};
    if (l == r) {
      sumVal[rt] = 0;
      return;
    }
    int m = (l + r) >> 1;
    Build(lson);
    Build(rson);
    PushUp(rt, l, r);
  }
  void Update(int L, int R, ll add, int l = 1, int r = maxNM, int rt = 1) {
    if (L <= l && r <= R) {
      sign[rt] += add;
      sumVal[rt] += add * Num(ranges[rt]);
      return;
    }
    PushDown(rt);
    int m = (l + r) >> 1;
    if (L <= m) Update(L, R, add, lson);
    if (R > m) Update(L, R, add, rson);
    PushUp(rt, l, r);
  }
  ll QuerySum(int L, int R, int l = 1, int r = maxNM, int rt = 1) {
    if (L <= l && r <= R) {
      return sumVal[rt];
    }
    PushDown(rt);
    int m = (l + r) >> 1;
    ll ret = 0;
    if (L <= m) {
      ret += QuerySum(L, R, lson);
    }
    if (m < R) {
      ret += QuerySum(L, R, rson);
    }
    return ret;
  }
};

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

SegTree segTree;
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
  vector<ll> countSubarrays(vector<int>& nums_, vector<vector<int>>& queries_) {
    nums.swap(nums_);
    n = nums.size();
    InitGcd();
    InitAnd();
    vector<tuple<int, int, int>> queries;
    queries.reserve(queries_.size());
    for (int i = 0; i < queries_.size(); i++) {
      queries.push_back({queries_[i][0], queries_[i][1], i});
    }
    sort(queries.begin(), queries.end(), [](auto& a, auto& b) {
      return get<0>(a) > get<0>(b);  //
    });

    vector<ll> ans;
    ans.resize(queries.size());
    int i = n;
    segTree.Init(n);
    segTree.Build();
    for (auto [l, r, q] : queries) {
      while (l < i) {
        countSubarrays(i - 1);
        i--;
      }
      ans[q] = segTree.QuerySum(l + 1, r + 1);
    }
    return ans;
  }
  void countSubarrays(int i) {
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
          segTree.Update(maxL + 1, minR + 1, 1);
        }
      }
      if (gcdR < andR) {
        gcdP++;
      } else {
        andP++;
      }
    }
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