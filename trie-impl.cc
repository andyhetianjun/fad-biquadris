// implement trie insertion, removal, prefix searching

module trie;
import <string>;
import <vector>;
import <memory>;

using namespace std;
const int NUM_CHARS = 26;

TrieNode::TrieNode() : size{1}, words{0}, isWord{false}, letters(NUM_CHARS) {}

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
        letters[ind] = make_unique<TrieNode>();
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
        sum += updateSizeHelper(node->letters[i].get());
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
        current = current->letters[ind].get();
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
