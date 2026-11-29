QT += core gui widgets
TARGET = bizvault_gui
TEMPLATE = app
CONFIG += c++17

INCLUDEPATH += $$PWD/../bizvaultsplit/src
INCLUDEPATH += $$PWD/../bizvaultsplit/src/linear
INCLUDEPATH += $$PWD/../bizvaultsplit/src/hierarchical
INCLUDEPATH += $$PWD/../bizvaultsplit/src/graph
INCLUDEPATH += $$PWD/../bizvaultsplit/src/benchmark

SOURCES += main_gui.cpp \
           ../bizvaultsplit/src/linear/linear.cpp \
           ../bizvaultsplit/src/hierarchical/hierarchical.cpp \
           ../bizvaultsplit/src/graph/graph.cpp \
           ../bizvaultsplit/src/benchmark/benchmark.cpp \
           ../bizvaultsplit/src/bizvault.cpp

HEADERS += ../bizvaultsplit/src/bizvault.h \
           ../bizvaultsplit/src/linear/linear.h \
           ../bizvaultsplit/src/hierarchical/hierarchical.h \
           ../bizvaultsplit/src/graph/graph.h \
           ../bizvaultsplit/src/benchmark/benchmark.h