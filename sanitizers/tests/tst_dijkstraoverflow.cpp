#include <QtTest>
#include "Dijkstra.h"
#include "WeightedDirectedGraph.h"

class TestDijkstraOverflow : public QObject {
    Q_OBJECT

private slots:
    void pathWithLargeWeights();
};

void TestDijkstraOverflow::pathWithLargeWeights() {
    auto graph = std::make_shared<WeightedDirectedGraph>();
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addNode(2u);
    graph->addEdge(0, 1, 2000000000);
    graph->addEdge(1, 2, 2000000000);
    Dijkstra algorithm(graph);

    QVERIFY(!algorithm.execute(0).has_value());
}

QTEST_APPLESS_MAIN(TestDijkstraOverflow)
#include "tst_dijkstraoverflow.moc"
