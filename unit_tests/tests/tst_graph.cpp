#include <QtTest>
#include "test_helpers.h"

class TestGraph : public QObject {
    Q_OBJECT

private slots:
    void addNodeWithExistingIdIsIgnored();
    void removeNodeWithUnknownIdIsIgnored();
    void constGetNodeFindsOnlyExistingNodes();
    void addEdgeToMissingNodeIsIgnored_data();
    void addEdgeToMissingNodeIsIgnored();
    void removeEdgeWithUnknownIdIsIgnored_data();
    void removeEdgeWithUnknownIdIsIgnored();
    void selfLoopIsRemovedWithItsNode_data();
    void selfLoopIsRemovedWithItsNode();
    void parallelEdgesAreKeptSeparately_data();
    void parallelEdgesAreKeptSeparately();
    void edgeIsFoundInReverseOnlyWhenUndirected_data();
    void edgeIsFoundInReverseOnlyWhenUndirected();
    void getEdgeBetweenUnconnectedNodesReturnsNull_data();
    void getEdgeBetweenUnconnectedNodesReturnsNull();
    void adjacencyListMatchesDirection_data();
    void adjacencyListMatchesDirection();
    void graphTypeFlags_data();
    void graphTypeFlags();
    void clearRemovesEverythingAndResetsIds();
    void mutableAccessorsChangeTheGraph();
};

void TestGraph::addNodeWithExistingIdIsIgnored() {
    WeightedDirectedGraph graph;
    graph.addNode(1u, 1.0, 1.0);

    graph.addNode(1u, 9.0, 9.0);

    QCOMPARE(graph.getNodes().size(), std::size_t {1});
    QCOMPARE(graph.getNode(1)->getPosition().first, 1.0);
}

void TestGraph::removeNodeWithUnknownIdIsIgnored() {
    WeightedDirectedGraph graph;
    graph.addNode(0u);
    graph.addNode(1u);
    graph.addEdge(0, 1, 1);

    graph.removeNode(42);

    QCOMPARE(graph.getNodes().size(), std::size_t {2});
    QCOMPARE(graph.getEdges().size(), std::size_t {1});
}

void TestGraph::constGetNodeFindsOnlyExistingNodes() {
    WeightedDirectedGraph graph;
    graph.addNode(3u, 1.0, 2.0);
    const Graph& constGraph = graph;

    const Node* existing = constGraph.getNode(3);
    const Node* missing  = constGraph.getNode(4);

    QVERIFY(existing != nullptr);
    QCOMPARE(existing->getId(), 3u);
    QVERIFY(missing == nullptr);
}

void TestGraph::addEdgeToMissingNodeIsIgnored_data() {
    addGraphTypeRows();
}

void TestGraph::addEdgeToMissingNodeIsIgnored() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);

    graph->addEdge(0, 5, 1);
    graph->addEdge(5, 0, 1);

    QCOMPARE(graph->getEdges().size(), std::size_t {0});
}

void TestGraph::removeEdgeWithUnknownIdIsIgnored_data() {
    addGraphTypeRows();
}

void TestGraph::removeEdgeWithUnknownIdIsIgnored() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addEdge(0, 1, 1);

    graph->removeEdge(42);

    QCOMPARE(graph->getEdges().size(), std::size_t {1});
}

void TestGraph::selfLoopIsRemovedWithItsNode_data() {
    addGraphTypeRows();
}

void TestGraph::selfLoopIsRemovedWithItsNode() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addEdge(0, 0, 1);
    QCOMPARE(graph->getEdges().size(), std::size_t {1});

    graph->removeNode(0);

    QCOMPARE(graph->getEdges().size(), std::size_t {0});
    QCOMPARE(graph->getNodes().size(), std::size_t {0});
    QVERIFY(graph->getAdjacencyList().empty());
}

void TestGraph::parallelEdgesAreKeptSeparately_data() {
    addGraphTypeRows();
}

void TestGraph::parallelEdgesAreKeptSeparately() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addEdge(0, 1, 2);
    graph->addEdge(0, 1, 9);
    QCOMPARE(graph->getEdges().size(), std::size_t {2});

    graph->removeEdge(0);

    QCOMPARE(graph->getEdges().size(), std::size_t {1});
    QCOMPARE(graph->getEdge(0, 1)->getWeight(), 9);
}

void TestGraph::edgeIsFoundInReverseOnlyWhenUndirected_data() {
    addGraphTypeRows();
}

void TestGraph::edgeIsFoundInReverseOnlyWhenUndirected() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addEdge(0, 1, 1);
    const Graph& constGraph = *graph;

    const bool foundReverse      = graph->getEdge(1, 0) != nullptr;
    const bool foundReverseConst = constGraph.getEdge(1, 0) != nullptr;

    QCOMPARE(foundReverse, !directed);
    QCOMPARE(foundReverseConst, !directed);
    QVERIFY(constGraph.getEdge(0, 1) != nullptr);
}

void TestGraph::getEdgeBetweenUnconnectedNodesReturnsNull_data() {
    addGraphTypeRows();
}

void TestGraph::getEdgeBetweenUnconnectedNodesReturnsNull() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addNode(2u);
    graph->addEdge(0, 1, 1);
    const Graph& constGraph = *graph;

    QVERIFY(graph->getEdge(0, 2) == nullptr);
    QVERIFY(constGraph.getEdge(0, 2) == nullptr);
    QVERIFY(graph->getEdge(99) == nullptr);
    QVERIFY(constGraph.getEdge(99) == nullptr);
}

void TestGraph::adjacencyListMatchesDirection_data() {
    addGraphTypeRows();
}

void TestGraph::adjacencyListMatchesDirection() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);
    auto graph = makeGraph(directed, weighted);
    graph->addNode(0u);
    graph->addNode(1u);

    graph->addEdge(0, 1, 1);

    const auto adjacency = graph->getAdjacencyList();
    QCOMPARE(adjacency.at(0).size(), std::size_t {1});
    QCOMPARE(adjacency.at(1).size(), directed ? std::size_t {0} : std::size_t {1});
}

void TestGraph::graphTypeFlags_data() {
    addGraphTypeRows();
}

void TestGraph::graphTypeFlags() {
    QFETCH(bool, directed);
    QFETCH(bool, weighted);

    auto graph = makeGraph(directed, weighted);

    QCOMPARE(graph->isDirected(), directed);
    QCOMPARE(graph->isWeighted(), weighted);
}

void TestGraph::clearRemovesEverythingAndResetsIds() {
    WeightedDirectedGraph graph;
    graph.addNode(0u);
    graph.addNode(1u);
    graph.addEdge(0, 1, 4);

    graph.clear();

    QVERIFY(graph.getNodes().empty());
    QVERIFY(graph.getEdges().empty());
    QVERIFY(graph.getAdjacencyList().empty());
    QCOMPARE(graph.addNode(0.0, 0.0)->getId(), 0u);
}

void TestGraph::mutableAccessorsChangeTheGraph() {
    WeightedDirectedGraph graph;
    graph.addNode(0u);
    graph.addNode(1u);
    graph.addEdge(0, 1, 4);

    for(Node* node: graph.getNodesMutable()) {
        node->setName("renamed");
    }
    for(Edge* edge: graph.getEdgesMutable()) {
        edge->setWeight(10);
    }

    QCOMPARE(graph.getNodesMutable().size(), std::size_t {2});
    QCOMPARE(graph.getEdgesMutable().size(), std::size_t {1});
    QCOMPARE(graph.getNode(1)->getName(), QString("renamed"));
    QCOMPARE(graph.getEdge(0)->getWeight(), 10);
}

QTEST_APPLESS_MAIN(TestGraph)
#include "tst_graph.moc"
