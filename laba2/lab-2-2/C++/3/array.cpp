#include "array.h"

// добавление в конец
void addToEnd(Array<ANode>* PlayList, const string& nameOfSong, bool type) {
    if (nameOfSong.empty())
        return;
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    ANode* newNode = new ANode[PlayList->len + 1];

    for (int i = 0; i < PlayList->len; i++) {
        newNode[i] = PlayList->head[i];
    }

    newNode[PlayList->len].name = nameOfSong;
    newNode[PlayList->len].type = type;

    delete[] PlayList->head;

    PlayList->head = newNode;
    PlayList->len++;
}

// напечатать
void print(Array<ANode>* PlayList) {
    if (PlayList == nullptr) {
        cout << "Плейлист не существует (nullptr)" << endl;
        return;
    }
    if (PlayList->len == 0) {
        cout << "Плейлист пуст" << endl;
        return;
    }

    for (int i = 0; i < PlayList->len; i++) {
        bool isOpen = PlayList->head[i].type;
        if (PlayList->head[i].name == "")
            continue;
        else if (isOpen)
            cout << "<" << PlayList->head[i].name << ">";
        else
            cout << "</" << PlayList->head[i].name << ">";
    }
    cout << endl;
}