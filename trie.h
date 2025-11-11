#ifndef TRIE_H_
#define TRIE_H_

#include <array>
#include <string>

// ----------------------
// TrieNode Declaration
// ----------------------
class TrieNode {
public:
    TrieNode(); // Constructor to initialize members

    TrieNode* Get(const char c);
    void Put(const char c, TrieNode* n);
    bool ContainsKey(const char c);
    void SetEnd();
    bool IsEnd();

private:
    std::array<TrieNode*, 26> children; // Each node can have up to 26 children
    bool isEnd; // Marks if this node represents the end of a word

    // Helper function to map a lowercase character to 0-25 index
    int CharToIndex(const char c);
};

// ----------------------
// Trie Declaration
// ----------------------
class Trie {
public:
    Trie(); // Constructor

    // Inserts @word to the trie
    void Insert(const std::string &word);

    // Returns whether @word is found in the trie
    bool Search(const std::string &word);

    // Returns whether the trie contains a word that begins with @prefix
    bool StartsWith(const std::string &prefix);

private:
    TrieNode* root;

    // Helper function to search against a given prefix
    TrieNode* SearchPrefix(const std::string &prefix);
};

// --------------------------------------------------
// Implementation of TrieNode methods
// --------------------------------------------------

TrieNode::TrieNode() {
    children.fill(nullptr);
    isEnd = false;
}

int TrieNode::CharToIndex(const char c) {
    return c - 'a'; // 'a' -> 0, 'b' -> 1, ..., 'z' -> 25
}

TrieNode* TrieNode::Get(const char c) {
    return children[CharToIndex(c)];
}

void TrieNode::Put(const char c, TrieNode* n) {
    children[CharToIndex(c)] = n;
}

bool TrieNode::ContainsKey(const char c) {
    return children[CharToIndex(c)] != nullptr;
}

void TrieNode::SetEnd() {
    isEnd = true;
}

bool TrieNode::IsEnd() {
    return isEnd;
}

// --------------------------------------------------
// Implementation of Trie methods
// --------------------------------------------------

Trie::Trie() {
    root = new TrieNode();
}

void Trie::Insert(const std::string &word) {
    TrieNode* node = root;
    for (char c : word) {
        if (!node->ContainsKey(c)) {
            node->Put(c, new TrieNode());
        }
        node = node->Get(c);
    }
    node->SetEnd();
}

TrieNode* Trie::SearchPrefix(const std::string &prefix) {
    TrieNode* node = root;
    for (char c : prefix) {
        if (node->ContainsKey(c)) {
            node = node->Get(c);
        } else {
            return nullptr;
        }
    }
    return node;
}

bool Trie::Search(const std::string &word) {
    TrieNode* node = SearchPrefix(word);
    return node != nullptr && node->IsEnd();
}

bool Trie::StartsWith(const std::string &prefix) {
    return SearchPrefix(prefix) != nullptr;
}

// --------------------------------------------------
// Q4.1 Trie Usage - Discussion
// --------------------------------------------------
/*
 * Q4.1: Is the Trie an effective data structure for languages other than English?
 *
 * A Trie can still work for other languages, but the structure would need to
 * adapt to the alphabet size and character set. For example:
 *
 * - In Hindi or other Indian languages, there are more than 26 characters,
 *   including compound letters. The node array would need to be larger or
 *   possibly implemented using a hash map instead of a fixed-size array.
 *
 * - In Mongolian (and languages with long words), tries can become very deep,
 *   which increases memory usage. Compression techniques like a "compressed trie"
 *   or a "ternary search tree" might help in that case.
 *
 * So, while the idea of a trie still works, the implementation needs to
 * consider language-specific features like larger alphabets or complex scripts.
 */

#endif // TRIE_H_
