#include <QtTest>
#include "AStar.h"
#include "BFS.h"
#include "BellmanFord.h"
#include "DFS.h"
#include "Dijkstra.h"
#include "FloydWarshall.h"
#include "Kahn.h"
#include "Prim.h"
#include "Tarjan.h"
#include "test_helpers.h"

namespace {

std::shared_ptr<Graph> makeGraphWithNodes(bool directed, bool weighted, unsigned count) {
    auto graph = makeGraph(directed, weighted);
    for(unsigned id = 0; id < count; ++id) {
        graph->addNode(id);
    }
    return graph;
}

bool hasNegativeCycleError(const std::optional<AlgorithmError>& error) {
    return error.has_value() && error->m_type == AlgorithmErrorType::GraphHasNegativeCycle;
}

}

class TestAlgorithmResults : public QObject {
    Q_OBJECT

private slots:
    void bfsResultListsVisitOrder();
    void dfsResultListsVisitOrder();
    void dijkstraResultMarksUnreachableNode();
    void bellmanFordHandlesNegativeEdge();
    void bellmanFordReportsNegativeCycleWithoutError();
    void bellmanFordUsesCheaperParallelEdge();
    void floydWarshallResultListsAllPairs();
    void floydWarshallUsesShorterPathThroughIntermediateNode();
    void floydWarshallDetectsNegativeCycle();
    void floydWarshallUsesCheaperParallelEdge();
    void kahnResultShowsTopologicalOrder();
    void primResultShowsMinimumSpanningTreeWeight();
    void tarjanResultCountsComponents();
    void aStarFindsCheaperPathThroughDetour();
};

void TestAlgorithmResults::bfsResultListsVisitOrder() {
    auto graph = makeGraphWithNodes(true, false, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(0, 2, 1);
    BFS bfs(graph);

    QVERIFY(!bfs.execute(0).has_value());

    QCOMPARE(bfs.resultString(), QString("BFS order: 0 1 2 "));
    QVERIFY(bfs.getVisited().at(2));
}

void TestAlgorithmResults::dfsResultListsVisitOrder() {
    auto graph = makeGraphWithNodes(true, false, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 2, 1);
    DFS dfs(graph);

    QVERIFY(!dfs.execute(0).has_value());

    QCOMPARE(dfs.resultString(), QString("DFS order: 0 1 2 "));
    QVERIFY(dfs.getVisited().at(2));
}

void TestAlgorithmResults::dijkstraResultMarksUnreachableNode() {
    auto graph = makeGraphWithNodes(true, true, 3);
    graph->addEdge(0, 1, 4);
    Dijkstra dijkstra(graph);

    QVERIFY(!dijkstra.execute(0).has_value());

    QCOMPARE(dijkstra.resultString(), QString("Shortest distances from node 0:\n"
                                              "Node 0: 0\n"
                                              "Node 1: 4\n"
                                              "Node 2: unreachable\n"));
}

void TestAlgorithmResults::bellmanFordHandlesNegativeEdge() {
    auto graph = makeGraphWithNodes(true, true, 3);
    graph->addEdge(0, 1, 4);
    graph->addEdge(0, 2, 1);
    graph->addEdge(2, 1, -2);
    BellmanFord bellmanFord(graph);

    QVERIFY(!bellmanFord.execute(0).has_value());

    QVERIFY(!bellmanFord.hasNegativeCycle());
    QCOMPARE(bellmanFord.resultString(), QString("Shortest distances from node 0:\n"
                                                 "Node 0 : 0\n"
                                                 "Node 1 : -1\n"
                                                 "Node 2 : 1\n"));
}

void TestAlgorithmResults::bellmanFordReportsNegativeCycleWithoutError() {
    auto graph = makeGraphWithNodes(true, true, 2);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 0, -3);
    BellmanFord bellmanFord(graph);

    const auto error = bellmanFord.execute(0);

    QVERIFY(!error.has_value());
    QVERIFY(bellmanFord.hasNegativeCycle());
    QVERIFY(bellmanFord.resultString().endsWith("Graph contains a negative cycle!"));
}

void TestAlgorithmResults::bellmanFordUsesCheaperParallelEdge() {
    auto graph = makeGraphWithNodes(true, true, 2);
    graph->addEdge(0, 1, 2);
    graph->addEdge(0, 1, 9);
    BellmanFord bellmanFord(graph);

    QVERIFY(!bellmanFord.execute(0).has_value());

    QVERIFY(bellmanFord.resultString().contains("Node 1 : 2\n"));
}

void TestAlgorithmResults::floydWarshallResultListsAllPairs() {
    auto graph = makeGraphWithNodes(true, true, 2);
    graph->addEdge(0, 1, 3);
    FloydWarshall floydWarshall(graph);

    QVERIFY(!floydWarshall.execute().has_value());

    const QString result = floydWarshall.resultString();
    QVERIFY(result.contains("(0 -> 0): 0"));
    QVERIFY(result.contains("(0 -> 1): 3"));
    QVERIFY(result.contains("(1 -> 0): unreachable"));
}

void TestAlgorithmResults::floydWarshallUsesShorterPathThroughIntermediateNode() {
    auto graph = makeGraphWithNodes(true, true, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 2, 1);
    graph->addEdge(0, 2, 5);
    FloydWarshall floydWarshall(graph);

    QVERIFY(!floydWarshall.execute().has_value());

    QVERIFY(floydWarshall.resultString().contains("(0 -> 2): 2\n"));
}

void TestAlgorithmResults::floydWarshallDetectsNegativeCycle() {
    auto graph = makeGraphWithNodes(true, true, 2);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 0, -3);
    FloydWarshall floydWarshall(graph);

    const auto error = floydWarshall.execute();

    QVERIFY(hasNegativeCycleError(error));
}

void TestAlgorithmResults::floydWarshallUsesCheaperParallelEdge() {
    auto graph = makeGraphWithNodes(true, true, 2);
    graph->addEdge(0, 1, 2);
    graph->addEdge(0, 1, 9);
    FloydWarshall floydWarshall(graph);

    QVERIFY(!floydWarshall.execute().has_value());

    QEXPECT_FAIL("", "BUG-3: initial distance is overwritten by the last parallel edge (9) "
                     "instead of keeping the cheaper one (2)", Continue);
    QVERIFY(floydWarshall.resultString().contains("(0 -> 1): 2\n"));
}

void TestAlgorithmResults::kahnResultShowsTopologicalOrder() {
    auto graph = makeGraphWithNodes(true, false, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 2, 1);
    Kahn kahn(graph);

    QVERIFY(!kahn.execute().has_value());

    QCOMPARE(kahn.resultString(), QString("Topological order:\n0 -> 1 -> 2"));
}

void TestAlgorithmResults::primResultShowsMinimumSpanningTreeWeight() {
    auto graph = makeGraphWithNodes(false, true, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 2, 2);
    graph->addEdge(0, 2, 5);
    Prim prim(graph);

    QVERIFY(!prim.execute().has_value());

    QCOMPARE(prim.resultString(), QString("Total MST weight: 3"));
}

void TestAlgorithmResults::tarjanResultCountsComponents() {
    auto graph = makeGraphWithNodes(true, false, 3);
    graph->addEdge(0, 1, 1);
    graph->addEdge(1, 0, 1);
    Tarjan tarjan(graph);

    QVERIFY(!tarjan.execute().has_value());

    QCOMPARE(tarjan.resultString(), QString("Number of SCC: 2"));
}

void TestAlgorithmResults::aStarFindsCheaperPathThroughDetour() {
    auto graph = makeGraphWithNodes(true, true, 4);
    graph->addEdge(0, 1, 1);
    graph->addEdge(0, 2, 5);
    graph->addEdge(1, 2, 1);
    graph->addEdge(2, 3, 10);
    AStar aStar(graph);

    QVERIFY(!aStar.execute(0, 3).has_value());

    const std::vector<unsigned> expectedPath {0, 1, 2, 3};
    QVERIFY(aStar.getPath() == expectedPath);
    QCOMPARE(aStar.getTotalCost(), 12);
    QCOMPARE(aStar.resultString(), QString("Total path cost: 12"));
}

QTEST_APPLESS_MAIN(TestAlgorithmResults)
#include "tst_algorithmresults.moc"
