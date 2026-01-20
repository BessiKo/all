#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

enum class Color { Red, Black };

struct TNode {
    int Data;
    Color color;
    TNode* Left;
    TNode* Right;
    TNode* Parent;
};

struct RBTree {
    TNode* Root = nullptr;
};

Color GetColor(TNode* node);
void SetColor(TNode* node, Color color);

void InsertValue(TNode*& root, int value);
void DeleteValue(TNode*& root, int data);
TNode* Find(TNode* node, int data);
bool IsFind(TNode* root, int data);

void FixInsertRBTree(TNode*& root, TNode* node);
void FixDeleteRBTree(TNode*& root, TNode* x);
void RotateLeft(TNode*& root, TNode* node);
void RotateRight(TNode*& root, TNode* node);
void Transplant(TNode*& root, TNode* u, TNode* v);
TNode* MinValueNode(TNode* node);
TNode* FindNode(TNode* root, int data);

void MergeTrees(TNode*& targetRoot, TNode* sourceRoot);

void PreoderPrint(TNode* root);
void InorderPrint(TNode* root);
void PostorderPrint(TNode* root);
void PrintWidth(TNode* root);

void FreeTree(TNode* node);

int calculateSerializedSize(TNode* node);

void serializeTreeRec(TNode* node, char*& ptr);
char* serializeTree(TNode* root, int& outSize);

TNode* deserializeTree(const char* data, int size, const char*& ptr);

TNode* deserializeTree(const char* data, int size);

int GetTreeSize(TNode* node);
void PrintTreePretty(TNode* root, string prefix = "", bool isLeft = true);