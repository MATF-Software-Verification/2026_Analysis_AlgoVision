#include <QtTest>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include "Serializer.h"
#include "test_helpers.h"

namespace {

void fillSampleGraph(Graph& graph) {
    graph.addNode(0u);
    graph.addNode(1u);
    graph.addEdge(0, 1, 3);
}

QJsonDocument readJson(const QString& path) {
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QJsonDocument::fromJson(file.readAll());
}

}

class TestSerializer : public QObject {
    Q_OBJECT

private slots:
    void saveWritesGraphWithMetadata();
    void saveWritesGraphTypeFlags();
    void saveWithEmptyPathCreatesNoFile();
    void saveIntoMissingDirectoryCreatesNoFile();
    void loadWithEmptyVariantKeepsGraph();
    void loadReadsGraphPart();
    void savedGraphPartCanBeLoaded();
    void loadAcceptsDocumentWrittenBySave();
};

void TestSerializer::saveWritesGraphWithMetadata() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("graph.json");
    WeightedDirectedGraph graph;
    fillSampleGraph(graph);
    Serializer serializer;

    serializer.save(graph, path, true, true);

    const QJsonObject root = readJson(path).object();
    QCOMPARE(root.value("schemaVersion").toInt(), 1);
    QCOMPARE(root.value("isWeighted").toBool(), true);
    QCOMPARE(root.value("isDirected").toBool(), true);
    const QJsonObject graphObject = root.value("graph").toObject();
    QCOMPARE(graphObject.value("nodes").toArray().size(), qsizetype {2});
    QCOMPARE(graphObject.value("edges").toArray().size(), qsizetype {1});
}

void TestSerializer::saveWritesGraphTypeFlags() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("graph.json");
    UnweightedUndirectedGraph graph;
    Serializer serializer;

    serializer.save(graph, path, false, false);

    const QJsonObject root = readJson(path).object();
    QCOMPARE(root.value("isWeighted").toBool(), false);
    QCOMPARE(root.value("isDirected").toBool(), false);
}

void TestSerializer::saveWithEmptyPathCreatesNoFile() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString previousDir = QDir::currentPath();
    QVERIFY(QDir::setCurrent(dir.path()));
    WeightedDirectedGraph graph;
    fillSampleGraph(graph);
    Serializer serializer;

    serializer.save(graph, "", true, true);

    const bool directoryIsEmpty = QDir(dir.path()).isEmpty();
    QDir::setCurrent(previousDir);
    QVERIFY(directoryIsEmpty);
}

void TestSerializer::saveIntoMissingDirectoryCreatesNoFile() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("missing/graph.json");
    WeightedDirectedGraph graph;
    fillSampleGraph(graph);
    Serializer serializer;

    serializer.save(graph, path, true, true);

    QVERIFY(!QFile::exists(path));
}

void TestSerializer::loadWithEmptyVariantKeepsGraph() {
    WeightedDirectedGraph graph;
    fillSampleGraph(graph);
    Serializer serializer;

    serializer.load(graph, QVariant());

    QCOMPARE(graph.getNodes().size(), std::size_t {2});
    QCOMPARE(graph.getEdges().size(), std::size_t {1});
}

void TestSerializer::loadReadsGraphPart() {
    WeightedDirectedGraph source;
    fillSampleGraph(source);
    WeightedDirectedGraph target;
    Serializer serializer;

    serializer.load(target, source.toVariant());

    QCOMPARE(target.getNodes().size(), std::size_t {2});
    QCOMPARE(target.getEdge(0, 1)->getWeight(), 3);
}

void TestSerializer::savedGraphPartCanBeLoaded() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("graph.json");
    WeightedDirectedGraph source;
    fillSampleGraph(source);
    Serializer serializer;
    serializer.save(source, path, true, true);
    const QVariant graphPart = readJson(path).toVariant().toMap().value("graph");
    WeightedDirectedGraph target;

    serializer.load(target, graphPart);

    QCOMPARE(target.getNodes().size(), std::size_t {2});
    QCOMPARE(target.getEdges().size(), std::size_t {1});
}

void TestSerializer::loadAcceptsDocumentWrittenBySave() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("graph.json");
    WeightedDirectedGraph source;
    fillSampleGraph(source);
    Serializer serializer;
    serializer.save(source, path, true, true);
    const QVariant document = readJson(path).toVariant();
    WeightedDirectedGraph target;

    serializer.load(target, document);

    QEXPECT_FAIL("", "FINDING-3: save() wraps the graph in metadata, load() expects only "
                     "the \"graph\" part, so the saved document produces an empty graph",
                 Continue);
    QCOMPARE(target.getNodes().size(), std::size_t {2});
}

QTEST_APPLESS_MAIN(TestSerializer)
#include "tst_serializer.moc"
