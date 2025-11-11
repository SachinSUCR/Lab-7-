#include <iostream>
#include "trie.h"

int main() {
    // Q3.1 - Tester for Trie implementation
    Trie trie;

    // Step 1: Insert some words
    trie.Insert("hello");
    trie.Insert("hell");
    trie.Insert("help");
    trie.Insert("heat");
    trie.Insert("hot");
    trie.Insert("how");

    // Step 2: Search for exact words
    std::cout << std::boolalpha; // print "true"/"false" instead of 1/0
    std::cout << "Searching for exact words:\n";
    std::cout << "hello -> " << trie.Search("hello") << "\n";
    std::cout << "help -> " << trie.Search("help") << "\n";
    std::cout << "helmet -> " << trie.Search("helmet") << "\n";
    std::cout << "how -> " << trie.Search("how") << "\n";

    // Step 3: Search for prefixes
    std::cout << "\nChecking for prefixes:\n";
    std::cout << "he -> " << trie.StartsWith("he") << "\n";
    std::cout << "ho -> " << trie.StartsWith("ho") << "\n";
    std::cout << "ha -> " << trie.StartsWith("ha") << "\n";
    std::cout << "hel -> " << trie.StartsWith("hel") << "\n";

    std::cout << "\nAll tests complete.\n";
    return 0;
}
