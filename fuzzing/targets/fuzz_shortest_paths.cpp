#include <QRegularExpression>
#include <QString>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include "BellmanFord.h"
#include "Dijkstra.h"
#include "FloydWarshall.h"
#include "WeightedDirectedGraph.h"

namespace {

constexpr unsigned MaxNodes = 8;
constexpr size_t   MaxEdges = 16;

void fail(const char* message, const QString& details) {
    std::fprintf(stderr, "FUZZ CHECK FAILED: %s\n%s\n", message, qPrintable(details));
    std::abort();
}

std::map<unsigned, QString> distances(const QString& result, const QString& pattern) {
    std::map<unsigned, QString> found;
    const QRegularExpression lineRegex(pattern, QRegularExpression::MultilineOption);
    auto matches = lineRegex.globalMatch(result);
    while(matches.hasNext()) {
        const auto match = matches.next();
        found[match.captured(1).toUInt()] = match.captured(2);
    }
    return found;
}

}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    if(size == 0) {
        return 0;
    }

    const unsigned nodeCount = 1 + data[0] % MaxNodes;
    auto graph = std::make_shared<WeightedDirectedGraph>();
    for(unsigned id = 0; id < nodeCount; ++id) {
        graph->addNode(id);
    }
    for(size_t i = 1; i + 2 < size && graph->getEdges().size() < MaxEdges; i += 3) {
        const unsigned from   = data[i] % nodeCount;
        const unsigned to     = data[i + 1] % nodeCount;
        const int      weight = data[i + 2];
        graph->addEdge(from, to, weight);
    }

    Dijkstra      dijkstra(graph);
    BellmanFord   bellmanFord(graph);
    FloydWarshall floydWarshall(graph);
    if(dijkstra.execute(0).has_value() || bellmanFord.execute(0).has_value() ||
       floydWarshall.execute().has_value()) {
        fail("an algorithm reported an error for a graph with non-negative weights", "");
    }

    const QString dijkstraResult      = dijkstra.resultString();
    const QString bellmanFordResult   = bellmanFord.resultString();
    const QString floydWarshallResult = floydWarshall.resultString();
    const auto    fromDijkstra        = distances(dijkstraResult, R"(^Node (\d+): (.+)$)");
    const auto    fromBellmanFord     = distances(bellmanFordResult, R"(^Node (\d+) : (.+)$)");
    const auto    fromFloydWarshall   = distances(floydWarshallResult, R"(^\(0 -> (\d+)\): (.+)$)");

    if(fromDijkstra != fromBellmanFord || fromDijkstra != fromFloydWarshall) {
        fail("shortest distances from node 0 differ between algorithms",
             dijkstraResult + "\n" + bellmanFordResult + "\n" + floydWarshallResult);
    }

    return 0;
}
