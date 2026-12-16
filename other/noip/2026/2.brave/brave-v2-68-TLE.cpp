/*
ID: tiankonguse
TASK: brave
LANG: C++
MAC EOF: ctrl+D
link: https://www.luogu.com.cn/problem/P18116
PATH:
submission:
*/
#define TASK "brave"
#define TASKEX ""

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

void CheckUsacoTask() {
#ifdef USACO_LOCAL_JUDGE
  // 获取当前文件的完整路径
  string filePath = __FILE__;
  // 从路径中提取文件名（包含扩展名）
  string fileNameEx = filePath.substr(filePath.rfind('/') + 1);
  // 提取文件名（不包含扩展名）
  string fileName = fileNameEx.substr(0, fileNameEx.find("."));
  // 检查文件名是否与预定义的 TASK 和 TASKEX 匹配
  assert(fileName == TASK TASKEX);
#endif
}

#ifdef USACO_LOCAL_JUDGE
int debug_log = 0;
int debug_assert = 0;
#define MyPrintf(...)                   \
  do {                                  \
    if (debug_log) printf(__VA_ARGS__); \
  } while (0)

#define MyAssert(...)                      \
  do {                                     \
    if (debug_assert) assert(__VA_ARGS__); \
  } while (0)
#else
#define MyPrintf(...)
#define MyAssert(...)
#endif

constexpr int INF = 1 << 30;
constexpr ll INFL = 1LL << 60;
constexpr ll MOD = 1000000007;

const double pi = acos(-1.0), eps = 1e-7;
const int inf = 0x3f3f3f3f, ninf = 0xc0c0c0c0, mod = 1000000007;
const int max3 = 2010, max4 = 20010, max5 = 100010, max6 = 2000010;

template <class T>
using min_queue = priority_queue<T, vector<T>, greater<T>>;
template <class T>
using max_queue = priority_queue<T>;

void InitIO(int fileIndex) {  //
#define LOCAL_IO 10
#ifdef USACO_LOCAL_JUDGE
#define MAX_TIME 2000
#ifdef LOCAL_IO
#define USACO_TASK_FILE 10
// #define TASKNO 20
#ifdef TASKNO
  fileIndex = TASKNO;
#endif
  string fileInName = string(TASK) + to_string(fileIndex) + ".in";
  string fileOutName = string(TASK) + to_string(fileIndex) + ".out";
  freopen(fileInName.c_str(), "r", stdin);
  freopen(fileOutName.c_str(), "w", stdout);
#endif
#endif
}

/*
线段树：单点更新，区间查询
特征：不需要延迟标记与PushDown，log(N)的更新时间复杂度

输入数组： vector<int> str; [0, n-1]

SegTree segTree;
segTree.Init(str); // 内部会对数组进行右移，转化为 [1,n]
segTree.Build();
segTree.Update(l, val); // 单点 l 都加上 val, 数据范围 [1,n]
segTree.QueryMax/QueryMin/QuerySum 区间查询, 数据范围 [1,n]
*/

// 1.Build(); 2.query(a,b) 3.update(a,b)
#define lson l, m, rt << 1
#define rson m + 1, r, rt << 1 | 1
const int maxn = 1e5 + 10;
const int kMaxVal = 10e8;

typedef long long ll;
int maxNM;
struct SegTree {
  vector<pair<ll, int>> maxVal;  // 记录最值的位置
  vector<pair<ll, int>> minVal;  // 记录最值的位置
  vector<ll> str;

  void Init(vector<ll>& str_) {
    maxNM = str_.size() + 1;
    maxVal.resize(maxNM << 2);
    minVal.resize(maxNM << 2);

    str.clear();
    // default_val 初始值按需设置，一般是0，也可以按需设置为最大值或者最小值
    str.resize(maxNM + 1, 0);
    for (int i = 1; i < str_.size(); i++) {
      str[i] = str_[i];
    }
  }

  // 合并函数，按需进行合并
  void PushUp(int rt, int l, int r) {  //
    maxVal[rt] = max(maxVal[rt << 1], maxVal[rt << 1 | 1]);
    minVal[rt] = min(minVal[rt << 1], minVal[rt << 1 | 1]);
  }
  void Build(int l = 1, int r = maxNM, int rt = 1) {
    if (l == r) {
      minVal[rt] = maxVal[rt] = {str[l], l};
      return;
    }
    int m = (l + r) >> 1;
    Build(lson);
    Build(rson);
    PushUp(rt, l, r);
  }
  pair<ll, int> QueryMax(int L, int R, int l = 1, int r = maxNM, int rt = 1) {
    if (L <= l && r <= R) {
      return maxVal[rt];
    }
    int m = (l + r) >> 1;
    pair<ll, int> ret = {INT64_MIN, 0};
    if (L <= m) {
      ret = max(ret, QueryMax(L, R, lson));
    }
    if (m < R) {
      ret = max(ret, QueryMax(L, R, rson));
    }
    return ret;
  }

  pair<ll, int> QueryMin(int L, int R, int l = 1, int r = maxNM, int rt = 1) {
    if (L <= l && r <= R) {
      return minVal[rt];
    }
    int m = (l + r) >> 1;
    pair<ll, int> ret = {INT64_MAX, 0};  // 求最小值，初始值设置为最大值
    if (L <= m) {
      ret = min(ret, QueryMin(L, R, lson));
    }
    if (m < R) {
      ret = min(ret, QueryMin(L, R, rson));
    }
    return ret;
  }
};

SegTree toLeftSegTree, toRightSegTree;

vector<ll> A(max5), X(max5);
vector<ll> preSum(max5), suffixSum(max5);
vector<ll> preDiff(max5), suffixDiff(max5);
ll n;

ll Solver(ll B, ll y, ll T) {
  MyPrintf("Solver(B=%lld, y=%lld, T=%lld)\n", B, y, T);
  auto it = lower_bound(X.begin() + 1, X.begin() + n + 1, y);
  if (it == X.end()) {
    return B;  // 右边没有魔物
  }
  int idx = it - X.begin();
  T -= X[idx] - y;
  MyPrintf("Fix To idx=%d, X=%lld T=%lld\n", idx, X[idx], T);
  if (T < 0) {
    MyPrintf("T < 0\n");
    return B;  // 魔物太远，无法攻击
  }

  auto GoRight = [&](const int idx) -> int {
    // 保证 第一个可以打败
    int l = idx, r = n + 1;  // [l, r),
    MyPrintf("Go Right: B=%lld >= A[R]=%lld l=%d r=%d\n", B, A[idx], l, r);
    while (l < r) {
      int mid = (l + r) / 2;
      auto [minVal, minIdx] = toRightSegTree.QueryMin(idx, mid);
      ll val = minVal - preSum[idx - 1] + B;
      MyPrintf("R=%d mid=%d minVal=%lld minIdx=%d val=%lld, cost=%lld T=%lld\n", idx, mid, minVal, minIdx, val,
               X[mid] - X[idx], T);
      if (val < 0 || X[minIdx] - X[idx] > T) {
        r = minIdx;                      // minIdx 不可达
      } else if (X[mid] - X[idx] > T) {  // minIdx 可达，但是 mid 不可到达
        r = mid;
      } else {
        l = mid + 1;
      }
    }
    return r;  // 可以到达 r - 1
  };

  auto GoLeft = [&](const int idx) -> int {
    int l = 0, r = idx;  // (l, r]
    while (l < r) {
      int mid = (l + r + 1) / 2;  // 向上取整
      auto [minVal, minIdx] = toLeftSegTree.QueryMin(mid, idx);
      ll val = minVal - suffixSum[idx + 1] + B;
      if (val < 0 || X[idx] - X[minIdx] > T) {
        l = minIdx;                      // minIdx 不可达
      } else if (X[idx] - X[mid] > T) {  // minIdx 可达，但是 mid 不可到达
        l = mid;
      } else {
        r = mid - 1;
      }
    }
    return l;
  };

  int L = idx - 1, R = idx;  // (L, R) 范围已经走过了，当前位于 idx
  while (true) {
    MyPrintf("L=%d, R=%d, T=%lld B=%lld idx=%d\n", L, R, T, B, idx);
    if (R == n + 1) {
      break;  // 右边魔物全部打败
    }

    // 从 idx 走到 R
    T -= X[R] - X[idx];
    MyPrintf("idx=%d to R=%d, T=%lld\n", idx, R, T);
    if (T < 0) {
      MyPrintf("T < 0\n");
      break;
    }

    idx = R;
    // 朝右走，目前位于 R
    bool rightMove = false;
    if (B >= A[R]) {  // 能够打败下一个
      rightMove = true;
      int r = GoRight(R);  // 可以到达 r - 1
      B += preSum[r - 1] - preSum[R - 1];
      T -= X[r - 1] - X[R];
      MyPrintf("search: r=%d, B=%lld T=%lld\n", r, B, T);
      if (r == n + 1) {  // 右边魔物全部打败
        MyPrintf("Right All\n");
        break;
      }

      // 需要走到下一个魔物才能掉头
      T -= X[r] - X[r - 1];
      MyPrintf("Go Right Next: T=%lld\n", T);
      if (T <= 0) {
        MyPrintf("T <= 0\n");
        break;
      }
      R = r;
      idx = R;
      MyPrintf("Go Right OK: R=%d idx=%d\n", R, idx);
    }

    if (L == 0) {
      break;  // 左边魔物全部打败
    }
    // 从 idx 走到 L
    T -= X[idx] - X[L];
    if (T < 0) {
      break;
    }
    idx = L;
    // 朝左走，目前位于 L
    bool leftMove = false;
    if (B >= A[L]) {
      leftMove = true;
      int l = GoLeft(L);
      // 可以到达 l + 1
      B += suffixSum[l + 1] - suffixSum[L + 1];
      T -= X[L] - X[l + 1];
      if (l == 0) {
        break;  // 左边魔物全部打败
      }

      // 需要走到下一个魔物才能掉头
      T -= X[l + 1] - X[l];
      if (T <= 0) {
        break;
      }
      L = l;
      idx = L;
    }

    if ((!rightMove) && (!leftMove)) {
      break;  // 两边都无法战胜，只能反复转圈
    }
  }
  return B;
}
void Solver() {  //
  ll c, t;
  scanf("%lld%lld", &c, &t);
  while (t--) {
    ll q;
    scanf("%lld%lld", &n, &q);
    A.resize(n + 1);
    X.resize(n + 1);
    preSum.resize(n + 2);
    preSum[0] = 0;
    preDiff.resize(n + 2);
    preDiff[0] = 0;
    for (int i = 1; i <= n; i++) {
      scanf("%lld", &A[i]);
      preSum[i] = preSum[i - 1] + A[i];
      preDiff[i] = preSum[i - 1] - A[i];
    }
    // for (int i = 1; i <= n; i++) {
    //   MyPrintf("A[%d]=%lld preSum[%d]=%lld preDiff[%d]=%lld\n", i, A[i], i, preSum[i], i, preDiff[i]);
    // }
    toRightSegTree.Init(preDiff);
    toRightSegTree.Build();

    suffixSum.resize(n + 2);
    suffixSum[n + 1] = 0;
    suffixDiff.resize(n + 2);
    suffixDiff[n + 1] = 0;
    for (int i = n; i >= 1; i--) {
      suffixSum[i] = suffixSum[i + 1] + A[i];
      suffixDiff[i] = suffixSum[i + 1] - A[i];
    }
    // for (int i = 1; i <= n; i++) {
    //   MyPrintf("A[%d]=%lld suffixSum[%d]=%lld suffixDiff[%d]=%lld\n", i, A[i], i, suffixSum[i], i, suffixDiff[i]);
    // }
    toLeftSegTree.Init(suffixDiff);
    toLeftSegTree.Build();

    // for (int i = 1; i <= n; i++) {
    //   auto [minVal, minIdx] = toRightSegTree.QueryMin(i, i);
    //   MyPrintf("toRightSegTree.QueryMin(%d, %d) = %lld %d\n", i, i, minVal, minIdx);
    // }

    for (int i = 1; i <= n; i++) {
      scanf("%lld", &X[i]);
    }
    for (int i = 0; i < q; i++) {
      ll b, y, r;
      scanf("%lld%lld%lld", &b, &y, &r);
      printf("%lld%c", Solver(b, y, r), i == q - 1 ? '\n' : ' ');
    }
  }
}

#ifdef USACO_LOCAL_JUDGE
double costTime = 0;
#endif
void ExSolver() {
#ifdef USACO_LOCAL_JUDGE
  auto t1 = std::chrono::steady_clock::now();
#endif
  Solver();
#ifdef USACO_LOCAL_JUDGE
  auto t2 = std::chrono::steady_clock::now();
  auto my = std::chrono::duration_cast<std::chrono::duration<double, ratio<1, 1000>>>(t2 - t1);
  costTime = my.count();
#ifndef USACO_TASK_FILE
  printf("my 用时: %.0lfms\n", costTime);
#endif
#endif
}

#ifdef USACO_TASK_FILE
#include <unistd.h>

#include <cstdio>
int AC = 0;
void DiffAns(int stdout_fd, int i) {
  dup2(stdout_fd, STDOUT_FILENO);
  close(stdout_fd);
  stdout = fdopen(STDOUT_FILENO, "w");
  int fileIndex = i;
#ifdef TASKNO
  fileIndex = TASKNO;
#endif
  string fileAns = string(TASK) + to_string(fileIndex) + ".ans";
  string fileOut = string(TASK) + to_string(fileIndex) + ".out";
  string cmd = string("diff -w " + fileAns + " " + fileOut + " > /dev/null");
  if (system(cmd.c_str())) {
    printf("case %d: Wrong answer, cost %.0lfms\n", i, costTime);
  } else {
    if (costTime > MAX_TIME) {
      printf("case %d: Time Limit Exceeded, cost %.0lfms\n", i, costTime);
    } else {
      AC++;
      printf("case %d: Accepted, cost %.0lfms\n", i, costTime);
    }
  }
}
void DiffSummary(int stdout_fd) {  // 统计通过的用例数量和得分
  dup2(stdout_fd, STDOUT_FILENO);
  close(stdout_fd);
  stdout = fdopen(STDOUT_FILENO, "w");
  printf("Total: %d / %d, 得分： %d\n", AC, USACO_TASK_FILE, AC * (100 / USACO_TASK_FILE));
}
#endif
int main(int argc, char** argv) {
  CheckUsacoTask();
  int fileIndex = 1;
#ifdef USACO_TASK_FILE
  // 保存当前的 stdout 文件指针
  int stdout_fd = dup(STDOUT_FILENO);
  for (int i = 1; i <= USACO_TASK_FILE; i++) {
    fileIndex = i;
#endif
    InitIO(fileIndex);
    ExSolver();
#ifdef USACO_TASK_FILE
    fclose(stdout);
    DiffAns(stdout_fd, i);
    stdout_fd = dup(STDOUT_FILENO);
  }
  DiffSummary(stdout_fd);
#endif
  return 0;
}

/*
0 1
6 6
2 1 30 1 1 1
-6 -4 -2 0 2 4
29 -7 2
29 -7 3
29 -7 4
28 -7 1000
29 -7 1000
30 -7 1000

ans: 31 32 32 64 65 66

0 1
6 6
2 2 30 1 1 1
-6 -4 -2 0 2 4
1 -7 1
1 -7 1
1 -7 2
1 -7 1000
1 -7 1000
2 -7 1000

ans: 1 1 1 1 1 6


*/