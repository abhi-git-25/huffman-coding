#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

struct TreeNode {
    char tokenChar;
    int freqValue;
    TreeNode *leftNode, *rightNode;
    TreeNode(char c, int f) : tokenChar(c), freqValue(f), leftNode(nullptr), rightNode(nullptr) {}
};

struct ByFreq {
    bool operator()(TreeNode* a, TreeNode* b) {
        return a->freqValue > b->freqValue;
    }
};

TreeNode* makeHuffman(vector<char> textData, vector<int> freqCounter) {
    priority_queue<TreeNode*, vector<TreeNode*>, ByFreq> minHeapQueue;
    size_t idx = 0;
    while (idx < textData.size()) {
        minHeapQueue.push(new TreeNode(textData[idx], freqCounter[idx]));
        ++idx;
    }
    while (minHeapQueue.size() > 1) {
        TreeNode* leftNode = minHeapQueue.top(); minHeapQueue.pop();
        TreeNode* rightNode = minHeapQueue.top(); minHeapQueue.pop();
        TreeNode* parent = new TreeNode('\0', leftNode->freqValue + rightNode->freqValue);
        parent->leftNode = leftNode;
        parent->rightNode = rightNode;
        minHeapQueue.push(parent);
    }
    return minHeapQueue.top();
}

void makeCodes(TreeNode* rootNode, unordered_map<char, string>& codeTable) {
    vector<pair<TreeNode*, string>> stacker;
    if (rootNode) stacker.push_back({rootNode, ""});
    while (!stacker.empty()) {
        auto cur = stacker.back(); stacker.pop_back();
        TreeNode* node = cur.first;
        string bitBuffer = cur.second;
        if (!node->leftNode && !node->rightNode) {
            codeTable[node->tokenChar] = bitBuffer;
            cout << node->tokenChar << " " << bitBuffer << "\n";
        }
        if (node->rightNode) stacker.push_back({node->rightNode, bitBuffer + "1"});
        if (node->leftNode)  stacker.push_back({node->leftNode,  bitBuffer + "0"});
    }
}

int main() {
    vector<char> textData = {'a','b','c','d','e','f'};
    vector<int>  freqCounter = {5,9,12,13,16,45};
    TreeNode* rootNode = makeHuffman(textData, freqCounter);
    unordered_map<char, string> codeTable;
    makeCodes(rootNode, codeTable);
    return 0;
}
