#include "handler.h"
#include "testing.h"

string findFileName(int argc, char* argv[]);
string findQuery(int argc, char* argv[]);
Hash* readHash(const string& filename, Header& header);
void CREATE(const string& filename, const string& nameOfHash, int type);

int main(int argc, char* argv[]) {
#ifdef RUN_TESTS
    run(argc, argv);
    return 0;

#elifdef RUN

    string filename = findFileName(argc, argv);
    string queryStr = findQuery(argc, argv);
    if (filename.empty() || queryStr.empty()) {
        cerr << "Usage: --file <filename> --query <command>\n";
        return 1;
    }

    istringstream iss(queryStr);
    string cmd, name, typeStr;
    iss >> cmd >> name;
    if (cmd == "CREATE")
        iss >> typeStr;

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

    if (cmd == "CREATE") {
        if (target) {
            cerr << "Structure '" << name << "' already exists\n";
            delete[] hashes;
            return 1;
        }
        int type;
        if (typeStr == "ARRAY")
            type = ARRAY;
        else if (typeStr == "QUEUE")
            type = QUEUE;
        else if (typeStr == "STACK")
            type = STACK;
        else if (typeStr == "FLIST")
            type = FLIST;
        else if (typeStr == "DLIST")
            type = DLIST;
        else if (typeStr == "TREE")
            type = TREE;
        else if (typeStr == "CHAINS")
            type = CHAINS;
        else if (typeStr == "OPEN")
            type = OPEN;
        else {
            cerr << "Unknown type: " << typeStr << "\n";
            delete[] hashes;
            return 1;
        }
        CREATE(filename, name, type);
        delete[] hashes;
        cout << "Created " << name << " of type " << typeStr << "\n";
        return 0;
    }

    if (!target) {
        cerr << "Structure '" << name << "' not found\n";
        delete[] hashes;
        return 1;
    }

    int totalDataSize = 0;
    if (hashes) {
        for (int i = 0; i < header.numOfHashes; ++i) {
            totalDataSize += hashes[i].size;
        }
    }

    char* allData = nullptr;
    if (totalDataSize > 0) {
        allData = new char[totalDataSize];
        ifstream file(filename, ios::binary);
        file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
        file.read(allData, totalDataSize);
    }

    int dataOffset = 0;
    if (hashes) {
        for (int i = 0; i < idx; ++i) {
            dataOffset += hashes[i].size;
        }
    }

    switch (target->type) {
    case ARRAY:
        handleArray(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case FLIST:
        handleForwardList(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case DLIST:
        handleDoubleList(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case STACK:
        handleStack(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case QUEUE:
        handleQueue(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case TREE:
        handleTree(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case CHAINS:
        handleChains(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    case OPEN:
        handleOpen(filename, *target, cmd, iss, hashes, allData, dataOffset, idx, header);
        break;
    default:
        cerr << "Unknown structure type\n";
        delete[] hashes;
        delete[] allData;
        return 1;
    }

    delete[] hashes;
    delete[] allData;
    return 0;
#endif
}