#pragma once

#include <iostream>
#include <vector>
#include"Stack_Queue.hpp"
using namespace std;

// Store graph by a matrix:
vector<vector<int>> Create_Matrix_Graph(const int& V, const vector<vector<int>>& edges) {
    vector<vector<int>> matrix(V, vector<int>(V, 0));

    for (auto &e : edges) {
        int u = e[0];
        int v = e[1];

        matrix[u][v] = 1;
    }

    return matrix;
}

// Store graph by a vector of list:
vector<vector<int>> Create_List_Graph(const int& V, const vector<vector<int>>& edges) {
    vector<vector<int>> AdjacentList(V);

    for (auto &e: edges) {
        int u = e[0];
        int v = e[1];

        AdjacentList[u].push_back(v);
    }

    return AdjacentList;
}

// DFS for a graph:
void DFS_Rec(const vector<vector<int>>& ListGraph, int ori, vector<bool>& checked, vector<int>& res) {
    checked[ori] = true;
    res.push_back(ori);

    for (int ele : ListGraph[ori]) {
        if (checked[ele] == false) {
            DFS_Rec(ListGraph, ele, checked, res);
        }
    }
}
vector<int> DFS(const vector<vector<int>>& ListGraph, int ori) {
    vector<bool> visited(ListGraph.size(), false);
    vector<int> res;

    DFS_Rec(ListGraph, ori, visited, res);

    return res;
}

// BFS for a graph:
vector<int> BFS(const vector<vector<int>>& ListGraph, int ori) {
    Queue<int> p;
    vector<bool> visited(ListGraph.size(), false);
    vector<int> res;

    p.Enqueue(ori);
    visited[ori] = true;

    while(!p.IsEmpty()) {
        int v = p.Dequeue();
        res.push_back(v);

        for (int ele : ListGraph[v]) {
            if (visited[ele] == false) {
                p.Enqueue(ele);
                visited[ele] = true;
            }
        }
    }

    return res;
}


// Mininum spanning tree algorithm: 
class DSU {
	vector<int> parents;
	vector<int> rank;
public:
	DSU(int n) {
		parents.resize(n);
		rank.resize(n);
		for (int i = 0; i < n; i++) {
			parents[i] = i;         // Initially, parents of each element is themself
			rank[i] = 1;            // each element is constructed as the root 
		}
	}

	int findParents(int i) {
		return (parents[i] == i) ? i : (parents[i] = findParents(parents[i]));
	}

	void unite(int x, int y) {
		int s1 = findParents(x), s2 = findParents(y);
		if (s1 == s2) return;

		if (rank[s1] > rank[s2]) parents[s1] = s2;
		else if (rank[s1] < rank[s2]) parents[s2] = s1;
		else {
			parents[s2] = s1;
			rank[s2]++;
		}
	}
};

// swap the position of 2 equal vector
void Swap(vector<int>& a, vector<int>& b) {

	for (int i = 0; i < a.size(); i++) {
		int c = a[i];
		a[i] = b[i];
		b[i] = c;
	}
}

// V is the number of edges
void qSort_Rec(vector<vector<int>>& edges, int left, int right, int V) {
	if (left >= right) return;

	int pivot = edges[left][2];
	int i = left + 1, j = right;

	while (i <= j) {
		while (i <= j && edges[i][2] < pivot) i++;
		while (i <= j && edges[j][2] > pivot) j--;
		if (i < j) {
			Swap(edges[i], edges[j]);
			i++;
			j--;
		}
	}

	Swap(edges[left], edges[j]);

	qSort_Rec(edges, left, j - 1, V);
	qSort_Rec(edges, j + 1, right, V);
}
void qSort(vector<vector<int>>& edges, int V) {
	qSort_Rec(edges, 0, V - 1, V);
}

int KruskalMST(vector<vector<int>>& edges, int V, int vertices) {
	qSort(edges, V);

	DSU dsu(vertices);
	int count = 0, value = 0;
	cout << "\nMST: " << endl;

	for (auto& e : edges) {
		int x = e[0], y = e[1], z = e[2];
		
		if (dsu.findParents(x) != dsu.findParents(y)) {
			dsu.unite(x, y);
			value += z;
			count++;

			cout << x << "---" << y << " : " << z << endl;

			if (count == vertices - 1) break;
		}
	}

	return value;
}
