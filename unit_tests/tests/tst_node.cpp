#include <QtTest>
#include "Node.h"

class TestNode : public QObject {
    Q_OBJECT

private slots:
    void constructorSetsIdPositionAndDefaults();
    void constructorWithoutPositionUsesOrigin();
    void setPositionChangesPosition();
    void setNameChangesName();
    void setComponentColorChangesColor();
    void setStateChangesState();
    void setSameStateKeepsState();
};

void TestNode::constructorSetsIdPositionAndDefaults() {
    Node node(4, 1.5, 2.5);

    QCOMPARE(node.getId(), 4u);
    QCOMPARE(node.getName(), QString("4"));
    QCOMPARE(node.getPosition().first, 1.5);
    QCOMPARE(node.getPosition().second, 2.5);
    QVERIFY(node.getState() == NodeState::Default);
    QCOMPARE(node.getComponentColor(), -1);
}

void TestNode::constructorWithoutPositionUsesOrigin() {
    Node node(1);

    QCOMPARE(node.getPosition().first, 0.0);
    QCOMPARE(node.getPosition().second, 0.0);
}

void TestNode::setPositionChangesPosition() {
    Node node(1);

    node.setPosition(-3.0, 7.5);

    QCOMPARE(node.getPosition().first, -3.0);
    QCOMPARE(node.getPosition().second, 7.5);
}

void TestNode::setNameChangesName() {
    Node node(1);

    node.setName("Start");

    QCOMPARE(node.getName(), QString("Start"));
}

void TestNode::setComponentColorChangesColor() {
    Node node(1);

    node.setComponentColor(3);

    QCOMPARE(node.getComponentColor(), 3);
}

void TestNode::setStateChangesState() {
    Node node(1);

    node.setState(NodeState::InPath);

    QVERIFY(node.getState() == NodeState::InPath);
}

void TestNode::setSameStateKeepsState() {
    Node node(1);
    node.setState(NodeState::Visited);

    node.setState(NodeState::Visited);

    QVERIFY(node.getState() == NodeState::Visited);
}

QTEST_APPLESS_MAIN(TestNode)
#include "tst_node.moc"
