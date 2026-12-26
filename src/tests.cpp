#include "repositories.h"
#include <gtest/gtest.h>
#include <sstream>
using namespace std;

TEST(Repos, One) {
    istringstream file("FetchContent_Declare(lib\n"
                       " GIT_REPOSITORY \"https://site/a\" GIT_TAG v1)");
    set<string> expected = {"https://site/a"};
    EXPECT_EQ(findRepos(file), expected);
}

TEST(Repos, Repeat) {
    istringstream file("FetchContent_Declare(a GIT_REPOSITORY repo1)\n"
                       "FetchContent_Declare(b GIT_REPOSITORY repo2)\n"
                       "FetchContent_Declare(c GIT_REPOSITORY repo1)");
    set<string> expected = {"repo1", "repo2"};
    EXPECT_EQ(findRepos(file), expected);
}

TEST(Repos, None) {
    istringstream file("# FetchContent_Declare(a GIT_REPOSITORY repo)\n"
                       "set(GIT_REPOSITORY other)\n"
                       "FetchContent_Declare(b URL archive.zip)");
    EXPECT_TRUE(findRepos(file).empty());
}
