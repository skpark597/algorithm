/** 74. Search a 2D Matrix
You are given an m x n integer matrix matrix with the following two properties:

Each row is sorted in non-decreasing order.
The first integer of each row is greater than the last integer of the previous row.
Given an integer target, return true if target is in matrix or false otherwise.

You must write a solution in O(log(m * n)) time complexity.

Example 1:
Input: matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
Output: true

Example 2:
Input: matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 13
Output: false

Constraints:
* m == matrix.length
* n == matrix[i].length
* 1 <= m, n <= 100
* -10^4 <= matrix[i][j], target <= 10^4 */

#include <cassert>
#include <vector>

using namespace std;

bool searchMatrix(vector<vector<int>>& matrix, int target) {
  int m = matrix.size(), n = matrix[0].size();
  int left = 0, right = m * n - 1;

  while (left <= right) {
    int mid = left + (right - left) / 2;
    int val = matrix[mid / n][mid % n];

    if (val == target) return true;

    if (val < target) {
      left = mid + 1;
    } else if (val > target) {
      right = mid - 1;
    }
  }

  return false;
}

int main() {
  vector<vector<int>> matrix0{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
  vector<vector<int>> matrix1{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
  vector<vector<int>> matrix2{{1}};

  int target0 = 3;
  int target1 = 13;
  int target2 = 2;

  bool ret0 = searchMatrix(matrix0, target0);
  bool ret1 = searchMatrix(matrix1, target1);
  bool ret2 = searchMatrix(matrix2, target2);

  assert(ret0);
  assert(!ret1);
  assert(!ret2);

  return 0;
}
