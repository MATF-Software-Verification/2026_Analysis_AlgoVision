#include <QtTest>
#include "Edge.h"

class TestEdge : public QObject {
    Q_OBJECT

private slots:
    void constructorSetsIdEndpointsAndWeight();
    void constructorWithoutWeightUsesOne();
    void setWeightChangesWeight();
    void setStateChangesState();
    void setSameStateKeepsState();
};

void TestEdge::constructorSetsIdEndpointsAndWeight() {
    Edge edge(3, 1, 2, 8);

    QCOMPARE(edge.getId(), 3u);
    QCOMPARE(edge.startNode(), 1u);
    QCOMPARE(edge.endNode(), 2u);
    QCOMPARE(edge.getWeight(), 8);
    QVERIFY(edge.getState() == EdgeState::Default);
}

void TestEdge::constructorWithoutWeightUsesOne() {
    Edge edge(0, 1, 2);

    QCOMPARE(edge.getWeight(), 1);
}

void TestEdge::setWeightChangesWeight() {
    Edge edge(0, 1, 2, 5);

    edge.setWeight(-4);

    QCOMPARE(edge.getWeight(), -4);
}

void TestEdge::setStateChangesState() {
    Edge edge(0, 1, 2);

    edge.setState(EdgeState::Relaxed);

    QVERIFY(edge.getState() == EdgeState::Relaxed);
}

void TestEdge::setSameStateKeepsState() {
    Edge edge(0, 1, 2);
    edge.setState(EdgeState::Selected);

    edge.setState(EdgeState::Selected);

    QVERIFY(edge.getState() == EdgeState::Selected);
}

QTEST_APPLESS_MAIN(TestEdge)
#include "tst_edge.moc"
