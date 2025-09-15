#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    Node *left, *right;
    Node(char c) : ch(c), left(nullptr), right(nullptr) {}
};

Node* buildTree(unordered_map<char, string>& huffmanCode) {
    Node* root = new Node('\0');
    for (auto &p : huffmanCode) {
        Node* curr = root;
        string code = p.second;
        for (size_t i = 0; i < code.size(); i++) {
            if (code[i] == '0') {
                if (!curr->left) curr->left = new Node('\0');
                curr = curr->left;
            } else {
                if (!curr->right) curr->right = new Node('\0');
                curr = curr->right;
            }
        }
        curr->ch = p.first;
    }
    return root;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: decompress <input_file> <output_file>\n";
        return 1;
    }

    ifstream in(argv[1], ios::binary);
    ofstream out(argv[2], ios::binary);

    // Read Huffman code map
    uint16_t mapSize;
    in.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));
    unordered_map<char, string> huffmanCode;
    for (int i = 0; i < mapSize; i++) {
        char ch;
        in.read(&ch, 1);
        uint8_t len;
        in.read(reinterpret_cast<char*>(&len), 1);
        string code(len, ' ');
        in.read(&code[0], len);
        huffmanCode[ch] = code;
    }

    // Rebuild Huffman tree
    Node* root = buildTree(huffmanCode);

    // Read padding
    uint8_t padding;
    in.seekg(-1, ios::end);
    in.read(reinterpret_cast<char*>(&padding), 1);

    // Read encoded data
    in.seekg(sizeof(mapSize) + mapSize * 2, ios::beg);
    vector<unsigned char> bytes((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    bytes.pop_back(); // remove padding byte at the end

    string encoded = "";
    for (unsigned char byte : bytes) {
        bitset<8> b(byte);
        encoded += b.to_string();
    }
    if (padding > 0) encoded = encoded.substr(0, encoded.size() - padding);

    // Decode
    Node* curr = root;
    for (char bit : encoded) {
        curr = (bit == '0') ? curr->left : curr->right;
        if (!curr->left && !curr->right) {
            out << curr->ch;
            curr = root;
        }
    }

    cout << "File decompressed successfully.\n";
    return 0;
}
