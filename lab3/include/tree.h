#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

enum class Color { Red, Black };

struct TNode {
    int Data;
    Color color;
    TNode* Left;
    TNode* Right;
    TNode* Parent;
};

class RBTree {
  private:
    TNode* root;

    Color GetColor(TNode* node) const;
    void SetColor(TNode* node, Color color);
    void RotateLeft(TNode* node);
    void RotateRight(TNode* node);
    void FixInsertRBTree(TNode* node);
    void Transplant(TNode* u, TNode* v);
    TNode* MinValueNode(TNode* node) const;
    TNode* FindNode(int data) const;
    void FixDeleteRBTree(TNode* x);
    TNode* Find(TNode* node, int data) const;
    void MergeHelper(TNode* sourceNode);
    void PreoderPrint(TNode* node) const;
    void InorderPrint(TNode* node) const;
    void PostorderPrint(TNode* node) const;
    void FreeTree(TNode* node);
    int calculateSerializedSize(TNode* node) const;
    void serializeTreeRec(TNode* node, char*& ptr) const;
    TNode* deserializeTree(const char* data, int size, const char*& ptr);
    int GetTreeSize(TNode* node) const;
    void PrintTreePretty(TNode* node, string prefix, bool isLeft) const;

  public:
    RBTree();

    RBTree(const string& name, const json& input);

    ~RBTree();

    void InsertValue(int value);
    void DeleteValue(int data);
    bool IsFind(int data) const;
    void MergeTrees(const RBTree& sourceTree);
    void PreoderPrint() const;
    void InorderPrint() const;
    void PostorderPrint() const;
    void PrintWidth() const;
    void PrintTreePretty() const;
    char* serializeTree(int& outSize) const;
    void deserializeTree(const char* data, int size);
    int GetTreeSize() const;
    TNode* GetNodePtr(int value) const;
    void TestFixDelete(TNode* x);
    void TestSetColor(int value, Color color);

    void treeToJSON(const string& name, json& output);
};