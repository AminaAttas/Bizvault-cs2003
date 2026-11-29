#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QTabWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <sstream>
#include <iostream>
#include <functional>
#include <fstream>

#include "bizvault.h"
#include "linear/linear.h"

static std::string captureOutput(std::function<void()> func) {
    std::stringstream ss;
    std::streambuf* old = std::cout.rdbuf(ss.rdbuf());
    func();
    std::cout.rdbuf(old);
    return ss.str();
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow() {
        setWindowTitle("BizVault - Business Document Archive");
        resize(1050, 750);

        QWidget* central = new QWidget;
        QVBoxLayout* mainLayout = new QVBoxLayout;

        QLabel* title = new QLabel("BizVault - Business Document Archive");
        title->setStyleSheet("font-size: 22px; font-weight: bold; color: #2c3e50; padding: 12px;");
        title->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(title);

        QTabWidget* tabs = new QTabWidget;
        tabs->addTab(makeAddTab(), "Add / Update");
        tabs->addTab(makeCompressTab(), "Compress");
        tabs->addTab(makeGraphTab(), "Graph");
        tabs->addTab(makeListSearchTab(), "List / Search");
        tabs->addTab(makeToolsTab(), "Tools");
        mainLayout->addWidget(tabs);

        QLabel* logLabel = new QLabel("Output Log:");
        logLabel->setStyleSheet("font-weight: bold; margin-top: 6px;");
        mainLayout->addWidget(logLabel);

        logArea = new QTextEdit;
        logArea->setReadOnly(true);
        logArea->setStyleSheet("background-color: #1e1e1e; color: #d4d4d4; font-family: Consolas; font-size: 11px;");
        logArea->setMinimumHeight(220);
        mainLayout->addWidget(logArea);

        central->setLayout(mainLayout);
        setCentralWidget(central);

        log("[INFO] BizVault GUI ready. Add a document first, then use other tabs.");
    }

    void log(const QString& msg) { logArea->append(msg); }

private:
    BizVault vault;
    QTextEdit* logArea;

    QWidget* makeAddTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        // Add inline
        QGroupBox* g1 = new QGroupBox("Add Document — Inline Text");
        QFormLayout* f1 = new QFormLayout;
        QLineEdit* name1 = new QLineEdit;
        QLineEdit* content1 = new QLineEdit;
        QPushButton* btn1 = new QPushButton("Add");
        f1->addRow("Name:", name1);
        f1->addRow("Content:", content1);
        f1->addRow(btn1);
        g1->setLayout(f1);
        l->addWidget(g1);

        connect(btn1, &QPushButton::clicked, [=]() {
            if (name1->text().isEmpty()) { log("[ERR] Name required."); return; }
            std::string name = name1->text().toStdString();
            std::string content = content1->text().toStdString();
            if (content.empty()) content = "default content";
            std::string r = captureOutput([&]() { vault.doAdd(name, content); });
            log("[ADD] " + QString::fromStdString(r).trimmed());
            name1->clear(); content1->clear();
        });

        // Add from file
        QGroupBox* g2 = new QGroupBox("Add Document — From File");
        QFormLayout* f2 = new QFormLayout;
        QLineEdit* name2 = new QLineEdit;
        QPushButton* browseBtn = new QPushButton("Browse...");
        QLabel* pathLabel = new QLabel("(no file selected)");
        QPushButton* btn2 = new QPushButton("Add from File");
        QString* selectedPath = new QString("");
        f2->addRow("Name:", name2);
        f2->addRow("Browse:", browseBtn);
        f2->addRow("", pathLabel);
        f2->addRow(btn2);
        g2->setLayout(f2);
        l->addWidget(g2);

        connect(browseBtn, &QPushButton::clicked, [=]() {
            QString p = QFileDialog::getOpenFileName(nullptr, "Select File");
            if (!p.isEmpty()) { *selectedPath = p; pathLabel->setText(p); }
        });
        connect(btn2, &QPushButton::clicked, [=]() {
            if (name2->text().isEmpty() || selectedPath->isEmpty()) {
                log("[ERR] Name and file required."); return;
            }
            std::ifstream file(selectedPath->toStdString().c_str(), std::ios::in | std::ios::binary);
            if (!file) { log("[ERR] Cannot open file."); return; }
            ArrayBuffer buf;
            char ch;
            while (file.get(ch)) buf.append((unsigned char)ch);
            file.close();
            if (buf.size() == 0) { log("[ERR] File empty."); return; }
            log("[INFO] Read " + QString::number(buf.size()) + " bytes");
            std::string name = name2->text().toStdString();
            std::string content = buf.toString();
            std::string r = captureOutput([&]() { vault.doAdd(name, content); });
            log("[ADD] " + QString::fromStdString(r).trimmed());
            name2->clear(); selectedPath->clear(); pathLabel->setText("(no file selected)");
        });

        // Update inline
        QGroupBox* g3 = new QGroupBox("Update Document — Inline");
        QFormLayout* f3 = new QFormLayout;
        QSpinBox* updId = new QSpinBox; updId->setRange(1, 99999);
        QLineEdit* updContent = new QLineEdit;
        QPushButton* btn3 = new QPushButton("Update");
        f3->addRow("Doc ID:", updId);
        f3->addRow("New Content:", updContent);
        f3->addRow(btn3);
        g3->setLayout(f3);
        l->addWidget(g3);

        connect(btn3, &QPushButton::clicked, [=]() {
            if (updContent->text().isEmpty()) { log("[ERR] Content required."); return; }
            std::string r = captureOutput([&]() {
                vault.doUpdate(updId->value(), updContent->text().toStdString());
            });
            log("[UPD] " + QString::fromStdString(r).trimmed());
            updContent->clear();
        });

        l->addStretch();
        w->setLayout(l);
        return w;
    }

    QWidget* makeCompressTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        QGroupBox* g = new QGroupBox("Huffman Compression");
        QFormLayout* f = new QFormLayout;
        QSpinBox* id = new QSpinBox; id->setRange(1, 99999);
        QPushButton* btn = new QPushButton("Compress & Verify");
        f->addRow("Doc ID:", id);
        f->addRow(btn);
        g->setLayout(f);
        l->addWidget(g);

        connect(btn, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doCompress(id->value()); });
            QString out = QString::fromStdString(r).trimmed();
            out.replace("\n", " | ");
            log("[ZIP] " + out);
        });

        QLabel* note = new QLabel("Tip: Compress a .txt file for best results. "
                                  "PDF and .docx are already compressed internally.");
        note->setStyleSheet("color: #7f8c8d; font-size: 11px; padding: 8px;");
        note->setWordWrap(true);
        l->addWidget(note);

        l->addStretch();
        w->setLayout(l);
        return w;
    }

    QWidget* makeGraphTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        QGroupBox* g1 = new QGroupBox("Add Reference (Graph)");
        QFormLayout* f1 = new QFormLayout;
        QSpinBox* from = new QSpinBox; from->setRange(1, 99999);
        QSpinBox* to = new QSpinBox; to->setRange(1, 99999);
        QPushButton* btn1 = new QPushButton("Add Edge");
        f1->addRow("From Doc ID:", from);
        f1->addRow("To Doc ID:", to);
        f1->addRow(btn1);
        g1->setLayout(f1);
        l->addWidget(g1);

        connect(btn1, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doRelateAdd(from->value(), to->value()); });
            log("[REF] " + QString::fromStdString(r).trimmed());
        });

        QGroupBox* g2 = new QGroupBox("BFS — Related Documents");
        QFormLayout* f2 = new QFormLayout;
        QSpinBox* qid1 = new QSpinBox; qid1->setRange(1, 99999);
        QPushButton* btnBFS = new QPushButton("Find Related (BFS)");
        f2->addRow("Doc ID:", qid1);
        f2->addRow(btnBFS);
        g2->setLayout(f2);
        l->addWidget(g2);

        connect(btnBFS, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doRelate(qid1->value()); });
            log("[BFS] " + QString::fromStdString(r).trimmed());
        });

        QGroupBox* g3 = new QGroupBox("DFS — Audit Depth");
        QFormLayout* f3 = new QFormLayout;
        QSpinBox* qid2 = new QSpinBox; qid2->setRange(1, 99999);
        QPushButton* btnDFS = new QPushButton("Audit Depth (DFS)");
        f3->addRow("Doc ID:", qid2);
        f3->addRow(btnDFS);
        g3->setLayout(f3);
        l->addWidget(g3);

        connect(btnDFS, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doAudit(qid2->value()); });
            log("[DFS] " + QString::fromStdString(r).trimmed());
        });

        l->addStretch();
        w->setLayout(l);
        return w;
    }

    QWidget* makeListSearchTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        QPushButton* btnList = new QPushButton("List All Documents (AVL Inorder)");
        l->addWidget(btnList);

        connect(btnList, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doList(); });
            log("[LST] " + QString::fromStdString(r).trimmed());
        });

        QGroupBox* g = new QGroupBox("Search by ID");
        QFormLayout* f = new QFormLayout;
        QSpinBox* sid = new QSpinBox; sid->setRange(1, 99999);
        QPushButton* sbtn = new QPushButton("Search");
        f->addRow("Doc ID:", sid);
        f->addRow(sbtn);
        g->setLayout(f);
        l->addWidget(g);

        connect(sbtn, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doSearch(sid->value()); });
            QString out = QString::fromStdString(r).trimmed();
            out.replace("\n", " | ");
            log("[SCH] " + out);
        });

        l->addStretch();
        w->setLayout(l);
        return w;
    }

    QWidget* makeToolsTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        QPushButton* btnUndo = new QPushButton("Undo Last Action");
        QPushButton* btnQueue = new QPushButton("Show Pending Jobs");
        QPushButton* btnBench = new QPushButton("Run Benchmarks");

        l->addWidget(btnUndo);
        l->addWidget(btnQueue);
        l->addWidget(btnBench);

        connect(btnUndo, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doUndo(); });
            log("[UND] " + QString::fromStdString(r).trimmed());
        });
        connect(btnQueue, &QPushButton::clicked, [=]() {
            std::string r = captureOutput([&]() { vault.doQueue(); });
            log("[QUE] " + QString::fromStdString(r).trimmed());
        });
        connect(btnBench, &QPushButton::clicked, [=]() {
            log("[BEN] Running benchmarks...");
            std::string r = captureOutput([&]() { vault.doBench(); });
            log(QString::fromStdString(r));
        });

        l->addStretch();
        w->setLayout(l);
        return w;
    }
};

int main(int argc, char *argv[]) {
    srand(42);
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}

#include "main.moc"