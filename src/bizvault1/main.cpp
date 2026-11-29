#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QFont>
#include <sstream>
#include <iostream>
#include <functional>

#include "bizvault.h"
#include "linear/linear.h"

// Helper: capture std::cout output from a function and return it as a string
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
        logArea->setMinimumHeight(200);
        mainLayout->addWidget(logArea);

        central->setLayout(mainLayout);
        setCentralWidget(central);

        log("[INFO] BizVault GUI ready. Use the tabs to manage your document archive.");
    }

    void log(const QString& msg) {
        logArea->append(msg);
    }

private:
    BizVault vault;
    QTextEdit* logArea;

    QWidget* makeAddTab() {
        QWidget* w = new QWidget;
        QVBoxLayout* l = new QVBoxLayout;

        // Add inline
        QGroupBox* g1 = new QGroupBox("Add Document - Inline Text");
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
            if (name1->text().isEmpty()) {
                log("[ERR] Name is required.");
                return;
            }
            std::string name = name1->text().toStdString();
            std::string content = content1->text().toStdString();
            if (content.empty()) content = "default content";
            std::string result = captureOutput([&]() { vault.doAdd(name, content); });
            log("[ADD] " + QString::fromStdString(result).trimmed());
            name1->clear(); content1->clear();
        });

        // Add from file
        QGroupBox* g2 = new QGroupBox("Add Document - From File");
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
            if (!p.isEmpty()) {
                *selectedPath = p;
                pathLabel->setText(p);
            }
        });

        connect(btn2, &QPushButton::clicked, [=]() {
            if (name2->text().isEmpty() || selectedPath->isEmpty()) {
                log("[ERR] Name and file are required.");
                return;
            }
            std::ifstream file(selectedPath->toStdString().c_str(), std::ios::in | std::ios::binary);
            if (!file) {
                log("[ERR] Cannot open file: " + *selectedPath);
                return;
            }
            ArrayBuffer buf;
            char ch;
            while (file.get(ch)) buf.append((unsigned char)ch);
            file.close();
            if (buf.size() == 0) {
                log("[ERR] File is empty.");
                return;
            }
            log("[INFO] Read " + QString::number(buf.size()) + " bytes from file");
            std::string name = name2->text().toStdString();
            std::string content = buf.toString();
            std::string result = captureOutput([&]() { vault.doAdd(name, content); });
            log("[ADD] " + QString::fromStdString(result).trimmed());
            name2->clear(); selectedPath->clear(); pathLabel->setText("(no file selected)");
        });

        // Update inline
        QGroupBox* g3 = new QGroupBox("Update Document - Inline");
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
            int id = updId->value();
            std::string content = updContent->text().toStdString();
            if (content.empty()) {
                log("[ERR] New content is required.");
                return;
            }
            std::string result = captureOutput([&]() { vault.doUpdate(id, content); });
            log("[UPD] " + QString::fromStdString(result).trimmed());
            updContent->clear();
        });

        // Update from file
        QGroupBox* g4 = new QGroupBox("Update Document - From File");
        QFormLayout* f4 = new QFormLayout;
        QSpinBox* updId2 = new QSpinBox; updId2->setRange(1, 99999);
        QPushButton* browseBtn2 = new QPushButton("Browse...");
        QLabel* pathLabel2 = new QLabel("(no file selected)");
        QPushButton* btn4 = new QPushButton("Update from File");
        QString* selectedPath2 = new QString("");
        f4->addRow("Doc ID:", updId2);
        f4->addRow("Browse:", browseBtn2);
        f4->addRow("", pathLabel2);
        f4->addRow(btn4);
        g4->setLayout(f4);
        l->addWidget(g4);

        connect(browseBtn2, &QPushButton::clicked, [=]() {
            QString p = QFileDialog::getOpenFileName(nullptr, "Select File");
            if (!p.isEmpty()) {
                *selectedPath2 = p;
                pathLabel2->setText(p);
            }
        });

        connect(btn4, &QPushButton::clicked, [=]() {
            if (selectedPath2->isEmpty()) {
                log("[ERR] Select a file first.");
                return;
            }
            std::ifstream file(selectedPath2->toStdString().c_str(), std::ios::in | std::ios::binary);
            if (!file) {
                log("[ERR] Cannot open file: " + *selectedPath2);
                return;
            }
            ArrayBuffer buf;
            char ch;
            while (file.get(ch)) buf.append((unsigned char)ch);
            file.close();
            if (buf.size() == 0) {
                log("[ERR] File is empty.");
                return;
            }
            log("[INFO] Read " + QString::number(buf.size()) + " bytes");
            int id = updId2->value();
            std::string content = buf.toString();
            std::string result = captureOutput([&]() { vault.doUpdate(id, content); });
            log("[UPD] " + QString::fromStdString(result).trimmed());
            selectedPath2->clear(); pathLabel2->setText("(no file selected)");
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
            int docId = id->value();
            std::string result = captureOutput([&]() { vault.doCompress(docId); });
            QString out = QString::fromStdString(result).trimmed();
            out.replace("\n", " | ");
            log("[ZIP] " + out);
        });

        QLabel* note = new QLabel(
            "Tip: For best demo results, compress a small .txt file (not a .docx or PDF —\n"
            "those are already compressed internally so savings will be low).");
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

        QGroupBox* g1 = new QGroupBox("Add Reference (Module 3: Graph)");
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
            int f = from->value(), t = to->value();
            std::string result = captureOutput([&]() { vault.doRelateAdd(f, t); });
            log("[REF] " + QString::fromStdString(result).trimmed());
        });

        QGroupBox* g2 = new QGroupBox("BFS - Related Documents");
        QFormLayout* f2 = new QFormLayout;
        QSpinBox* qid1 = new QSpinBox; qid1->setRange(1, 99999);
        QPushButton* btnBFS = new QPushButton("Find Related (BFS)");
        f2->addRow("Doc ID:", qid1);
        f2->addRow(btnBFS);
        g2->setLayout(f2);
        l->addWidget(g2);

        connect(btnBFS, &QPushButton::clicked, [=]() {
            int id = qid1->value();
            std::string result = captureOutput([&]() { vault.doRelate(id); });
            log("[BFS] " + QString::fromStdString(result).trimmed());
        });

        QGroupBox* g3 = new QGroupBox("DFS - Audit Depth");
        QFormLayout* f3 = new QFormLayout;
        QSpinBox* qid2 = new QSpinBox; qid2->setRange(1, 99999);
        QPushButton* btnDFS = new QPushButton("Audit Depth (DFS)");
        f3->addRow("Doc ID:", qid2);
        f3->addRow(btnDFS);
        g3->setLayout(f3);
        l->addWidget(g3);

        connect(btnDFS, &QPushButton::clicked, [=]() {
            int id = qid2->value();
            std::string result = captureOutput([&]() { vault.doAudit(id); });
            log("[DFS] " + QString::fromStdString(result).trimmed());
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
            std::string result = captureOutput([&]() { vault.doList(); });
            log("[LST] " + QString::fromStdString(result).trimmed());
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
            int id = sid->value();
            std::string result = captureOutput([&]() { vault.doSearch(id); });
            QString out = QString::fromStdString(result).trimmed();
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
            std::string result = captureOutput([&]() { vault.doUndo(); });
            log("[UND] " + QString::fromStdString(result).trimmed());
        });
        connect(btnQueue, &QPushButton::clicked, [=]() {
            std::string result = captureOutput([&]() { vault.doQueue(); });
            log("[QUE] " + QString::fromStdString(result).trimmed());
        });
        connect(btnBench, &QPushButton::clicked, [=]() {
            log("[BEN] Running benchmarks...");
            std::string result = captureOutput([&]() { vault.doBench(); });
            log(QString::fromStdString(result));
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

#include "main_gui.moc"