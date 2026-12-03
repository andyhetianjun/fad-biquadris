// implement trie insertion, removal, prefix searching

module trie;
import <string>;
import <utility>;

using namespace std;
const int NUM_CHARS = 26;

TrieNode::TrieNode() : size{1}, words{0}, isWord{false}, letters{new TrieNode*[NUM_CHARS]{}} {}

TrieNode::~TrieNode() {
    for (int i = 0; i < NUM_CHARS; i++) {
        delete letters[i];
    }
    delete[] letters;
}

TrieNode::TrieNode(const TrieNode& other) : size{other.size}, words{other.words}, isWord{other.isWord}, letters{new TrieNode*[NUM_CHARS]{}} {
    for (int i = 0; i < NUM_CHARS; i++) {
        if (other.letters[i]) {
            letters[i] = new TrieNode{*other.letters[i]};
        }
    }
}

TrieNode::TrieNode(TrieNode&& other) : size{other.size}, words{other.words}, isWord{other.isWord}, letters{other.letters} {
    other.size = 1;
    other.words = 0;
    other.isWord = false;
    other.letters = new TrieNode*[NUM_CHARS]{};
}

TrieNode& TrieNode::operator=(const TrieNode& other) {
    if (this == &other) return *this;

    size = other.size;
    words = other.words;
    isWord = other.isWord;

    for (int i = 0; i < NUM_CHARS; i++) {
        delete letters[i];
    }

    for (int i = 0; i < NUM_CHARS; i++) {
        letters[i] = other.letters[i] ? new TrieNode{*other.letters[i]} : nullptr;
    }

    return *this;
}

TrieNode& TrieNode::operator=(TrieNode&& other) {
    swap(size, other.size);
    swap(words, other.words);
    swap(isWord, other.isWord);
    swap(letters, other.letters);
    return *this;
}

void TrieNode::insert(const string& word) {
    if (word == "") {
        if (!isWord) {
            isWord = true;
            words++;
        }
        return;
    }

    char c = word[0];
    int ind = charToInt(c);
    string newWord = word.substr(1);

    if (!letters[ind]) {
        letters[ind] = new TrieNode{};
    }

    int oldWords = letters[ind]->words;
    letters[ind]->insert(newWord);
    words += letters[ind]->words - oldWords;
}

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

int TrieNode::updateSizeHelper(const TrieNode* node) const {
    if (node == nullptr) {
        return 0;
    }

    int sum = 1;

    for (int i = 0; i < NUM_CHARS; i++) {
        sum += updateSizeHelper(node->letters[i]);
    }
    return sum;
}

void TrieNode::updateSize() {
    size = updateSizeHelper(this);
}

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

string TrieNode::find(const string& word) const {
    const TrieNode* current = this;

    for (char c : word) {
        int ind = charToInt(c);

        if (!current->letters[ind]) {
            return "";
        }
        current = current->letters[ind];
    }

    return current->findHelper(word);
}

int TrieNode::getSize() const {
    return size;
}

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

int TrieNode::charToInt(const char c) const {
    return c - 'a';
}

char TrieNode::intToChar(const int i) const {
    return i + 'a';
}
