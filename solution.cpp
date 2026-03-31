#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <stack>

using namespace std;

class ScopeManager {
private:
    vector<map<string, int>> scopes;

public:
    ScopeManager() {
        // Initialize with global scope
        scopes.push_back(map<string, int>());
    }

    void enterScope() {
        scopes.push_back(map<string, int>());
    }

    void exitScope() {
        if (scopes.size() > 1) {
            scopes.pop_back();
        }
    }

    void declare(const string& name, int value) {
        scopes.back()[name] = value;
    }

    bool lookup(const string& name, int& value) {
        // Search from innermost to outermost scope
        for (int i = scopes.size() - 1; i >= 0; i--) {
            if (scopes[i].find(name) != scopes[i].end()) {
                value = scopes[i][name];
                return true;
            }
        }
        return false;
    }

    void set(const string& name, int value) {
        // Search from innermost to outermost scope
        for (int i = scopes.size() - 1; i >= 0; i--) {
            if (scopes[i].find(name) != scopes[i].end()) {
                scopes[i][name] = value;
                return;
            }
        }
        // If not found, declare in current scope
        scopes.back()[name] = value;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();

    ScopeManager sm;

    for (int i = 0; i < n; i++) {
        string command;
        cin >> command;

        if (command == "ENTER") {
            sm.enterScope();
        } else if (command == "EXIT") {
            sm.exitScope();
        } else if (command == "DECLARE") {
            string name;
            int value;
            cin >> name >> value;
            sm.declare(name, value);
        } else if (command == "SET") {
            string name;
            int value;
            cin >> name >> value;
            sm.set(name, value);
        } else if (command == "LOOKUP") {
            string name;
            cin >> name;
            int value;
            if (sm.lookup(name, value)) {
                cout << value << endl;
            } else {
                cout << "UNDEFINED" << endl;
            }
        }
    }

    return 0;
}
