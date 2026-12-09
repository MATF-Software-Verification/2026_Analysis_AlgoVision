#include <QtTest>
#include <stdexcept>
#include "AlgorithmStepApplier.h"
#include "test_helpers.h"

namespace {

std::shared_ptr<Graph> makeSmallGraph(bool directed = true) {
    auto graph = makeGraph(directed, true);
    graph->addNode(0u);
    graph->addNode(1u);
    graph->addEdge(0, 1, 1);
    return graph;
}

AlgorithmStep nodeStep(StepType type, unsigned node) {
    AlgorithmStep step;
    step.m_type = type;
    step.m_node = node;
    return step;
}

AlgorithmStep edgeStep(StepType type, unsigned from, unsigned to) {
    AlgorithmStep step;
    step.m_type = type;
    step.m_from = from;
    step.m_to   = to;
    return step;
}

}

class TestAlgorithmStepApplier : public QObject {
    Q_OBJECT

private slots:
    void applySetsNodeState_data();
    void applySetsNodeState();
    void applySetsEdgeState_data();
    void applySetsEdgeState();
    void applyFindsUndirectedEdgeInReverse();
    void applyRemembersPreviousState();
    void undoRestoresNodeState();
    void undoRestoresEdgeState();
    void undoWithoutPreviousStateDoesNothing();
    void defaultStepChangesNothing();
    void applyThrowsWhenNodeIsMissing();
    void applyThrowsWhenEdgeEndpointsAreMissing();
    void applyUsesGraphFromSetGraph();
    void resetGraphStateSetsEverythingToDefault();
    void resetGraphStateWithoutGraphDoesNothing();
    void stateMappingForOtherKindIsDefault();
};

void TestAlgorithmStepApplier::applySetsNodeState_data() {
    QTest::addColumn<int>("stepType");
    QTest::addColumn<int>("expectedState");

    QTest::newRow("visit") << int(StepType::VisitNode) << int(NodeState::Visited);
    QTest::newRow("process") << int(StepType::ProcessNode) << int(NodeState::Active);
    QTest::newRow("update distance") << int(StepType::UpdateDistance)
                                     << int(NodeState::UpdatedDistance);
    QTest::newRow("add to path") << int(StepType::AddToPath) << int(NodeState::InPath);
    QTest::newRow("topological order") << int(StepType::AddToTopologicalOrder)
                                       << int(NodeState::TopologicalOrder);
    QTest::newRow("assign component") << int(StepType::AssignComponent)
                                      << int(NodeState::AssignedComponent);
}

void TestAlgorithmStepApplier::applySetsNodeState() {
    QFETCH(int, stepType);
    QFETCH(int, expectedState);
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = nodeStep(static_cast<StepType>(stepType), 0);

    applier.apply(step);

    QCOMPARE(int(graph->getNode(0)->getState()), expectedState);
}

void TestAlgorithmStepApplier::applySetsEdgeState_data() {
    QTest::addColumn<int>("stepType");
    QTest::addColumn<int>("expectedState");

    QTest::newRow("examine") << int(StepType::ExamineEdge) << int(EdgeState::Examined);
    QTest::newRow("relax") << int(StepType::RelaxEdge) << int(EdgeState::Relaxed);
    QTest::newRow("select") << int(StepType::SelectEdge) << int(EdgeState::Selected);
}

void TestAlgorithmStepApplier::applySetsEdgeState() {
    QFETCH(int, stepType);
    QFETCH(int, expectedState);
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = edgeStep(static_cast<StepType>(stepType), 0, 1);

    applier.apply(step);

    QCOMPARE(int(graph->getEdge(0)->getState()), expectedState);
}

void TestAlgorithmStepApplier::applyFindsUndirectedEdgeInReverse() {
    auto graph = makeSmallGraph(false);
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = edgeStep(StepType::SelectEdge, 1, 0);

    applier.apply(step);

    QVERIFY(graph->getEdge(0)->getState() == EdgeState::Selected);
}

void TestAlgorithmStepApplier::applyRemembersPreviousState() {
    auto graph = makeSmallGraph();
    graph->getNode(0)->setState(NodeState::Active);
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = nodeStep(StepType::VisitNode, 0);

    applier.apply(step);

    QVERIFY(step.m_prevNodeState.has_value());
    QVERIFY(step.m_prevNodeState.value() == NodeState::Active);
}

void TestAlgorithmStepApplier::undoRestoresNodeState() {
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = nodeStep(StepType::VisitNode, 0);
    applier.apply(step);

    applier.undo(step);

    QVERIFY(graph->getNode(0)->getState() == NodeState::Default);
}

void TestAlgorithmStepApplier::undoRestoresEdgeState() {
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = edgeStep(StepType::RelaxEdge, 0, 1);
    applier.apply(step);

    applier.undo(step);

    QVERIFY(graph->getEdge(0)->getState() == EdgeState::Default);
}

void TestAlgorithmStepApplier::undoWithoutPreviousStateDoesNothing() {
    auto graph = makeSmallGraph();
    graph->getNode(0)->setState(NodeState::Active);
    graph->getEdge(0)->setState(EdgeState::Examined);
    AlgorithmStepApplier applier(graph);

    applier.undo(nodeStep(StepType::VisitNode, 0));
    applier.undo(edgeStep(StepType::ExamineEdge, 0, 1));

    QVERIFY(graph->getNode(0)->getState() == NodeState::Active);
    QVERIFY(graph->getEdge(0)->getState() == EdgeState::Examined);
}

void TestAlgorithmStepApplier::defaultStepChangesNothing() {
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step = nodeStep(StepType::DefaultType, 0);

    applier.apply(step);
    applier.undo(step);

    QVERIFY(graph->getNode(0)->getState() == NodeState::Default);
    QVERIFY(!step.m_prevNodeState.has_value());
}

void TestAlgorithmStepApplier::applyThrowsWhenNodeIsMissing() {
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep step;
    step.m_type = StepType::VisitNode;

    QVERIFY_THROWS_EXCEPTION(std::logic_error, applier.apply(step));
}

void TestAlgorithmStepApplier::applyThrowsWhenEdgeEndpointsAreMissing() {
    auto graph = makeSmallGraph();
    AlgorithmStepApplier applier(graph);
    AlgorithmStep onlyFrom;
    onlyFrom.m_type = StepType::ExamineEdge;
    onlyFrom.m_from = 0;
    AlgorithmStep onlyTo;
    onlyTo.m_type = StepType::ExamineEdge;
    onlyTo.m_to   = 1;

    QVERIFY_THROWS_EXCEPTION(std::logic_error, applier.apply(onlyFrom));
    QVERIFY_THROWS_EXCEPTION(std::logic_error, applier.apply(onlyTo));
}

void TestAlgorithmStepApplier::applyUsesGraphFromSetGraph() {
    auto first  = makeSmallGraph();
    auto second = makeSmallGraph();
    AlgorithmStepApplier applier(first);
    AlgorithmStep step = nodeStep(StepType::VisitNode, 0);

    applier.setGraph(second);
    applier.apply(step);

    QVERIFY(first->getNode(0)->getState() == NodeState::Default);
    QVERIFY(second->getNode(0)->getState() == NodeState::Visited);
}

void TestAlgorithmStepApplier::resetGraphStateSetsEverythingToDefault() {
    auto graph = makeSmallGraph();
    graph->getNode(0)->setState(NodeState::Visited);
    graph->getNode(1)->setState(NodeState::InPath);
    graph->getEdge(0)->setState(EdgeState::Selected);
    AlgorithmStepApplier applier(graph);

    applier.resetGraphState();

    QVERIFY(graph->getNode(0)->getState() == NodeState::Default);
    QVERIFY(graph->getNode(1)->getState() == NodeState::Default);
    QVERIFY(graph->getEdge(0)->getState() == EdgeState::Default);
}

void TestAlgorithmStepApplier::resetGraphStateWithoutGraphDoesNothing() {
    AlgorithmStepApplier applier(nullptr);

    applier.resetGraphState();
}

void TestAlgorithmStepApplier::stateMappingForOtherKindIsDefault() {
    AlgorithmStepApplier applier(nullptr);

    QVERIFY(applier.stepToNodeState(StepType::ExamineEdge) == NodeState::Default);
    QVERIFY(applier.stepToNodeState(StepType::DefaultType) == NodeState::Default);
    QVERIFY(applier.stepToEdgeState(StepType::VisitNode) == EdgeState::Default);
    QVERIFY(applier.stepToEdgeState(StepType::DefaultType) == EdgeState::Default);
}

QTEST_APPLESS_MAIN(TestAlgorithmStepApplier)
#include "tst_algorithmstepapplier.moc"
