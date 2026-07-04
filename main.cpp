// cppmorse encodes text to Morse code, or decodes it back with -d.
#include <cctype>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

static const std::map<char, std::string>& table() {
    static const std::map<char, std::string> m = {
        {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
        {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
        {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
        {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
        {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
        {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
        {'Y', "-.--"},  {'Z', "--.."},  {'0', "-----"}, {'1', ".----"},
        {'2', "..---"}, {'3', "...--"}, {'4', "....-"}, {'5', "....."},
        {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}};
    return m;
}

static void encode(std::istream& in) {
    std::string word;
    bool firstWord = true;
    while (in >> word) {
        if (!firstWord) std::cout << " / ";
        firstWord = false;
        for (size_t i = 0; i < word.size(); ++i) {
            char c = std::toupper(static_cast<unsigned char>(word[i]));
            auto it = table().find(c);
            if (it == table().end()) continue;
            if (i) std::cout << ' ';
            std::cout << it->second;
        }
    }
    std::cout << '\n';
}

static char decodeSymbol(const std::string& code) {
    for (const auto& [ch, sym] : table())
        if (sym == code) return ch;
    return '?';
}

static void decode(std::istream& in) {
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        std::string tok;
        while (ss >> tok) {
            if (tok == "/")
                std::cout << ' ';
            else
                std::cout << decodeSymbol(tok);
        }
        std::cout << '\n';
    }
}

int main(int argc, char** argv) {
    bool doDecode = false;
    for (int i = 1; i < argc; ++i)
        if (std::strcmp(argv[i], "-d") == 0) doDecode = true;

    if (doDecode)
        decode(std::cin);
    else
        encode(std::cin);
    return 0;
}
