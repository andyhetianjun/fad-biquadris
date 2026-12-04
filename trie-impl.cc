// trie-impl.cc implements insertion, removal and prefix searching for the Trie data structure defined in trie.cc.

module trie;
import <string>;
import <vector>;
import <memory>;

using namespace std;
const int NUM_CHARS = 26;


// Constructor: init TrieNode as a Trie of size 1, with no words.
TrieNode::TrieNode() : size{1}, words{0}, isWord{false}, letters(NUM_CHARS) {}


// insert() inserts a word into the Trie
void TrieNode::insert(const string& word) {

    // Base case for empty string - if this node isn't already a word, mark it as one, otherwise just return.
    if (word == "") {
        if (!isWord) {
            isWord = true;
            words++;
        }
        return;
    }

    char c = word[0]; // set c to the first char in the word
    int ind = charToInt(c); // use conversion function to get index 
    string newWord = word.substr(1); // create the new word used to traverse the trie

    // if there's nothing at this index, then make a new node
    if (!letters[ind]) {
        letters[ind] = make_unique<TrieNode>();
    }

    // recurse, then update words by how much the child's count changed
    int oldWords = letters[ind]->words;
    letters[ind]->insert(newWord);
    words += letters[ind]->words - oldWords;
}


// remove() removes a word from the Trie by marking it as no longer a word (nodes are not deleted).
void TrieNode::remove(const string& word) {
    if (word == "") {
        if (isWord) {
            isWord = false;
            words--;
        }
        return;
    }

    char c = word[0];
    int ind = charToInt(c);
    string newWord = word.substr(1);

    if (letters[ind]) {
        int oldWords = letters[ind]->words;
        letters[ind]->remove(newWord);
        words += letters[ind]->words - oldWords;
    } else {
        return;
    }
}


// Helper function to update the size of the Trie.
int TrieNode::updateSizeHelper(const TrieNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    int sum = 1;

    for (int i = 0; i < NUM_CHARS; i++) {
        sum += updateSizeHelper(node->letters[i].get());
    }
    return sum;
}


// Wrapper function for updating the size of the Trie.
void TrieNode::updateSize() {
    size = updateSizeHelper(this);
}


// Helper function for finding all words in the Trie at or below this node.
string TrieNode::findHelper(const string& prefix) const {
    string result = "";

    if (isWord) {
        result = prefix;
    }

    for (int i = 0; i < NUM_CHARS; i++) {
        if (letters[i]) {
            char c = intToChar(i);
            string completion = letters[i]->findHelper(prefix + c);

            if (completion != "") {
                if (result != "") {
                    result += " ";
                }
                result += completion;
            }
        }
    }
    return result;
}


// Wrapper function for finding all words in the Trie that start with word.
string TrieNode::find(const string& word) const {
    const TrieNode* current = this;

    for (char c : word) {
        int ind = charToInt(c);

        if (!current->letters[ind]) {
            return "";
        }
        current = current->letters[ind].get();
    }

    return current->findHelper(word);
}


// Get the size of a Trie, returning the size field
int TrieNode::getSize() const {
    return size;
}


// Get the number of words in a Trie that start with word.
int TrieNode::getNumWords(const string& word) const {
    if (word == "") {
        return words;
    }

    int ind = charToInt(word[0]);

    if (!letters[ind]) {
        return 0;
    }

    return letters[ind]->getNumWords(word.substr(1));
}


// Conversion function - get the index of the character as a number
int TrieNode::charToInt(const char c) const {
    return c - 'a';
}


// Conversion function - get the character based on index
char TrieNode::intToChar(const int i) const {
    return i + 'a';
}
