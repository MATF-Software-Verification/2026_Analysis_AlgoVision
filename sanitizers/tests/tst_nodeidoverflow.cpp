#include <QtTest>
#include <limits>
#include "WeightedDirectedGraph.h"

class TestNodeIdOverflow : public QObject {
    Q_OBJECT

private slots:
    void loadNodeWithLargestIdThenAddNode();
};

void TestNodeIdOverflow::loadNodeWithLargestIdThenAddNode() {
    QVariantMap node;
    node["id"] = std::numeric_limits<unsigned>::max();
    node["x"]  = 0.0;
    node["y"]  = 0.0;
    QVariantMap data;
    data["nodes"] = QVariantList {node};
    data["edges"] = QVariantList {};
    WeightedDirectedGraph graph;

    graph.fromVariant(data);
    graph.addNode(1.0, 1.0);

    QCOMPARE(graph.getNodes().size(), std::size_t {2});
}

QTEST_APPLESS_MAIN(TestNodeIdOverflow)
#include "tst_nodeidoverflow.moc"
