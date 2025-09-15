#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct cmp {
    bool operator()(Node* l, Node* r) { return l->freq > r->freq; }
};

void encode(Node* root, string str, unordered_map<char, string>& huffmanCode) {
    if (!root) return;
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
    }
    encode(root->left, str + "0", huffmanCode);
    encode(root->right, str + "1", huffmanCode);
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
    for (auto p : freq) pq.push(new Node(p.first, p.second));

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* node = new Node('\0', left->freq + right->freq);
        node->left = left;
        node->right = right;
        pq.push(node);
    }

    unordered_map<char, string> huffmanCode;
    Node* root = pq.top();
    encode(root, "", huffmanCode);

    // Save Huffman code map
    uint16_t mapSize = huffmanCode.size();
    out.write(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));
    for (auto &p : huffmanCode) {
        out.write(&p.first, 1);
        uint8_t len = p.second.size();
        out.write(reinterpret_cast<char*>(&len), 1);
        out.write(p.second.c_str(), len);
    }

    // Encode text
    string encoded = "";
    for (char c : text) encoded += huffmanCode[c];

    // Pad to multiple of 8 bits
    uint8_t padding = 8 - (encoded.size() % 8);
    if (padding == 8) padding = 0;
    for (uint8_t i = 0; i < padding; i++) encoded += '0';
    out.write(reinterpret_cast<char*>(&padding), 1);

    // Write bits as bytes
    for (size_t i = 0; i < encoded.size(); i += 8) {
        bitset<8> b(encoded.substr(i, 8));
        unsigned char byte = (unsigned char)b.to_ulong();
        out.write(reinterpret_cast<char*>(&byte), 1);
    }

    cout << "File compressed successfully.\n";
    return 0;
}
