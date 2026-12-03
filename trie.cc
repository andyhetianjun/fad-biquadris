// declare the TrieNode structure for command prefix resolution from a2q3

export module trie;
import <string>;

export struct TrieNode {
  int size;           // size of the trie rooted at this node
  int words;          // number of words that go through this node of the trie
  bool isWord;        // is this particular prefix a word itself?
  TrieNode **letters; // array of TrieNode pointers

  // Initializes an "empty" node. size = 1 (only root node), words = 0, isWord = false.
  // Creates array of NUM_CHARS TrieNode pointers, each set to nullptr.
  TrieNode();
  ~TrieNode();

  TrieNode(const TrieNode &other);
  TrieNode(TrieNode &&other);

  TrieNode &operator=(const TrieNode &other);
  TrieNode &operator=(TrieNode &&other);

  // Inserts word in this node if it does not already exist.
  void insert(const std::string &word);

  // Removes the word from this node, if applicable, by marking word as no
  // longer being a word.
  void remove(const std::string &word);

  // Recalculates the size of the trie by counting all of the nodes.
  void updateSize();

  // Returns all of the autocompletions for the specified string.
  // If there is more than one, each is separated by a single space.
  // If there are none, an empty string is returned.
  std::string find(const std::string &word) const;

  // returns the size of the trie rooted at this node
  int getSize() const;

  // returns the number of the words that have "word" as their prefix or 0
  int getNumWords(const std::string &word) const;

  // HELPER METHODS
  // *** Add helper methods if needed. ***
  int updateSizeHelper(const TrieNode* node) const;
  std::string findHelper(const std::string& prefix) const;
  int charToInt(const char c) const;
  char intToChar(const int i) const;
};
