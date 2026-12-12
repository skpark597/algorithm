/** 221. Maximal Square
Given an m x n binary matrix filled with 0's and 1's, find the largest square containing only 1's and return its area.

Example 1:
Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
Output: 4

Example 2:
Input: matrix = [["0","1"],["1","0"]]
Output: 1

Example 3:
Input: matrix = [["0"]]
Output: 0

Constraints:
* m == matrix.length
* n == matrix[i].length
* 1 <= m, n <= 300
* matrix[i][j] is '0' or '1'. */

#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

int maximalSquare(vector<vector<char>>& matrix) {
  int max_side = 0, rows = matrix.size(), cols = matrix[0].size();
  vector<vector<int>> side(rows + 1, vector<int>(cols + 1));

  for (int r = rows - 1; r >= 0; --r) {
    for (int c = cols - 1; c >= 0; --c) {
      if (matrix[r][c] == '0') continue;

      side[r][c] = 1 + min({side[r + 1][c], side[r][c + 1], side[r + 1][c + 1]});
      max_side = max(max_side, side[r][c]);
    }
  }

  return max_side * max_side;
}

int main() {
  vector<vector<char>> matrix0{
      {'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}};

  vector<vector<char>> matrix1{{'0', '1'}, {'1', '0'}};
  vector<vector<char>> matrix2{{'0'}};

  int ret0 = maximalSquare(matrix0);
  int ret1 = maximalSquare(matrix1);
  int ret2 = maximalSquare(matrix2);

  assert(ret0 == 4);
  assert(ret1 == 1);
  assert(ret2 == 0);

  return 0;
}