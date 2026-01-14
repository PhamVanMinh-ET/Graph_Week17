#include "Graph.hpp"

using namespace std;

int main() {
	vector<vector<int>> src = {
		{ },
		{2, 6, 7, 8, 9, 10},
        {1, 3, 11},
        {2, 4},
        {3, 5, 6},
        {4, 6},
        {1, 4, 5},
        {1},
        {1},
        {1},
        {1},
        {2, 10}
	};
	vector<int> result = DFS(src, 1);
	vector<int>res = BFS(src, 1);

	cout << "dfs: ";
	for (int i = 0; i < result.size(); i++) {
		cout << result[i] << " ";
	}
	cout << endl;

	cout << "bfs: ";
	for (int i = 0; i < res.size(); i++) {
		cout << res[i] << " ";
	}

	vector<vector<int>> edges = {
		{0, 1, 4}, {1, 2, 8}, {2, 3, 7}, {3, 4, 9}, {4, 5, 10}, {3, 5, 14},
		{2, 5, 4}, {5, 6, 2}, {6, 7, 1}, {7, 8, 7}, {2, 8, 2}, {6, 8, 6},
		{0, 7, 8}, {1, 7, 11}
	};
	int MST = KruskalMST(edges, 14, 9);
	
	cout << "\nMinimum spanning tree: " << MST << endl;
	
}