#include <QtTest>
#include <limits>
#include <memory>
#include "UnweightedDirectedGraph.h"
#include "UnweightedUndirectedGraph.h"
#include "WeightedDirectedGraph.h"
#include "WeightedUndirectedGraph.h"

namespace {

std::unique_ptr<Graph> makeGraph(bool directed, bool weighted) {
    if(directed && weighted) {
        return std::make_unique<WeightedDirectedGraph>();
    }
    if(directed) {
        return std::make_unique<UnweightedDirectedGraph>();
    }
    if(weighted) {
        return std::make_unique<WeightedUndirectedGraph>();
    }
    return std::make_unique<UnweightedUndirectedGraph>();
}

QVariantMap nodeData(unsigned id) {
    return {{"id", id}, {"x", 0.0}, {"y", 0.0}};
}

QVariantMap edgeData(unsigned id, unsigned from, unsigned to) {
    return {{"id", id}, {"from", from}, {"to", to}};
}

QVariantMap graphData(const QVariantList& nodes, const QVariantList& edges) {
    return {{"nodes", nodes}, {"edges", edges}};
}

}

class TestGraphSerialization : public QObject {
    Q_OBJECT

private slots:
    void roundTripKeepsNodesAndEdges_data();
    void roundTripKeepsNodesAndEdges();
    void fromVariantWithEmptyVariantKeepsGraph();
    void fromVariantReplacesExistingGraph();
    void fromVariantSkipsEdgeWithMissingNode();
    void fromVariantUsesWeightOneWhenMissing();
    void fromVariantContinuesNodeIdsAfterLoadedOnes();
    void fromVariantWithDuplicateEdgeIdKeepsGraphConsistent();
    void fromVariantWithMaxNodeIdDoesNotReuseIds();
};

void TestGraphSerialization::roundTripKeepsNodesAndEdges_data() {
    QTest::addColumn<bool>("directed");
    QTest::addColumn<bool>("weighted");

    QTest::newRow("unweighted undirected") << false << false;
    QTest::newRow("unweighted directed") << true << false;
    QTest::newRow("weighted undirected") << false << true;
    QTest::newRow("weighted directed") << true << true;
}

void TestGraphSerialization::roundTripKeepsNodesAndEdges() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);

    auto original = makeGraph(directed, weighted);
    original->addNode(0u, 10.0, 20.0);
    original->addNode(1u, 30.0, 40.0);
    original->addNode(2u, 50.0, 60.0);
    original->getNode(1)->setName("B");
    original->addEdge(0, 1, 5);
    original->addEdge(1, 2, 7);

    auto copy = makeGraph(directed, weighted);
    copy->fromVariant(original->toVariant());

    QCOMPARE(copy->getNodes().size(), std::size_t {3});
    QCOMPARE(copy->getEdges().size(), std::size_t {2});
    QCOMPARE(copy->getNode(1)->getName(), QString("B"));
    QCOMPARE(copy->getNode(2)->getPosition().first, 50.0);
    QVERIFY(copy->getEdge(0, 1) != nullptr);
    QCOMPARE(copy->getEdge(1, 2)->getWeight(), 7);
}

void TestGraphSerialization::fromVariantWithEmptyVariantKeepsGraph() {
    WeightedDirectedGraph graph;
    graph.addNode(0u);

    graph.fromVariant(QVariant());

    QCOMPARE(graph.getNodes().size(), std::size_t {1});
}

void TestGraphSerialization::fromVariantReplacesExistingGraph() {
    WeightedDirectedGraph graph;
    graph.addNode(7u);

    graph.fromVariant(graphData({nodeData(0)}, {}));

    QCOMPARE(graph.getNodes().size(), std::size_t {1});
    QVERIFY(graph.getNode(7) == nullptr);
}

void TestGraphSerialization::fromVariantSkipsEdgeWithMissingNode() {
    WeightedDirectedGraph graph;

    graph.fromVariant(graphData({nodeData(0)}, {edgeData(0, 0, 5)}));

    QCOMPARE(graph.getEdges().size(), std::size_t {0});
}

void TestGraphSerialization::fromVariantUsesWeightOneWhenMissing() {
    WeightedDirectedGraph graph;

    graph.fromVariant(graphData({nodeData(0), nodeData(1)}, {edgeData(0, 0, 1)}));

    QCOMPARE(graph.getEdge(0, 1)->getWeight(), 1);
}

void TestGraphSerialization::fromVariantContinuesNodeIdsAfterLoadedOnes() {
    WeightedDirectedGraph graph;
    graph.fromVariant(graphData({nodeData(0), nodeData(5)}, {}));

    Node* added = graph.addNode(1.0, 1.0);

    QCOMPARE(added->getId(), 6u);
}

void TestGraphSerialization::fromVariantWithDuplicateEdgeIdKeepsGraphConsistent() {
    WeightedDirectedGraph graph;
    const QVariantList nodes {nodeData(0), nodeData(1), nodeData(2)};
    const QVariantList edges {edgeData(0, 0, 1), edgeData(0, 0, 2)};

    graph.fromVariant(graphData(nodes, edges));

    QCOMPARE(graph.getEdge(0)->endNode(), 1u);
    QEXPECT_FAIL("", "BUG-1: adjacency list is overwritten by the duplicate edge (0->2), "
                     "edge list keeps 0->1", Continue);
    QCOMPARE(graph.getAdjacencyList().at(0).at(0), 1u);
}

void TestGraphSerialization::fromVariantWithMaxNodeIdDoesNotReuseIds() {
    WeightedDirectedGraph graph;
    const unsigned maxId = std::numeric_limits<unsigned>::max();
    graph.fromVariant(graphData({nodeData(0), nodeData(maxId)}, {}));

    graph.addNode(5.0, 5.0);

    QEXPECT_FAIL("", "BUG-2: next id overflows to 0, addNode returns existing node 0 "
                     "instead of creating a new one", Continue);
    QCOMPARE(graph.getNodes().size(), std::size_t {3});
}

QTEST_APPLESS_MAIN(TestGraphSerialization)
#include "tst_graphserialization.moc"
