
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
const int maxK = 1e5 + 10;
class Solution {
  vector<int> nums;
  int n;
  vector<int> leftMin, rightMin;  // (l, r) 内 nums[i] 是最小值
  void InitMin() {
    leftMin.resize(n);
    vector<int> leftSta;
    for (int i = 0; i < n; i++) {
      while (!leftSta.empty() && nums[leftSta.back()] >= nums[i]) {
        leftSta.pop_back();
      }
      if (leftSta.empty()) {
        leftMin[i] = -1;
      } else {
        leftMin[i] = leftSta.back();
      }
      leftSta.push_back(i);
      MyPrintf("leftMin[%d] = %d\n", i, leftMin[i]);
    }

    rightMin.resize(n);
    vector<int> rightSta;
    for (int i = n - 1; i >= 0; i--) {
      while (!rightSta.empty() && nums[rightSta.back()] >= nums[i]) {
        rightSta.pop_back();
      }
      if (rightSta.empty()) {
        rightMin[i] = n;
      } else {
        rightMin[i] = rightSta.back();
      }
      rightSta.push_back(i);
      MyPrintf("rightMin[%d] = %d\n", i, rightMin[i]);
    }
  }

  vector<vector<pair<ll, int>>> leftMul, rightMul;  // <倍数，最近的下标>, 1 倍是自身
  void InitMul() {
    leftMul.resize(n);
    vector<pair<ll, int>> leftSta;  // 单调递减栈 <值，下标>
    for (int i = 0; i < n; i++) {
      while (!leftSta.empty() && leftSta.back().first <= nums[i]) {
        leftSta.pop_back();
      }
      leftSta.push_back({nums[i], i});
      const int minPos = leftMin[i];
      int preR = leftSta.size();
      // 在 [0, preR)  区间内找下个倍数
      for (ll j = 1;; j++) {
        ll target = nums[i] * j;
        int l = 0, r = preR;  // [l, r), 在递减序列中找到第一个大于等于target的值
        while (l < r) {
          int mid = (l + r) / 2;
          if (leftSta[mid].second <= minPos || leftSta[mid].first >= target) {
            l = mid + 1;
          } else {
            r = mid;
          }
        }
        r--;
        if (r < 0 || leftSta[r].second <= minPos) {
          // 不存在大于等于 target 的值
          break;
        }
        j = leftSta[r].first / nums[i];  // 真实的倍数
        leftMul[i].push_back({j, leftSta[r].second});
        MyPrintf("leftMul[%d] add mul=%lld, pos=%d\n", i, j, leftSta[r].second);
        preR = r;
      }
      leftMul[i].push_back({maxK, minPos});
    }

    rightMul.resize(n);
    vector<pair<ll, int>> rightSta;  // 单调递减栈 <值，下标>
    for (int i = n - 1; i >= 0; i--) {
      while (!rightSta.empty() && rightSta.back().first <= nums[i]) {
        rightSta.pop_back();
      }
      rightSta.push_back({nums[i], i});
      const int maxPos = rightMin[i];
      int preR = rightSta.size();
      // 在 [0, preR)  区间内找下个倍数
      for (ll j = 1;; j++) {
        ll target = nums[i] * j;
        int l = 0, r = preR;  // [l, r), 在递减序列中找到第一个大于等于target的值
        while (l < r) {
          int mid = (l + r) / 2;
          if (rightSta[mid].second >= maxPos || rightSta[mid].first >= target) {
            l = mid + 1;
          } else {
            r = mid;
          }
        }
        r--;
        if (r < 0 || rightSta[r].second >= maxPos) {
          // 不存在大于等于 target 的值
          break;
        }
        j = rightSta[r].first / nums[i];  // 真实的倍数
        rightMul[i].push_back({j, rightSta[r].second});
        MyPrintf("rightMul[%d] add mul=%lld, pos=%d\n", i, j, rightSta[r].second);
        preR = r;
      }
      rightMul[i].push_back({maxK, maxPos});
    }
  }

 public:
  ll extremumRatioSum(vector<int>& nums_) {
    nums.swap(nums_);
    n = nums.size();
    InitMin();
    InitMul();

    ll ans = 0;
    for (int i = 0; i < n; i++) {
      ll lm = 0, rm = 0;
      // 左右都加了一个无限大倍数的桩
      while (lm + 1 < leftMul[i].size() || rm + 1 < rightMul[i].size()) {
        if (leftMul[i][lm].first > rightMul[i][rm].first) {
          MyPrintf("right mul\n");
          // 左边随便选 (L, i]，右边选 [rightMul[i][rm].second, rightMul[i][rm+1].second)
          ll mul = rightMul[i][rm].first;
          ll LR = i;
          ll LL = leftMul[i][lm].second;
          ll RR = rightMul[i][rm + 1].second;
          ll RL = rightMul[i][rm].second;
          ll cnt = (LR - LL) * (RR - RL);
          MyPrintf("right mul=%lld, (%lld, %lld], [%lld, %lld), cnt[%lld]* mul[%lld] = %lld\n", mul, LL, LR, RL, RR,
                   cnt, mul, mul * cnt);
          ans += cnt * mul;
          rm++;
        } else if (leftMul[i][lm].first < rightMul[i][rm].first) {
          MyPrintf("left mul\n");
          // 右边随便选 [i, R)，左边选 [leftMul[i][lm].second, leftMul[i][lm+1].second)
          ll mul = leftMul[i][lm].first;
          ll RL = i;
          ll RR = rightMul[i][rm].second;
          ll LR = leftMul[i][lm].second;
          ll LL = leftMul[i][lm + 1].second;
          ll cnt = (RR - RL) * (LR - LL);
          MyPrintf("left mul=%lld, [%lld, %lld), (%lld, %lld] cnt[%lld]* mul[%lld] = %lld\n", mul, LL, LR, RL, RR, cnt,
                   mul, mul * cnt);
          ans += cnt * mul;
          lm++;
        } else {  // 左右相等
          MyPrintf("both mul\n");
          ll mul = leftMul[i][lm].first;
          ll LR = leftMul[i][lm].second;
          ll LL = leftMul[i][lm + 1].second;
          ll RL = rightMul[i][rm].second;
          ll RR = rightMul[i][rm + 1].second;
          ll cnt = (i - LL) * (RR - i) - (RL - i) * (i - LR);  // 至少选一个
          MyPrintf("left=right mul=%lld, (%lld, %lld], [%lld, %lld) cnt[%lld]* mul[%lld] = %lld\n", mul, LL, LR, RL, RR,
                   cnt, mul, mul * cnt);
          ans += cnt * mul;
          lm++;
          rm++;
        }
      }
    }

    return ans;
  }
};

#ifdef USACO_LOCAL_JUDGE

void Test(const vector<int>& nums, const ll& ans) { TEST_SMP1(Solution, extremumRatioSum, ans, nums); }

int main() {
  vector<int> nums;
  ll ans;

  nums = {2, 1};
  ans = 4;
  Test(nums, ans);
  return 0;
}

#endif