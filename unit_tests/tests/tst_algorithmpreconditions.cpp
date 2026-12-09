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

std::shared_ptr<Graph> makeTwoNodeGraph(bool directed, bool weighted) {
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);
    return graph;
}

bool hasError(const std::optional<AlgorithmError>& error, AlgorithmErrorType expected) {
    return error.has_value() && error->m_type == expected;
}

}

class TestAlgorithmPreconditions : public QObject {
    Q_OBJECT

private slots:
    void bfsOnEmptyGraphFails();
    void dfsOnEmptyGraphFails();
    void dijkstraOnEmptyGraphFails();
    void bellmanFordOnEmptyGraphFails();
    void bellmanFordOnUndirectedGraphFails();
    void bellmanFordMarksUnreachableNode();
    void aStarOnEmptyGraphFails();
    void aStarOnUnweightedGraphFails();
    void aStarWithMissingStartFails();
    void aStarWithMissingGoalFails();
    void floydWarshallOnUnweightedGraphFails();
    void kahnOnEmptyGraphFails();
    void kahnOnUndirectedGraphFails();
    void tarjanOnSingleNodeSucceeds();
    void primOnUnweightedGraphFails();
    void primOnSingleNodeSucceeds();
};

void TestAlgorithmPreconditions::bfsOnEmptyGraphFails() {
    BFS bfs(makeGraph(true, false));

    const auto error = bfs.execute(0);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
    QVERIFY(bfs.getSteps().empty());
}

void TestAlgorithmPreconditions::dfsOnEmptyGraphFails() {
    DFS dfs(makeGraph(true, false));

    const auto error = dfs.execute(0);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
}

void TestAlgorithmPreconditions::dijkstraOnEmptyGraphFails() {
    Dijkstra dijkstra(makeGraph(true, true));

    const auto error = dijkstra.execute(0);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
}

void TestAlgorithmPreconditions::bellmanFordOnEmptyGraphFails() {
    BellmanFord bellmanFord(makeGraph(true, true));

    const auto error = bellmanFord.execute(0);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
}

void TestAlgorithmPreconditions::bellmanFordOnUndirectedGraphFails() {
    BellmanFord bellmanFord(makeTwoNodeGraph(false, true));

    const auto error = bellmanFord.execute(0);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphTypeInvalid));
}

void TestAlgorithmPreconditions::bellmanFordMarksUnreachableNode() {
    BellmanFord bellmanFord(makeTwoNodeGraph(true, true));

    const auto error = bellmanFord.execute(0);

    QVERIFY(!error.has_value());
    QVERIFY(!bellmanFord.hasNegativeCycle());
    QVERIFY(bellmanFord.resultString().contains("Node 1 : unreachable"));
}

void TestAlgorithmPreconditions::aStarOnEmptyGraphFails() {
    AStar aStar(makeGraph(true, true));

    const auto error = aStar.execute(0, 1);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
}

void TestAlgorithmPreconditions::aStarOnUnweightedGraphFails() {
    AStar aStar(makeTwoNodeGraph(true, false));

    const auto error = aStar.execute(0, 1);

    QVERIFY(hasError(error, AlgorithmErrorType::GraphTypeInvalid));
}

void TestAlgorithmPreconditions::aStarWithMissingStartFails() {
    AStar aStar(makeTwoNodeGraph(true, true));

    const auto error = aStar.execute(9, 1);

    QVERIFY(hasError(error, AlgorithmErrorType::StartNodeMissing));
}

void TestAlgorithmPreconditions::aStarWithMissingGoalFails() {
    AStar aStar(makeTwoNodeGraph(true, true));

    const auto error = aStar.execute(0, 9);

    QVERIFY(hasError(error, AlgorithmErrorType::GoalNodeMissing));
}

void TestAlgorithmPreconditions::floydWarshallOnUnweightedGraphFails() {
    FloydWarshall floydWarshall(makeTwoNodeGraph(true, false));

    const auto error = floydWarshall.execute();

    QVERIFY(hasError(error, AlgorithmErrorType::GraphTypeInvalid));
}

void TestAlgorithmPreconditions::kahnOnEmptyGraphFails() {
    Kahn kahn(makeGraph(true, false));

    const auto error = kahn.execute();

    QVERIFY(hasError(error, AlgorithmErrorType::GraphNotInitialized));
}

void TestAlgorithmPreconditions::kahnOnUndirectedGraphFails() {
    Kahn kahn(makeTwoNodeGraph(false, false));

    const auto error = kahn.execute();

    QVERIFY(hasError(error, AlgorithmErrorType::GraphTypeInvalid));
}

void TestAlgorithmPreconditions::tarjanOnSingleNodeSucceeds() {
    auto graph = makeGraph(true, false);
    graph->addNode(0u);
    Tarjan tarjan(graph);

    const auto error = tarjan.execute();

    QVERIFY(!error.has_value());
}

void TestAlgorithmPreconditions::primOnUnweightedGraphFails() {
    Prim prim(makeTwoNodeGraph(false, false));

    const auto error = prim.execute();

    QVERIFY(hasError(error, AlgorithmErrorType::GraphTypeInvalid));
}

void TestAlgorithmPreconditions::primOnSingleNodeSucceeds() {
    auto graph = makeGraph(false, true);
    graph->addNode(0u);
    Prim prim(graph);

    const auto error = prim.execute();

    QVERIFY(!error.has_value());
}

QTEST_APPLESS_MAIN(TestAlgorithmPreconditions)
#include "tst_algorithmpreconditions.moc"
