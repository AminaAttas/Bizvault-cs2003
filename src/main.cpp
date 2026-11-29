#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include "bizvault.h"
#include "linear/linear.h"
using namespace std;

void printHelp() {
    cout << "\nCommands:\n";
    cout << "  add <name> <content>    - add a document\n";
    cout << "  addfile <name> <path>   - add a document from file\n";
    cout << "  compress <id>           - huffman compress a doc\n";
    cout << "  update <id> <content>   - replace doc content (inline text)\n";
    cout << "  updatefile <id> <path>  - replace doc content from file\n";
    cout << "  list                    - list all docs (sorted)\n";
    cout << "  search <id>             - lookup doc in AVL index\n";
    cout << "  relate <from> <to>      - add reference edge\n";
    cout << "  related <id>            - BFS from doc\n";
    cout << "  audit <id>              - DFS max depth\n";
    cout << "  undo                    - undo last action\n";
    cout << "  queue                   - show pending jobs\n";
    cout << "  bench                   - run sort/search benchmarks\n";
    cout << "  help                    - this menu\n";
    cout << "  quit                    - exit\n\n";
}

int main() {
    srand(42);
    cout << "=== BizVault: Business Document Archive ===\n";
    cout << "Type 'help' for commands.\n\n";

    BizVault vault;
    string cmd;

    while (true) {
        cout << "bizvault> ";
        if (!(cin >> cmd)) break;

        if (cmd == "quit" || cmd == "exit") {
            cout << "Bye.\n";
            break;
        } else if (cmd == "help") printHelp();
        else if (cmd == "add") {
            string name, content;
            cin >> name;
            getline(cin, content);
            if (content.length() > 0 && content[0] == ' ') content = content.substr(1);
            if (content.empty()) content = "default content";
            vault.doAdd(name, content);
        }
        else if (cmd == "addfile") {
            string name, path;
            cin >> name >> path;
            ifstream file(path.c_str(), ios::in | ios::binary);
            if (!file) { cout << "  Cannot open file: " << path << "\n"; }
            else {
                ArrayBuffer buf;
                char ch;
                while (file.get(ch)) buf.append((unsigned char)ch);
                file.close();
                if (buf.size() == 0) { cout << "  File is empty.\n"; }
                else {
                    cout << "  Read " << buf.size() << " bytes from " << path << "\n";
                    vault.doAdd(name, buf.toString());
                }
            }
        }
        else if (cmd == "compress") { int id; cin >> id; vault.doCompress(id); }
        else if (cmd == "list") vault.doList();
        else if (cmd == "update") {
            int id; cin >> id;
            string newContent;
            getline(cin, newContent);
            if (newContent.length() > 0 && newContent[0] == ' ') newContent = newContent.substr(1);
            if (newContent.empty()) cout << "  Usage: update <id> <new content>\n";
            else vault.doUpdate(id, newContent);
        }
        else if (cmd == "updatefile") {
            int id; cin >> id;
            string path;
            getline(cin, path);
            if (path.length() > 0 && path[0] == ' ') path = path.substr(1);
            if (path.length() >= 2 && path[0] == '"' && path[path.length() - 1] == '"')
                path = path.substr(1, path.length() - 2);
            if (path.empty()) cout << "  Usage: updatefile <id> <path>\n";
            else {
                ifstream file(path.c_str(), ios::in | ios::binary);
                if (!file) cout << "  Cannot open file: " << path << "\n";
                else {
                    ArrayBuffer buf;
                    char ch;
                    while (file.get(ch)) buf.append((unsigned char)ch);
                    file.close();
                    if (buf.size() == 0) cout << "  File is empty.\n";
                    else {
                        cout << "  Read " << buf.size() << " bytes from " << path << "\n";
                        vault.doUpdate(id, buf.toString());
                    }
                }
            }
        }
        else if (cmd == "search") { int id; cin >> id; vault.doSearch(id); }
        else if (cmd == "relate") { int f, t; cin >> f >> t; vault.doRelateAdd(f, t); }
        else if (cmd == "related") { int id; cin >> id; vault.doRelate(id); }
        else if (cmd == "audit") { int id; cin >> id; vault.doAudit(id); }
        else if (cmd == "undo") vault.doUndo();
        else if (cmd == "queue") vault.doQueue();
        else if (cmd == "bench") vault.doBench();
        else cout << "  Unknown command. Try 'help'.\n";
    }
    return 0;
}