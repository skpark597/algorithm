/**210. Course Schedule II
There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1. You are given an array
prerequisites where prerequisites[i] = [ai, bi] indicates that you must take course bi first if you want to take course
ai.

For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.
Return the ordering of courses you should take to finish all courses. If there are many valid answers, return any of
them. If it is impossible to finish all courses, return an empty array.


Example 1:
Input: numCourses = 2, prerequisites = [[1,0]]
Output: [0,1]
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0. So the correct
course order is [0,1].


Example 2:
Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
Output: [0,2,1,3]
Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2.
Both courses 1 and 2 should be taken after you finished course 0. So one correct course order is [0,1,2,3]. Another
correct ordering is [0,2,1,3].

Example 3:
Input: numCourses = 1, prerequisites = []
Output: [0]

Constraints:
* 1 <= numCourses <= 2000
* 0 <= prerequisites.length <= numCourses * (numCourses - 1)
* prerequisites[i].length == 2
* 0 <= ai, bi < numCourses
* ai != bi
* All the pairs [ai, bi] are distinct. */

#include <algorithm>
#include <cassert>
#include <vector>

enum State { kUnvisited, kVisiting, kDone };

using namespace std;

bool hasCycle(int start, vector<vector<int>>& graph, vector<State>& state, vector<int>& order) {
  state[start] = kVisiting;

  for (int adj : graph[start]) {
    if (state[adj] == kVisiting) return true;
    if (state[adj] == kUnvisited && hasCycle(adj, graph, state, order)) return true;
  }

  state[start] = kDone;
  order.push_back(start);

  return false;
}

vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
  vector<vector<int>> graph(numCourses);
  vector<State> state(numCourses);
  vector<int> order;

  for (const vector<int>& edge : prerequisites) graph[edge[1]].push_back(edge[0]);

  for (int course = 0; course < numCourses; ++course) {
    if (state[course] == kUnvisited && hasCycle(course, graph, state, order)) return {};
  }

  reverse(order.begin(), order.end());
  return order;
}

int main() {
  vector<vector<int>> prerequisites0{{1, 0}};
  vector<vector<int>> prerequisites1{{1, 0}, {2, 0}, {3, 1}, {3, 2}};
  vector<vector<int>> prerequisites2{};
  vector<vector<int>> prerequisites3{{0, 1}, {1, 0}};

  int numCourses0 = 2;
  int numCourses1 = 4;
  int numCourses2 = 1;
  int numCourses3 = 2;

  vector<int> ret0 = findOrder(numCourses0, prerequisites0);
  vector<int> ret1 = findOrder(numCourses1, prerequisites1);
  vector<int> ret2 = findOrder(numCourses2, prerequisites2);
  vector<int> ret3 = findOrder(numCourses3, prerequisites3);

  vector<int> ans0{0, 1};
  vector<int> ans1{0, 2, 1, 3};
  vector<int> ans2{0};
  vector<int> ans3{};

  assert(ret0 == ans0);
  assert(ret1 == ans1);
  assert(ret2 == ans2);
  assert(ret3 == ans3);

  return 0;
}
