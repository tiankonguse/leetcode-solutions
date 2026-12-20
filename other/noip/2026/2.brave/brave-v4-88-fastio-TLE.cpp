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
const int max3 = 2010, max4 = 20010, max5 = 500010, max6 = 2000010;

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

char readWritebuf[1000];
inline ll FastRead() {
  scanf("%s", readWritebuf);
  ll v = 0;
  const char* p = readWritebuf;
  ll sign = 1;
  if (*p == '-') {
    sign = -1;
    p++;
  }
  while (*p) {
    v = v * 10 + (*p - '0');
    p++;
  }
  return v * sign;
}

vector<ll> A(max5), X(max5);
vector<ll> preSum(max5);
ll n;

const int kMaxLog = 30;
ll stMaxRight[kMaxLog][max5];
ll stMaxLeft[kMaxLog][max5];

inline int lg2(ll x) { return 63 - __builtin_clzll(x); }  // 内建函数，O(1)
int SolverMaxRight(ll V, int idx) {                     //
  while (idx <= n && V >= A[idx]) {
    const int k = min(lg2(V / A[idx]), kMaxLog - 1);
    const int next = stMaxRight[k][idx];
    if (next == n + 1) return next;
    V += preSum[next - 1] - preSum[idx - 1];
    idx = next;
  }
  return idx;
}
int SolverMaxLeft(ll V, int idx) {  //
  while (1 <= idx && V >= A[idx]) {
    const int k = min(lg2(V / A[idx]), kMaxLog - 1);
    const int pre = stMaxLeft[k][idx];
    if (pre == 0) return pre;
    V += preSum[idx] - preSum[pre];  // (pre, idx]
    idx = pre;
  }
  return idx;
}

void InitSparseTable() {
  for (int i = n; i >= 1; i--) {
    for (int k = 0; k < kMaxLog; k++) {  // 当前值是 A[i] * 2^k
      if (k == 0) {
        stMaxRight[k][i] = SolverMaxRight(A[i], i + 1);
      } else {
        stMaxRight[k][i] = SolverMaxRight(A[i] << k, stMaxRight[k - 1][i]);
      }
    }
  }
  for (int i = 1; i <= n; i++) {
    for (int k = 0; k < kMaxLog; k++) {  // 当前值是 A[i] * 2^k
      if (k == 0) {
        stMaxLeft[k][i] = SolverMaxLeft(A[i], i - 1);
      } else {
        stMaxLeft[k][i] = SolverMaxLeft(A[i] << k, stMaxLeft[k - 1][i]);
      }
    }
  }
}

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
    int l = idx, r = SolverMaxRight(B, idx);  // 不考虑 T 的限制
    while (l < r) {
      int mid = (l + r) / 2;
      if (X[mid] - X[idx] <= T) {
        l = mid + 1;
      } else {
        r = mid;
      }
    }
    return l;
  };

  auto GoLeft = [&](const int idx) -> int {
    // 保证 第一个可以打败
    int l = SolverMaxLeft(B, idx), r = idx;  // (l, r]
    while (l < r) {
      int mid = (l + r + 1) / 2;  // 向上取整
      if (X[idx] - X[mid] <= T) {
        r = mid - 1;
      } else {
        l = mid;
      }
    }
    return r;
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
      B += preSum[L] - preSum[l];  // [l + 1, L]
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
  c = FastRead();
  t = FastRead();
  while (t--) {
    ll q;
    n = FastRead();
    q = FastRead();
    A.resize(n + 1);
    X.resize(n + 1);
    preSum.resize(n + 2);
    preSum[0] = 0;
    for (int i = 1; i <= n; i++) {
      A[i] = FastRead();
      preSum[i] = preSum[i - 1] + A[i];
    }

    for (int i = 1; i <= n; i++) {
      X[i] = FastRead();
    }
    InitSparseTable();

    for (int i = 0; i < q; i++) {
      ll b, y, r;
      b = FastRead();
      y = FastRead();
      r = FastRead();
      ll ans = Solver(b, y, r);
      printf("%lld%c", ans, i == q - 1 ? '\n' : ' ');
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