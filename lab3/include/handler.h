#pragma once

#include "array.h"
#include "chains.h"
#include "doublelist.h"
#include "forwardlist.h"
#include "open.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

// Объявления внешних функций сериализации
extern char* serializeSet(const Set<string>& set, int& outSize);
extern void deserializeSet(Set<string>& set, const char* data, int size);
extern char* serializeOpenSet(const OpenSet<string>& set, int& outSize);
extern void deserializeOpenSet(OpenSet<string>& set, const char* data, int size);

// Структуры метаданных (должны совпадать с main.cpp)
enum Structs { ARRAY, FLIST, DLIST, STACK, QUEUE, TREE, CHAINS, OPEN };

#pragma pack(push, 1)
struct Header {
    int numOfHashes;
};

struct Hash {
    char name[64];
    int type;
    int size;
    int offset;
};
#pragma pack(pop)

// Объявления функций обработки
void handleArray(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void handleForwardList(const string& filename, const Hash& target, const string& cmd,
                       istringstream& iss, Hash* hashes, char* allData, int dataOffset, int idx,
                       Header& header);

void handleDoubleList(const string& filename, const Hash& target, const string& cmd,
                      istringstream& iss, Hash* hashes, char* allData, int dataOffset, int idx,
                      Header& header);

void handleStack(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void handleQueue(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void handleTree(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void handleChains(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                  Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void handleOpen(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, char* allData, int dataOffset, int idx, Header& header);

void finalizeWrite(const string& filename, char* newData, int newSize, Hash* hashes, char* allData,
                   int idx, Header& header);

string readQuotedToken(istringstream& iss);
