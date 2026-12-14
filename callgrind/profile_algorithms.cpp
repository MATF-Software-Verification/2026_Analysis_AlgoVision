#include "BFS.h"
#include "BellmanFord.h"
#include "DFS.h"
#include "Dijkstra.h"
#include "FloydWarshall.h"
#include "Tarjan.h"
#include "WeightedDirectedGraph.h"
#include <iostream>
#include <memory>
#include <string>

std::shared_ptr<Graph> makeGraph(unsigned n)
{
    auto graph = std::make_shared<WeightedDirectedGraph>();
    for (unsigned i = 0; i < n; i++)
        graph->addNode(i);
    for (unsigned i = 0; i < n; i++) {
        graph->addEdge(i, (i + 1) % n, 1 + i % 10);
        graph->addEdge(i, (i + 3) % n, 1 + (i * 7) % 10);
        graph->addEdge(i, (i + 7) % n, 1 + (i * 3) % 10);
    }
    return graph;
}

std::unique_ptr<Algorithm> makeAlgorithm(const std::string& name, const std::shared_ptr<Graph>& graph)
{
    if (name == "bfs")
        return std::make_unique<BFS>(graph);
    if (name == "dfs")
        return std::make_unique<DFS>(graph);
    if (name == "dijkstra")
        return std::make_unique<Dijkstra>(graph);
    if (name == "bellmanford")
        return std::make_unique<BellmanFord>(graph);
    if (name == "floydwarshall")
        return std::make_unique<FloydWarshall>(graph);
    if (name == "tarjan")
        return std::make_unique<Tarjan>(graph);
    return nullptr;
}

int main(int argc, char* argv[])
{
    if (argc != 3) {
        std::cerr << "usage: profile_algorithms <algorithm> <nodes>" << std::endl;
        return 1;
    }
    std::string name = argv[1];
    unsigned n = std::stoul(argv[2]);
    auto graph = makeGraph(n);
    auto algorithm = makeAlgorithm(name, graph);
    if (!algorithm) {
        std::cerr << "unknown algorithm: " << name << std::endl;
        return 1;
    }
    auto error = algorithm->execute(0);
    if (error) {
        std::cerr << "error: " << error->m_message << std::endl;
        return 1;
    }
    std::cout << name << ": " << n << " nodes, " << 3 * n << " edges, "
              << algorithm->getSteps().size() << " steps" << std::endl;
    return 0;
}
