#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord;
    string meaning;

    TrieNode() {
        isEndOfWord = false;
        meaning = "";
    }
};

class Trie {
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    // Insert a word with its meaning
    void insert(string word, string meaning) {
        TrieNode* curr = root;

        for (char ch : word) {
            if (curr->children.find(ch) == curr->children.end()) {
                curr->children[ch] = new TrieNode();
            }
            curr = curr->children[ch];
        }

        curr->isEndOfWord = true;
        curr->meaning = meaning;
    }

    // Search for a word and return its meaning
    string search(string word) {
        TrieNode* curr = root;

        for (char ch : word) {
            if (curr->children.find(ch) == curr->children.end()) {
                return "";
            }
            curr = curr->children[ch];
        }

        if (curr->isEndOfWord)
            return curr->meaning;

        return "";
    }

    // Display all words starting with a prefix
    void suggestions(TrieNode* curr, string prefix) {
        if (curr->isEndOfWord) {
            cout << prefix << " : " << curr->meaning << endl;
        }

        for (auto child : curr->children) {
            suggestions(child.second, prefix + child.first);
        }
    }

    // Find the prefix and display suggestions
    void autoSuggest(string prefix) {
        TrieNode* curr = root;

        for (char ch : prefix) {
            if (curr->children.find(ch) == curr->children.end()) {
                cout << "No suggestions found!\n";
                return;
            }
            curr = curr->children[ch];
        }

        cout << "Suggestions:\n";
        suggestions(curr, prefix);
    }
};

int main() {
    Trie t;

    // Insert dictionary words with their meanings

// A
t.insert("apple", "A fruit that grows on a tree");
t.insert("application", "A software program designed for a task");
t.insert("apply", "To make a formal request");
t.insert("amazing", "Causing great surprise or wonder");
t.insert("ability", "The power or skill to do something");

// B
t.insert("book", "A collection of written or printed pages");
t.insert("banana", "A long curved fruit with yellow skin");
t.insert("beautiful", "Pleasing to the senses or mind");
t.insert("brave", "Ready to face danger without fear");
t.insert("bright", "Giving out or reflecting much light");

// C
t.insert("cat", "A small domesticated carnivorous mammal");
t.insert("computer", "An electronic device that processes data");
t.insert("college", "An educational institution");
t.insert("courage", "The ability to face fear or difficulty");
t.insert("creative", "Having the ability to produce original ideas");

// D
t.insert("dictionary", "A book containing words and their meanings");
t.insert("develop", "To grow or cause something to grow");
t.insert("dream", "A series of thoughts during sleep or an ambition");
t.insert("data", "Facts and information used for analysis");
t.insert("decision", "A conclusion reached after consideration");

// E
t.insert("education", "The process of learning and gaining knowledge");
t.insert("elephant", "A large mammal with a trunk");
t.insert("energy", "The capacity to do work");
t.insert("elegant", "Graceful and stylish in appearance");
t.insert("excellent", "Extremely good or outstanding");

// F
t.insert("friend", "A person whom one knows and likes");
t.insert("freedom", "The state of being free");
t.insert("flower", "The seed-producing part of a plant");
t.insert("future", "The time that is yet to come");
t.insert("function", "A task or activity performed by something");

// G
t.insert("garden", "A piece of land used for growing plants");
t.insert("generous", "Willing to give and share with others");
t.insert("growth", "The process of increasing in size or development");
t.insert("goal", "An aim or desired result");
t.insert("great", "Of an extent, amount, or intensity considerably above average");

// H
t.insert("happy", "Feeling or showing pleasure");
t.insert("honest", "Truthful and sincere");
t.insert("history", "The study of past events");
t.insert("hope", "A feeling of expectation for something good");
t.insert("human", "A person belonging to the species Homo sapiens");

// I
t.insert("idea", "A thought or suggestion");
t.insert("important", "Having great significance or value");
t.insert("intelligent", "Having the ability to learn and understand");
t.insert("internet", "A global network connecting computers");
t.insert("improve", "To make something better");

// J
t.insert("journey", "An act of travelling from one place to another");
t.insert("justice", "Fair treatment according to law or morality");
t.insert("joy", "A feeling of great happiness");
t.insert("judge", "A person who makes decisions in a court");

// K
t.insert("knowledge", "Information and understanding gained through learning");
t.insert("kind", "Friendly, generous, and considerate");
t.insert("kingdom", "A country ruled by a king or queen");

// L
t.insert("language", "A system of communication using words or symbols");
t.insert("library", "A place where books and other resources are kept");
t.insert("learning", "The process of acquiring knowledge or skills");
t.insert("light", "A form of energy that makes things visible");

// M
t.insert("machine", "A device that performs a particular task");
t.insert("memory", "The ability to store and recall information");
t.insert("motivation", "The reason or desire for doing something");
t.insert("mountain", "A large natural elevation of the earth");

// N
t.insert("nature", "The physical world and its living things");
t.insert("network", "A group of interconnected computers or things");
t.insert("necessary", "Needed or required");
t.insert("novel", "A long fictional story");

// O
t.insert("ocean", "A very large body of salt water");
t.insert("opportunity", "A suitable time or situation to do something");
t.insert("optimistic", "Hopeful about the future");
t.insert("organize", "To arrange things systematically");

// P
t.insert("program", "A set of instructions for a computer");
t.insert("patience", "The ability to wait calmly");
t.insert("peace", "A state of calm and freedom from conflict");
t.insert("power", "The ability or capacity to do something");
t.insert("progress", "Movement towards a desired goal");

// Q
t.insert("quality", "The standard of something measured against others");
t.insert("question", "A sentence asking for information");
t.insert("quick", "Moving or happening at a fast rate");

// R
t.insert("respect", "A feeling of admiration for someone");
t.insert("research", "A systematic investigation to discover facts");
t.insert("responsibility", "A duty or task that one is expected to perform");
t.insert("reliable", "Able to be trusted or depended upon");

// S
t.insert("science", "The systematic study of the natural world");
t.insert("success", "The achievement of a desired goal");
t.insert("student", "A person who studies");
t.insert("strength", "The quality of being strong");
t.insert("solution", "An answer to a problem");

// T
t.insert("technology", "The application of scientific knowledge for practical purposes");
t.insert("teacher", "A person who helps others learn");
t.insert("trie", "A tree-like data structure used to store strings");
t.insert("truth", "The quality of being in accordance with facts");
t.insert("talent", "A natural ability or skill");

// U
t.insert("unique", "Being the only one of its kind");
t.insert("universe", "All existing matter and space");
t.insert("understand", "To know the meaning of something");
t.insert("useful", "Able to be used for a practical purpose");

// V
t.insert("value", "The importance or usefulness of something");
t.insert("victory", "An act of defeating an opponent");
t.insert("village", "A small settlement in a rural area");
t.insert("vision", "The ability to see or imagine future possibilities");

// W
t.insert("wisdom", "The ability to make sensible decisions");
t.insert("wonderful", "Extremely good or enjoyable");
t.insert("world", "The earth and all its inhabitants");
t.insert("welcome", "A friendly greeting to someone arriving");

// X
t.insert("xenon", "A chemical element with symbol Xe");
t.insert("xylophone", "A musical instrument with wooden bars");

// Y
t.insert("youth", "The period of being young");
t.insert("year", "A period of twelve months");
t.insert("young", "Having lived or existed for a relatively short time");

// Z
t.insert("zebra", "An African animal with black and white stripes");
t.insert("zeal", "Great energy or enthusiasm");
t.insert("zero", "The number representing no quantity");

    int choice;
    string word, meaning;

    do {
        cout << "\n--- Dictionary Using Trie ---\n";
        cout << "1. Insert word\n";
        cout << "2. Search word\n";
        cout << "3. Auto-suggest\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter word: ";
            cin >> word;
            cin.ignore();

            cout << "Enter meaning: ";
            getline(cin, meaning);

            t.insert(word, meaning);
            cout << "Word inserted successfully!\n";
            break;

        case 2:
            cout << "Enter word to search: ";
            cin >> word;

            meaning = t.search(word);

            if (meaning != "")
                cout << "Meaning: " << meaning << endl;
            else
                cout << "Word not found!\n";
            break;

        case 3:
            cout << "Enter prefix: ";
            cin >> word;

            t.autoSuggest(word);
            break;

        case 4:
            cout << "Exiting dictionary...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}