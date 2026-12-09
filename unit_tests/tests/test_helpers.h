#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include <QtTest>
#include <memory>
#include "UnweightedDirectedGraph.h"
#include "UnweightedUndirectedGraph.h"
#include "WeightedDirectedGraph.h"
#include "WeightedUndirectedGraph.h"

inline std::shared_ptr<Graph> makeGraph(bool directed, bool weighted) {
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

inline void addGraphTypeRows() {
    QTest::addColumn<bool>("directed");
    QTest::addColumn<bool>("weighted");

    QTest::newRow("unweighted undirected") << false << false;
    QTest::newRow("unweighted directed") << true << false;
    QTest::newRow("weighted undirected") << false << true;
    QTest::newRow("weighted directed") << true << true;
}

#endif
