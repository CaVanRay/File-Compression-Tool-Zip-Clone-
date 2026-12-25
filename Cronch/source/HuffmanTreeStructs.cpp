/**********************************************************************************************************************
Title: Huffman Tree Structs
Author: Cavan Ray Theiss
Date: 10/1/2026
Description/Purpose:

all of the structs and classes for building a Huffman tree

***********************************************************************************************************************/

#include "cronchHeaders.h"

/***************************************************************************
*
*      Structure for each node on the huffman tree
*      
***************************************************************************/

// input: a byte from vector list and a matching int from array
// output: structure that tracks original byte, eventual ID, connections to 
//         other nodes

struct treeNode{

    bool isLeaf = false;
    size_t freq; // frequency weight (for building the tree)
    std::byte ogNumber; // only needed for leaves, internal nodes don't have an original byte
    // replacing with a table
    uint32_t nodeID = 0; 
    // uint8_t nodeDepth = 0;
    treeNode* left = nullptr;
    treeNode* right = nullptr;

    // Default constructor
    treeNode() : isLeaf(false), ogNumber(0), freq(0), left(nullptr), right(nullptr) {}

    // Leaf node constructor
    treeNode(std::byte oG, size_t oGFreq) : isLeaf(true), freq(oGFreq), ogNumber(oG), left(nullptr), right(nullptr) {}

    // Internal node constructor
    treeNode(treeNode* leftChild, treeNode* rightChild) : isLeaf(false), freq(leftChild->freq + rightChild->freq), ogNumber(0), left(leftChild), right(rightChild){}

    // Prevent accidental copying
    treeNode(const treeNode&) = delete;
    treeNode& operator=(const treeNode&) = delete;

    // Recursive destructor - will call on root and then it spreads down the legs
    ~treeNode(){
        delete left;
        delete right;
    }
};

/***************************************************************************
*
*      Comparator for priority queue
*      
***************************************************************************/

// input: pointers to two nodes in the huffman tree
// output: true or false whether the first pointer frequency is smaller

struct compareFreq{

    bool operator()(treeNode* a, treeNode* b) const{ 
        return a->freq > b->freq;
    }
};
