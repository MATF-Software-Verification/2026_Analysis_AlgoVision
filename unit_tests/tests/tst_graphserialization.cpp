#include <QtTest>
#include <limits>
#include "test_helpers.h"

namespace {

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
    void toVariantOfEmptyGraphHasEmptyLists();
    void fromVariantWithEmptyVariantKeepsGraph();
    void fromVariantReplacesExistingGraph();
    void fromVariantSkipsEdgeWithMissingNode();
    void fromVariantUsesWeightOneWhenMissing();
    void fromVariantAddsUndirectedEdgeInBothDirections();
    void fromVariantContinuesIdsAfterLoadedOnes();
    void fromVariantWithoutNodesOrEdgesStartsIdsFromZero();
    void fromVariantWithDuplicateEdgeIdKeepsGraphConsistent();
    void fromVariantWithMaxNodeIdDoesNotReuseIds();
};

void TestGraphSerialization::roundTripKeepsNodesAndEdges_data() {
    addGraphTypeRows();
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
    QCOMPARE(copy->getNode(2)->getPosition().second, 60.0);
    QVERIFY(copy->getEdge(0, 1) != nullptr);
    QCOMPARE(copy->getEdge(1, 2)->getWeight(), 7);
}

void TestGraphSerialization::toVariantOfEmptyGraphHasEmptyLists() {
    WeightedDirectedGraph graph;

    const QVariantMap data = graph.toVariant().toMap();

    QVERIFY(data.contains("nodes"));
    QVERIFY(data.contains("edges"));
    QVERIFY(data.value("nodes").toList().isEmpty());
    QVERIFY(data.value("edges").toList().isEmpty());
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

    graph.fromVariant(graphData({nodeData(0)}, {edgeData(0, 0, 5), edgeData(1, 5, 0)}));

    QCOMPARE(graph.getEdges().size(), std::size_t {0});
}

void TestGraphSerialization::fromVariantUsesWeightOneWhenMissing() {
    WeightedDirectedGraph graph;

    graph.fromVariant(graphData({nodeData(0), nodeData(1)}, {edgeData(0, 0, 1)}));

    QCOMPARE(graph.getEdge(0, 1)->getWeight(), 1);
}

void TestGraphSerialization::fromVariantAddsUndirectedEdgeInBothDirections() {
    WeightedUndirectedGraph graph;

    graph.fromVariant(graphData({nodeData(0), nodeData(1)}, {edgeData(0, 0, 1)}));

    const auto adjacency = graph.getAdjacencyList();
    QCOMPARE(adjacency.at(0).at(0), 1u);
    QCOMPARE(adjacency.at(1).at(0), 0u);
}

void TestGraphSerialization::fromVariantContinuesIdsAfterLoadedOnes() {
    WeightedDirectedGraph graph;
    graph.fromVariant(graphData({nodeData(0), nodeData(5)}, {edgeData(3, 0, 5)}));

    Node* addedNode = graph.addNode(1.0, 1.0);
    graph.addEdge(5, 0, 2);

    QCOMPARE(addedNode->getId(), 6u);
    QVERIFY(graph.getEdge(4) != nullptr);
    QCOMPARE(graph.getEdge(4)->startNode(), 5u);
}

void TestGraphSerialization::fromVariantWithoutNodesOrEdgesStartsIdsFromZero() {
    WeightedDirectedGraph graph;
    graph.addNode(3u);
    graph.fromVariant(graphData({}, {}));

    Node* addedNode = graph.addNode(1.0, 1.0);

    QCOMPARE(addedNode->getId(), 0u);
}

void TestGraphSerialization::fromVariantWithDuplicateEdgeIdKeepsGraphConsistent() {
    WeightedDirectedGraph graph;
    const QVariantList nodes {nodeData(0), nodeData(1), nodeData(2)};
    const QVariantList edges {edgeData(0, 0, 1), edgeData(0, 0, 2)};

    graph.fromVariant(graphData(nodes, edges));

    QCOMPARE(graph.getEdges().size(), std::size_t {1});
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
