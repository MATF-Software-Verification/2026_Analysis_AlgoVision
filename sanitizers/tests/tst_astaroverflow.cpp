#include <QtTest>
#include "AStar.h"
#include "WeightedDirectedGraph.h"

class TestAStarOverflow : public QObject {
    Q_OBJECT

private slots:
    void pathWithLargeWeights();
};

void TestAStarOverflow::pathWithLargeWeights() {
    auto graph = std::make_shared<WeightedDirectedGraph>();
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addNode(2u);
    graph->addEdge(0, 1, 2000000000);
    graph->addEdge(1, 2, 2000000000);
    AStar algorithm(graph);

    QVERIFY(!algorithm.execute(0, 2).has_value());
}

QTEST_APPLESS_MAIN(TestAStarOverflow)
#include "tst_astaroverflow.moc"
