#include "repositories.h"
#include <sstream>
using namespace std;

set<string> findRepos(istream& file) {
    set<string> repos;
    string line, text;

    while (getline(file, line)) {
        text += line.substr(0, line.find('#')) + " ";
    }

    for (char& c : text) {
        if (c == '(' || c == '"') {
            c = ' ';
        }
    }

    istringstream commands(text);
    string command;
    while (getline(commands, command, ')')) {
        istringstream words(command);
        string name, library, word, url;
        words >> name >> library;
        if (name != "FetchContent_Declare") {
            continue;
        }

        while (words >> word) {
            if (word == "GIT_REPOSITORY") {
                words >> url;
                break;
            }
        }
        if (!url.empty() && url != "GIT_TAG") {
            repos.insert(url);
        }
    }
    return repos;
}
