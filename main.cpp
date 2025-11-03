#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <string>
using namespace std;

struct Node {
    int value;
    int index;
    int depth;
    Node* left;
    Node* right;

    Node(int val, int idx, int d)
        : value(val), index(idx), depth(d), left(nullptr), right(nullptr) {}
};

class Tree {
private:
    vector<Node*> nodes;

public:
    Node* root;
    Tree() : root(nullptr) {}

    void createBinaryTree(const vector<int>& arr) {
        if (arr.empty()) return;
        vector<Node*> tempNodes(arr.size(), nullptr);
        for (int i = 0; i < arr.size(); i++) {
            int depth = ceil(log2(i + 2)) - 1;
            Node* node = new Node(arr[i], i, depth);
            tempNodes[i] = node;
            nodes.push_back(node);
            if (i == 0)
                root = node;
            else {
                int parent = (i - 1) / 2;
                if (i == 2 * parent + 1)
                    tempNodes[parent]->left = node;
                else
                    tempNodes[parent]->right = node;
            }
        }
    }

    void exportToJSON(const string& filename) {
        ofstream file(filename);
        file << "{\n  \"nodes\": [\n";
        for (size_t i = 0; i < nodes.size(); i++) {
            Node* n = nodes[i];
            file << "    {\n";
            file << "      \"value\": " << n->value << ",\n";
            file << "      \"index\": " << n->index << ",\n";
            file << "      \"depth\": " << n->depth << ",\n";
            file << "      \"left\": " << (n->left ? to_string(n->left->index) : "null") << ",\n";
            file << "      \"right\": " << (n->right ? to_string(n->right->index) : "null") << "\n";
            file << "    }";
            if (i != nodes.size() - 1) file << ",";
            file << "\n";
        }
        file << "  ]\n}\n";
        file.close();
        cout << "✅ Tree exported to " << filename << " successfully!\n";
    }
};

int main() {
    int n;
    cout << "Enter number of elements in array: ";
    cin >> n;
    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    Tree tree;
    tree.createBinaryTree(arr);
    tree.exportToJSON("output.json");

    return 0;
}
