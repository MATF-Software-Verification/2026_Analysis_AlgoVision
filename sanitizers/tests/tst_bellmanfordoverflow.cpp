#include <QtTest>
#include "BellmanFord.h"
#include "WeightedDirectedGraph.h"

class TestBellmanFordOverflow : public QObject {
    Q_OBJECT

private slots:
    void pathWithLargeWeights();
};

void TestBellmanFordOverflow::pathWithLargeWeights() {
    auto graph = std::make_shared<WeightedDirectedGraph>();
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addNode(2u);
    graph->addEdge(0, 1, 2000000000);
    graph->addEdge(1, 2, 2000000000);
    BellmanFord algorithm(graph);

    QVERIFY(!algorithm.execute(0).has_value());
}

QTEST_APPLESS_MAIN(TestBellmanFordOverflow)
#include "tst_bellmanfordoverflow.moc"
