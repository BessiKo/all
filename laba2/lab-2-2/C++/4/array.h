#ifndef ARRAY_H
#define ARRAY_H
#include <iostream>

using namespace std;

struct ANode {
    string songname;
};

struct Array {
    ANode* head;
    int len;
};

Array* createEmptyArray();
void deleteArray(Array* arrToDel);
int getLength(const Array* PlayList);
void addToEnd(Array* PlayList, const string& nameOfSong);
string getIndex(Array* PlayList, int index);
void replaceIndex(Array* PlayList, const string& nameOfSong, int index);
void addIndex(Array* PlayList, const string& nameOfSong, int index);
void deleteIndex(Array* PlayList, int index);
void print(Array* PlayList);

char* serializeArray(const Array* arr, int& outSize);
Array* deserializeArray(const char* data, int size);

#endif