// Graph tests  -  P1. Uses the example network from PLAN.md:
//   0=Ali 1=Sara 2=Ahmed 3=Zain 4=Hina      edges: 0-1, 0-3, 1-2, 2-4
#include "TestUtil.h"
#include "graph/Graph.h"

static void buildExample(Graph& g) {
    for (int i = 0; i < 6; i++) g.addVertex();   // vertex 5 = isolated user
    g.addEdge(0, 1); g.addEdge(0, 3); g.addEdge(1, 2); g.addEdge(2, 4);
}

TEST(structure) {
    Graph g; buildExample(g);
    CHECK(g.vertexCount() == 6 && g.edgeCount() == 4);
    CHECK(g.areFriends(0, 1) && g.areFriends(1, 0));   // undirected
    CHECK(!g.addEdge(0, 1));                           // duplicate rejected
    CHECK(!g.addEdge(2, 2));                           // self-loop rejected
    CHECK(g.degree(0) == 2 && g.degree(5) == 0);
}

TEST(mutualAndSuggestions) {
    Graph g; buildExample(g);
    DynamicArray<int> m;
    g.mutualFriends(0, 2, m);
    CHECK(m.size() == 1 && m.size() > 0 && m[0] == 1);   // Sara
    DynamicArray<int> sug, cnt;
    g.suggestFriends(0, 5, sug, cnt);
    CHECK(sug.size() == 1 && sug.size() > 0 && sug[0] == 2 && cnt[0] == 1);   // Ahmed via Sara
}

TEST(paths) {
    Graph g; buildExample(g);
    DynamicArray<int> path;
    CHECK(g.shortestPath(0, 4, path));
    CHECK(path.size() == 4 && path.size() > 0 && path[0] == 0 && path[3] == 4);   // 0-1-2-4
    CHECK(g.degreesOfSeparation(0, 4) == 3);
    CHECK(g.degreesOfSeparation(0, 5) == -1);
}

TEST(componentsAndStats) {
    Graph g; buildExample(g);
    DynamicArray<int> comp;
    CHECK(g.connectedComponents(comp) == 2);       // {0,1,2,3,4} and {5}
    DynamicArray<int> iso;
    g.isolatedVertices(iso);
    CHECK(iso.size() == 1);
    g.removeVertex(1);
    CHECK(!g.areFriends(0, 1) && g.edgeCount() == 2 && !g.isValid(1));
    CHECK(g.connectedComponents(comp) == 3);       // {0,3} {2,4} {5}
}

int main() {
    RUN(structure);
    RUN(mutualAndSuggestions);
    RUN(paths);
    RUN(componentsAndStats);
    return testSummary();
}
