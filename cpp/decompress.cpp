#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    Node *left, *right;
    Node(char c) : ch(c), left(nullptr), right(nullptr) {}
};

// Rebuild Huffman tree from file
Node* readTree(ifstream &in) {
    char flag;
    in.get(flag);
    if (!in) return nullptr;

    if (flag == '1') { // Leaf
        char c;
        in.get(c);
        return new Node(c);
    } else { // Internal
        Node* node = new Node('\0');
        node->left = readTree(in);
        node->right = readTree(in);
        return node;
    }
}

// Decode the bits using Huffman tree
void decode(Node* root, string &bits, ofstream &out, uint64_t textSize) {
    Node* curr = root;
    uint64_t decoded = 0;

    for (char bit : bits) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (!curr->left && !curr->right) {
            out.put(curr->ch);
            curr = root;
            decoded++;
            if (decoded >= textSize) break; // stop after decoding original text size
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: decompress <input_file> <output_file>\n";
        return 1;
    }

    ifstream in(argv[1], ios::binary);
    ofstream out(argv[2], ios::binary);

    // Rebuild Huffman tree
    Node* root = readTree(in);

    // Read original text size
    uint64_t textSize;
    in.read(reinterpret_cast<char*>(&textSize), sizeof(textSize));

    // Read remaining bytes as bits
    string bits = "";
    char c;
    while (in.get(c)) {
        bitset<8> b(c);
        bits += b.to_string();
    }

    // Decode
    decode(root, bits, out, textSize);

    cout << "Decompression complete!\n";
    return 0;
}
