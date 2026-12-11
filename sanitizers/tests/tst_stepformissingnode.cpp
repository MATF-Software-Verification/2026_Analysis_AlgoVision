#include <QtTest>
#include "AlgorithmStepApplier.h"
#include "WeightedDirectedGraph.h"

class TestStepForMissingNode : public QObject {
    Q_OBJECT

private slots:
    void applyStepForNodeThatIsNotInGraph();
};

void TestStepForMissingNode::applyStepForNodeThatIsNotInGraph() {
    auto graph = std::make_shared<WeightedDirectedGraph>();
    graph->addNode(0u);
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step;
    step.m_type = StepType::VisitNode;
    step.m_node = 7;

    applier.apply(step);

    QVERIFY(graph->getNode(7) == nullptr);
}

QTEST_APPLESS_MAIN(TestStepForMissingNode)
#include "tst_stepformissingnode.moc"
