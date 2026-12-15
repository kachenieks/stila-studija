//  STILA STUDIJA - Katrīna Blažkova

#include <algorithm>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include <cctype>
#include <utility>
#include <exception>

//  Paligfunkcijas
namespace util {

std::string trim(const std::string& s) {
    const char* ws = " \t\r\n";
    std::size_t a = s.find_first_not_of(ws);
    if (a == std::string::npos) return "";
    std::size_t b = s.find_last_not_of(ws);
    return s.substr(a, b - a + 1);
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> parts;
    std::string cur;
    for (char c : s) {
        if (c == delim) {
            parts.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    parts.push_back(cur);
    return parts;
}

// parbaude: "12" der, "12abc" un "" neder
bool parseInt(const std::string& s, int& out) {
    if (s.empty()) return false;
    try {
        std::size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool fileExists(const std::string& path) {
    std::ifstream f(path);
    return f.good();
}

}  // namespace util

// Item - viens tērpa elements
class Item {
private:
    std::string name_;
    std::string category_;  // apgerbs / apavi / aksesuars
    std::string style_;     // romantisks, elegants, ...
    int price_;
    int sparkle_;           // spozums 1..10

public:
    Item(std::string name, std::string category, std::string style, int price, int sparkle)
        : name_(std::move(name)),
          category_(std::move(category)),
          style_(std::move(style)),
          price_(price),
          sparkle_(sparkle) {}

    const std::string& name() const { return name_; }
    const std::string& category() const { return category_; }
    const std::string& style() const { return style_; }
    int price() const { return price_; }
    int sparkle() const { return sparkle_; }
};

// Client - klients ar vēlmēm
class Client {
private:
    std::string name_;
    std::string occasion_;
    std::string style_;
    int budget_;

public:
    Client(std::string name, std::string occasion, std::string style, int budget)
        : name_(std::move(name)),
          occasion_(std::move(occasion)),
          style_(std::move(style)),
          budget_(budget) {}

    const std::string& name() const { return name_; }
    const std::string& occasion() const { return occasion_; }
    const std::string& style() const { return style_; }
    int budget() const { return budget_; }
};

int main() {
    int choice;
    do {
        std::cout << "\nSTILA STUDIJA\n1) Sakt jaunu speli\n0) Iziet\nIzvele: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1) std::cout << "Spele tiek izstradata.\n";
    } while (choice != 0);
}
