#include <QtTest>
#include "FloydWarshall.h"
#include "WeightedDirectedGraph.h"

class TestFloydWarshallOverflow : public QObject {
    Q_OBJECT

private slots:
    void pathWithLargeWeights();
};

void TestFloydWarshallOverflow::pathWithLargeWeights() {
    auto graph = std::make_shared<WeightedDirectedGraph>();
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addNode(2u);
    graph->addEdge(0, 1, 2000000000);
    graph->addEdge(1, 2, 2000000000);
    FloydWarshall algorithm(graph);

    QVERIFY(!algorithm.execute().has_value());
}

QTEST_APPLESS_MAIN(TestFloydWarshallOverflow)
#include "tst_floydwarshalloverflow.moc"
