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
#include <nlohmann/json.hpp>
#include <sstream>
#include <string>

using namespace std;
using json = nlohmann::json;

// Структуры метаданных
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

// Функции для работы с JSON файлами
json readJSONData(const string& filename);
void writeJSONData(const string& filename, const json& data);

// Функции для работы с хешами
Hash* readHash(const string& filename, Header& header);
void writeHash(const string& filename, const Header& header, Hash* hashes);
void CREATE(const string& filename, const string& nameOfHash, int type);
void DEL(const string& filename, const string& nameOfHash);

// Объявления функций обработки
void handleArray(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, json& data, int idx, Header& header);

void handleForwardList(const string& filename, const Hash& target, const string& cmd,
                       istringstream& iss, Hash* hashes, json& data, int idx, Header& header);

void handleDoubleList(const string& filename, const Hash& target, const string& cmd,
                      istringstream& iss, Hash* hashes, json& data, int idx, Header& header);

void handleStack(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, json& data, int idx, Header& header);

void handleQueue(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, json& data, int idx, Header& header);

void handleTree(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, json& data, int idx, Header& header);

void handleChains(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                  Hash* hashes, json& data, int idx, Header& header);

void handleOpen(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, json& data, int idx, Header& header);

void finalizeWriteJSON(const string& filename, json& data, Hash* hashes, int idx, Header& header);

string readQuotedToken(istringstream& iss);
string findFileName(int argc, char* argv[]);
string findQuery(int argc, char* argv[]);