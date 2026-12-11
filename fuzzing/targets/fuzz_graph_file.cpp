#include <QJsonDocument>
#include <QVariantMap>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include "Serializer.h"
#include "UnweightedDirectedGraph.h"
#include "UnweightedUndirectedGraph.h"
#include "WeightedDirectedGraph.h"
#include "WeightedUndirectedGraph.h"

namespace {

std::shared_ptr<Graph> createGraph(bool directed, bool weighted) {
    if(directed && weighted) {
        return std::make_shared<WeightedDirectedGraph>();
    }
    if(directed) {
        return std::make_shared<UnweightedDirectedGraph>();
    }
    if(weighted) {
        return std::make_shared<WeightedUndirectedGraph>();
    }
    return std::make_shared<UnweightedUndirectedGraph>();
}

void fail(const char* message) {
    std::fprintf(stderr, "FUZZ CHECK FAILED: %s\n", message);
    std::abort();
}

void checkConsistency(const Graph& graph) {
    const auto nodes     = graph.getNodes();
    const auto edges     = graph.getEdges();
    const auto adjacency = graph.getAdjacencyList();

    for(const auto& [from, neighbours]: adjacency) {
        for(const auto& [edgeId, to]: neighbours) {
            const auto it = edges.find(edgeId);
            if(it == edges.end()) {
                fail("adjacency list contains an edge that is not in the edge list");
            }
            const Edge& edge     = it->second;
            const bool  forward  = edge.startNode() == from && edge.endNode() == to;
            const bool  backward = !graph.isDirected() && edge.startNode() == to && edge.endNode() == from;
            if(!forward && !backward) {
                fail("adjacency list and edge list disagree about the endpoints of an edge");
            }
        }
    }

    for(const auto& [id, edge]: edges) {
        if(nodes.count(edge.startNode()) == 0 || nodes.count(edge.endNode()) == 0) {
            fail("edge list contains an edge whose endpoint is not in the graph");
        }
    }
}

}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    const QByteArray  bytes(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size));
    const QVariantMap root = QJsonDocument::fromJson(bytes).toVariant().toMap();
    if(root.isEmpty()) {
        return 0;
    }
    const QVariant graphData = root.value("graph");
    if(!graphData.isValid()) {
        return 0;
    }

    auto graph = createGraph(root.value("isDirected").toBool(), root.value("isWeighted").toBool());
    Serializer serializer;
    serializer.load(*graph, graphData);

    checkConsistency(*graph);

    const std::size_t nodeCount = graph->getNodes().size();
    graph->addNode(0.0, 0.0);
    if(graph->getNodes().size() != nodeCount + 1) {
        fail("adding a node after loading did not create a new node");
    }

    return 0;
}
