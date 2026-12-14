#pragma once
// =====================================================================
//  Graph  -  undirected, unweighted friendship graph (adjacency lists)
//  Owner : P1
//  Covers: Graphs, BFS, DFS (recursive), Queues, Stacks, Hash Maps, Heaps
//
//  Vertex id == user id. A friendship (u, v) is stored in BOTH adj[u] and adj[v].
//  Removed users stay as inactive vertices so the ids of everyone else don't shift.
// =====================================================================
#include <string>
#include "ds/DynamicArray.h"
#include "ds/SinglyLinkedList.h"

class Graph {
private:
    DynamicArray<SinglyLinkedList<int>*> adj;     // adj[v] = list of v's friends
    DynamicArray<bool>                   active;  // false after removeVertex
    int                                  edges;

    void dfsRec(int v, DynamicArray<bool>& visited, DynamicArray<int>& componentOf, int componentId) const;

public:
    Graph();
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    // ---- structure ----
    int  addVertex();                        // returns the new vertex id (= old vertexCount)
    void removeVertex(int v);                // removes all of v's edges, marks inactive
    bool addEdge(int u, int v);              // false if invalid, self-loop or already friends
    bool removeEdge(int u, int v);
    bool areFriends(int u, int v) const;
    bool isValid(int v) const;
    int  degree(int v) const;
    int  vertexCount() const { return adj.size(); }
    int  edgeCount() const   { return edges; }
    const SinglyLinkedList<int>* neighbors(int v) const;

    // ---- algorithms ----
    void mutualFriends(int u, int v, DynamicArray<int>& out) const;
    void suggestFriends(int u, int k, DynamicArray<int>& out, DynamicArray<int>& mutualCounts) const;
    bool shortestPath(int src, int dst, DynamicArray<int>& path) const;
    int  degreesOfSeparation(int src, int dst) const;
    int  connectedComponents(DynamicArray<int>& componentOf) const;
    int  mostConnected() const;
    void isolatedVertices(DynamicArray<int>& out) const;

    // ---- visualisation ----
    bool exportDot(const std::string& filePath, const DynamicArray<std::string>& names) const;
};
