#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

// Compare for priority queue
struct cmp { 
    bool operator()(Node* l, Node* r) { return l->freq > r->freq; }
};

// Build Huffman codes
void buildCodes(Node* root, string str, unordered_map<char, string> &codes) {
    if (!root) return;
    if (!root->left && !root->right) codes[root->ch] = str;
    buildCodes(root->left, str + "0", codes);
    buildCodes(root->right, str + "1", codes);
}

// Serialize tree for decompression
void writeTree(ofstream &out, Node* root) {
    if (!root) return;
    if (!root->left && !root->right) {
        out.put('1');   // Leaf marker
        out.put(root->ch);
    } else {
        out.put('0');   // Internal node
        writeTree(out, root->left);
        writeTree(out, root->right);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: compress <input_file> <output_file>\n";
        return 1;
    }

    ifstream in(argv[1], ios::binary);
    ofstream out(argv[2], ios::binary);

    string text((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    unordered_map<char, int> freq;
    for (char c : text) freq[c]++;

    priority_queue<Node*, vector<Node*>, cmp> pq;
    for (auto &p : freq) pq.push(new Node(p.first, p.second));

    while (pq.size() > 1) {
        Node *l = pq.top(); pq.pop();
        Node *r = pq.top(); pq.pop();
        Node *parent = new Node('\0', l->freq + r->freq);
        parent->left = l; parent->right = r;
        pq.push(parent);
    }

    Node* root = pq.top();
    unordered_map<char, string> codes;
    buildCodes(root, "", codes);

    // Write tree first
    writeTree(out, root);

    // Write text length for decompression (fixed issue)
    uint64_t textSize = text.size();
    out.write(reinterpret_cast<char*>(&textSize), sizeof(textSize));

    // Encode text
    string bitStr = "";
    for (char c : text) bitStr += codes[c];

    // Convert bits to bytes
    while (bitStr.size() % 8 != 0) bitStr += '0'; // padding
    for (size_t i = 0; i < bitStr.size(); i += 8) {
        bitset<8> b(bitStr.substr(i, 8));
        out.put((char)b.to_ulong());
    }

    cout << "Compression complete!\n";
    return 0;
}
