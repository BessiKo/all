#include "set.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;
char* serializeSet(const Set<string>* set, int& outSize) {
    if (!set || !set->table || !set->state) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = 2 * sizeof(int);
    totalSize += set->size * sizeof(int);

    for (int i = 0; i < set->size; ++i) {
        if (set->state->head[i] == SlotState::OCCUPIED) {
            const string& s = set->table->head[i];
            totalSize += sizeof(int) + static_cast<int>(s.size());
        }
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    memcpy(ptr, &set->size, sizeof(int));
    ptr += sizeof(int);
    memcpy(ptr, &set->count, sizeof(int));
    ptr += sizeof(int);

    for (int i = 0; i < set->size; ++i) {
        int stateValue = static_cast<int>(set->state->head[i]);
        memcpy(ptr, &stateValue, sizeof(int));
        ptr += sizeof(int);
    }

    for (int i = 0; i < set->size; ++i) {
        if (set->state->head[i] == SlotState::OCCUPIED) {
            const string& s = set->table->head[i];
            int len = static_cast<int>(s.size());
            memcpy(ptr, &len, sizeof(int));
            ptr += sizeof(int);
            memcpy(ptr, s.data(), len);
            ptr += len;
        }
    }

    outSize = totalSize;
    return buffer;
}

Set<string>* deserializeSet(const char* data, int size) {
    if (!data || size < 2 * sizeof(int)) {
        return new Set<string>(10);
    }

    const char* ptr = data;
    const char* end = data + size;

    int setSize, setCount;
    memcpy(&setSize, ptr, sizeof(int));
    ptr += sizeof(int);
    memcpy(&setCount, ptr, sizeof(int));
    ptr += sizeof(int);

    if (ptr + setSize * sizeof(int) > end) {
        return new Set<string>(10);
    }

    Set<string>* set = new Set<string>(setSize);
    set->count = setCount;

    for (int i = 0; i < setSize; ++i) {
        int stateValue;
        memcpy(&stateValue, ptr, sizeof(int));
        ptr += sizeof(int);
        set->state->head[i] = static_cast<SlotState>(stateValue);
    }

    for (int i = 0; i < setSize; ++i) {
        if (set->state->head[i] == SlotState::OCCUPIED) {
            if (ptr + sizeof(int) > end)
                break;

            int strLen;
            memcpy(&strLen, ptr, sizeof(int));
            ptr += sizeof(int);

            if (ptr + strLen > end)
                break;

            string key(ptr, strLen);
            ptr += strLen;
            set->table->head[i] = key;
        }
    }

    return set;
}

enum Structs { SET };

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

Hash* readHash(const string& filename, Header& header) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        header.numOfHashes = 0;
        return nullptr;
    }
    file.read(reinterpret_cast<char*>(&header.numOfHashes), sizeof(int));
    if (header.numOfHashes <= 0) {
        return nullptr;
    }
    Hash* hashes = new Hash[header.numOfHashes];
    file.read(reinterpret_cast<char*>(hashes), sizeof(Hash) * header.numOfHashes);
    return hashes;
}

void writeHash(const string& filename, const Header& header, Hash* hashes) {
    ofstream file(filename, ios::binary);
    file.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
    file.write(reinterpret_cast<const char*>(hashes), sizeof(Hash) * header.numOfHashes);
}

void CREATE(const string& filename, const string& nameOfHash, int type) {
    Header header;
    Hash* hashes = readHash(filename, header);

    if (hashes) {
        for (int i = 0; i < header.numOfHashes; ++i) {
            if (strncmp(hashes[i].name, nameOfHash.c_str(), 63) == 0) {
                cerr << "Error: Structure '" << nameOfHash << "' already exists.\n";
                delete[] hashes;
                return;
            }
        }
    }

    Set<string> tempSet(10);
    int initialSize;
    char* initialData = serializeSet(&tempSet, initialSize);

    Hash* newHashes = new Hash[header.numOfHashes + 1];
    for (int i = 0; i < header.numOfHashes; i++) {
        newHashes[i] = hashes[i];
        newHashes[i].offset = (i == 0) ? sizeof(int) + sizeof(Hash) * (header.numOfHashes + 1)
                                       : newHashes[i - 1].offset + newHashes[i - 1].size;
    }

    Hash& lastHash = newHashes[header.numOfHashes];
    memset(&lastHash, 0, sizeof(Hash));
    lastHash.type = type;
    strncpy(lastHash.name, nameOfHash.c_str(), sizeof(lastHash.name) - 1);
    lastHash.size = initialSize;
    lastHash.offset = (header.numOfHashes == 0) ? sizeof(int) + sizeof(Hash)
                                                : newHashes[header.numOfHashes - 1].offset +
                                                      newHashes[header.numOfHashes - 1].size;

    header.numOfHashes++;

    string tmpFile = filename + ".tmp";
    ofstream out(tmpFile, ios::binary);

    out.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
    out.write(reinterpret_cast<const char*>(newHashes), sizeof(Hash) * header.numOfHashes);

    if (hashes) {
        ifstream in(filename, ios::binary);
        in.seekg(sizeof(int) + sizeof(Hash) * (header.numOfHashes - 1));

        for (int i = 0; i < header.numOfHashes - 1; ++i) {
            char* oldData = new char[hashes[i].size];
            in.read(oldData, hashes[i].size);
            out.write(oldData, hashes[i].size);
            delete[] oldData;
        }
        in.close();
    }

    out.write(initialData, initialSize);
    out.close();

    remove(filename.c_str());
    rename(tmpFile.c_str(), filename.c_str());

    delete[] initialData;
    delete[] hashes;
    delete[] newHashes;
}

void DEL(const string& filename, const string& nameOfHash) {
    Header header;
    Hash* hashes = readHash(filename, header);

    if (header.numOfHashes <= 0 || !hashes) {
        delete[] hashes;
        return;
    }

    int deleteIndex = -1;
    for (int i = 0; i < header.numOfHashes; ++i) {
        if (strncmp(hashes[i].name, nameOfHash.c_str(), 63) == 0) {
            deleteIndex = i;
            break;
        }
    }

    if (deleteIndex == -1) {
        delete[] hashes;
        return;
    }

    Hash* newHashes = new Hash[header.numOfHashes - 1];
    int newIndex = 0;
    for (int i = 0; i < header.numOfHashes; ++i) {
        if (i != deleteIndex) {
            newHashes[newIndex++] = hashes[i];
        }
    }

    header.numOfHashes--;

    string tmpFile = filename + ".tmp";
    ofstream out(tmpFile, ios::binary);

    out.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
    out.write(reinterpret_cast<const char*>(newHashes), sizeof(Hash) * header.numOfHashes);

    ifstream in(filename, ios::binary);
    in.seekg(sizeof(int) + sizeof(Hash) * (header.numOfHashes + 1));

    int currentOffset = 0;
    for (int i = 0; i < header.numOfHashes + 1; ++i) {
        if (i != deleteIndex) {
            int size = hashes[i].size;
            char* buffer = new char[size];
            in.read(buffer, size);
            out.write(buffer, size);
            delete[] buffer;
        } else {
            in.seekg(hashes[i].size, ios::cur);
        }
    }

    out.close();
    in.close();

    remove(filename.c_str());
    rename(tmpFile.c_str(), filename.c_str());

    delete[] hashes;
    delete[] newHashes;
}

string findFileName(int argc, char* argv[]) {
    for (int i = 0; i < argc - 1; i++) {
        if (string(argv[i]) == "--file")
            return argv[i + 1];
    }
    return "";
}

string findQuery(int argc, char* argv[]) {
    for (int i = 0; i < argc - 1; i++) {
        if (string(argv[i]) == "--query")
            return argv[i + 1];
    }
    return "";
}

string readQuotedToken(istringstream& iss) {
    iss >> ws;
    if (iss.eof())
        return "";

    char first = iss.peek();
    if (first == '"') {
        iss.get();
        string s;
        getline(iss, s, '"');
        return s;
    } else {
        string s;
        iss >> s;
        return s;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " --file <filename> --query <query>" << endl;
        return 1;
    }

    string filename = findFileName(argc, argv);
    string queryStr = findQuery(argc, argv);

    if (filename.empty() || queryStr.empty()) {
        cerr << "Error: Missing --file or --query parameter" << endl;
        return 1;
    }

    istringstream iss(queryStr);
    string cmd, name, typeStr;
    iss >> cmd;

    if (cmd == "CREATE") {
        iss >> name >> typeStr;

        if (name.empty() || typeStr.empty()) {
            cerr << "Error: CREATE requires name and type parameters" << endl;
            return 1;
        }

        int type;
        if (typeStr == "SET") {
            type = SET;
        } else {
            cerr << "Error: Unknown type '" << typeStr << "'" << endl;
            return 1;
        }

        CREATE(filename, name, type);
        cout << "Structure '" << name << "' of type " << typeStr << " created.\n";
        return 0;
    }

    iss >> name;
    if (name.empty()) {
        cerr << "Error: Command requires structure name" << endl;
        return 1;
    }

    Header header;
    Hash* hashes = readHash(filename, header);

    Hash* target = nullptr;
    int idx = -1;
    if (hashes) {
        for (int i = 0; i < header.numOfHashes; ++i) {
            if (strncmp(hashes[i].name, name.c_str(), 63) == 0) {
                target = &hashes[i];
                idx = i;
                break;
            }
        }
    }

    if (!target) {
        cerr << "Error: Structure '" << name << "' does not exist.\n";
        delete[] hashes;
        return 1;
    }

    if (target->type == SET) {
        ifstream file(filename, ios::binary);
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << endl;
            delete[] hashes;
            return 1;
        }

        file.seekg(sizeof(int) + sizeof(Hash) * header.numOfHashes);
        for (int i = 0; i < idx; ++i) {
            file.seekg(hashes[i].size, ios::cur);
        }

        char* setData = new char[target->size];
        file.read(setData, target->size);
        file.close();

        Set<string>* set = deserializeSet(setData, target->size);
        bool modified = false;

        if (cmd == "SDEL") {
            DEL(filename, name);
            delete set;
            delete[] hashes;
            delete[] setData;
            cout << "Set '" << name << "' deleted.\n";
            return 0;
        } else if (cmd == "SETADD") {
            string val = readQuotedToken(iss);
            if (val.empty()) {
                cerr << "SETADD requires a value\n";
                delete set;
                delete[] hashes;
                delete[] setData;
                return 1;
            }
            set->put(val);
            modified = true;
            cout << "ADD " << val << endl;
        } else if (cmd == "SETDEL") {
            string val = readQuotedToken(iss);
            if (val.empty()) {
                cerr << "SETDEL requires a value\n";
                delete set;
                delete[] hashes;
                delete[] setData;
                return 1;
            }
            set->del(val);
            modified = true;
            cout << "DEL " << val << endl;
        } else if (cmd == "SET_AT") {
            string val = readQuotedToken(iss);
            if (val.empty()) {
                cerr << "SET_AT requires a value\n";
                delete set;
                delete[] hashes;
                delete[] setData;
                return 1;
            }
            bool exists = set->find(val);
            cout << "FIND " << val << ": " << (exists ? "true" : "false") << endl;
        } else if (cmd == "SPRINT") {
            set->print();
        } else {
            cerr << "Error: Unknown command '" << cmd << "' for SET type\n";
            delete set;
            delete[] hashes;
            delete[] setData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeSet(set, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
                if (i == idx) {
                    newHashes[i].size = newSize;
                }
            }

            out.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes), sizeof(Hash) * header.numOfHashes);

            for (int i = 0; i < header.numOfHashes; ++i) {
                if (i == idx) {
                    out.write(newData, newSize);
                } else {
                    ifstream in(filename, ios::binary);
                    in.seekg(sizeof(int) + sizeof(Hash) * header.numOfHashes);
                    for (int j = 0; j < i; ++j) {
                        in.seekg(hashes[j].size, ios::cur);
                    }
                    char* oldData = new char[hashes[i].size];
                    in.read(oldData, hashes[i].size);
                    out.write(oldData, hashes[i].size);
                    delete[] oldData;
                    in.close();
                }
            }

            out.close();

            remove(filename.c_str());
            rename(tmpFile.c_str(), filename.c_str());

            delete[] newHashes;
            delete[] newData;
        }

        delete set;
        delete[] hashes;
        delete[] setData;

    } else {
        cerr << "Error: Unsupported structure type\n";
        delete[] hashes;
        return 1;
    }

    return 0;
}

// g++ set2.cpp array.cpp set.cpp
// ./a.out --file data.bin --query "CREATE myset SET"
// ./a.out --file data.bin --query "SETADD myset apple"
// ./a.out --file data.bin --query "SETDEL myset apple"
// ./a.out --file data.bin --query "SET_AT myset apple"
// ./a.out --file data.bin --query "SDEL myset"