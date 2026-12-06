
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

enum Dir { UP, RIGHT, DOWN, LEFT };
int dirs[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
class Solution {
 public:
  int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
    int n = grid.size();
    int m = grid[0].size();
    int X = target[0], Y = target[1];

    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int, int>> q;

    auto Add = [&](int x, int y, int step) {
      if (x < 0 || x >= n || y < 0 || y >= m) return;
      if (dist[x][y] != -1) return;
      dist[x][y] = step;
      MyPrintf("Add %d %d %d\n", x, y, step);
      q.push({x, y});
    };
    for (int i = 0; i < m; i++) {
      if ((grid[0][i] >> UP) & 1) {
        Add(0, i, 1);
      }
      if ((grid[n - 1][i] >> DOWN) & 1) {
        Add(n - 1, i, 1);
      }
    }
    for (int i = 0; i < n; i++) {
      if ((grid[i][0] >> LEFT) & 1) {
        Add(i, 0, 1);
      }
      if ((grid[i][m - 1] >> RIGHT) & 1) {
        Add(i, m - 1, 1);
      }
    }

    while (!q.empty()) {
      auto [x, y] = q.front();
      q.pop();
      int step = dist[x][y];
      int cur = grid[x][y];
      for (int i = 0; i < 4; i++) {
        if ((cur >> i) & 1) {
          int nx = x + dirs[i][0];
          int ny = y + dirs[i][1];
          Add(nx, ny, step + 1);
        }
      }
    }

    return dist[X][Y];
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