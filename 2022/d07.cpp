#include "util.h"

struct Dir {
    vector<string> dirs;
    size_t sumfilesize = 0;
    optional<size_t> fullsize;
};

size_t GetFullSizeOfDir(map<vector<string>, Dir>& filesys, vector<string> cwd) {
    auto& thisdir = filesys[cwd];
    if (thisdir.fullsize) {
        return *thisdir.fullsize;
    }
    size_t fullsizeofdir = thisdir.sumfilesize;
    for (auto& d : thisdir.dirs) {
        cwd.push_back(d);
        fullsizeofdir += GetFullSizeOfDir(filesys, cwd);
        cwd.pop_back();
    }
    thisdir.fullsize = fullsizeofdir;
    return fullsizeofdir;
}

void d7() {
    auto lines = ReadFileByLines("07.txt");
    vector<string> cwd;
    map<vector<string>, Dir> filesys;
    for (auto& a : lines) {
        if (a.empty()) {
            continue;
        }
        auto sa = Split(a, " ");
        if (a[0] == '$') {
            auto cmd = sa[1];
            if (cmd == "cd") {
                if (sa[2] == "/") {
                    cwd.clear();
                } else if (sa[2] == "..") {
                    assert(!cwd.empty());
                    cwd.pop_back();
                } else {
                    auto dirname = sa[2];
                    cwd.push_back(string(dirname));
                }
            } else if (cmd == "ls") {
                // nothing
            } else {
                assert(false);
            }
        } else {
            assert(~sa == 2);
            if (sa[0] == "dir") {
                auto dirname = string(sa[1]);
                filesys[cwd].dirs.push_back(dirname);
            } else {
                size_t size = must_from_chars<size_t>(sa[0]);
                auto filename = string(sa[1]);
                filesys[cwd].sumfilesize += size;
            }
        }
    }

    filesys[vector<string>()].fullsize = GetFullSizeOfDir(filesys, vector<string>());

    size_t p1 = 0;
    size_t totalspace = 70000000;
    size_t neededspace = 30000000;
    size_t allocatednow = filesys[vector<string>()].fullsize.value();
    size_t mintofree = allocatednow + neededspace - totalspace;

    size_t smallestok = SIZE_T_MAX;
    for (auto& [_, d] : filesys) {
        if (d.fullsize.value() <= 100000) {
            p1 += d.fullsize.value();
        }
        if (d.fullsize >= mintofree) {
            smallestok = min(smallestok, d.fullsize.value());
        }
    }

    printf("p1: %zu\n", p1);
    printf("p1: %zu\n", smallestok);
}

// 219285796 too high
// 23:50
// 28:46
