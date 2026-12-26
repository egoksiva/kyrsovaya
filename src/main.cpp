#include "repositories.h"
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int check() {
    string folder;
    cout << "Enter = пример работы, . = текущая папка, или введите путь проекта.\nПапка: ";
    getline(cin, folder);
    if (folder.empty()) {
        folder = "example";
    }

    ifstream cmake(folder + "/CMakeLists.txt");
    ifstream list("allowed.txt");
    if (!cmake || !list) {
        cout << "Ошибка открытия CMakeLists.txt или allowed.txt\n";
        return 1;
    }

    set<string> repos = findRepos(cmake);
    set<string> allowed;
    string line;
    while (getline(list, line)) {
        allowed.insert(line);
    }

    ofstream out("repositories.txt");
    if (!out) {
        cout << "Ошибка создания repositories.txt\n";
        return 1;
    }

    for (const string& url : repos) {
        out << url << '\n';
        if (allowed.count(url)) {
            cout << url << " - РАЗРЕШЕНО\n";
        } else {
            cout << url << " - ЗАПРЕЩЕНО\n";
        }
    }
    cout << "Всего: " << repos.size() << '\n';
    cout << "Сохранено в repositories.txt\n";
    return 0;
}

int main() {
#ifdef _WIN32
    UINT oldCodePage = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
#endif
    int result = check();
    cout << "Нажать Enter для выхода";
    cin.get();
#ifdef _WIN32
    SetConsoleOutputCP(oldCodePage);
#endif
    return result;
}
