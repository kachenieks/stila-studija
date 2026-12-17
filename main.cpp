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

// Stingra skaitla parbaude: "12" der, "12abc" un "" neder.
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

// Izmet, ja ievade vairs nav pieejama (piem. Ctrl+Z / Ctrl+D)
struct InputClosed {};

int askInt(const std::string& prompt, int lo, int hi) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) throw InputClosed{};
        int v = 0;
        if (util::parseInt(util::trim(line), v) && v >= lo && v <= hi) return v;
        std::cout << "  Ievadi skaitli no " << lo << " lidz " << hi << ".\n";
    }
}

std::string askLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return util::trim(line);
}

//  Item - viens tērpa elements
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

//  Client - klients ar vēlmēm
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

//  Wardrobe - tērpu katalogs, ielasa items.txt
//  Formats: nosaukums|kategorija|stils|cena|spozums
class Wardrobe {
private:
    std::vector<Item> items_;
    std::vector<std::string> warnings_;

    void warn(int lineNo, const std::string& msg) {
        warnings_.push_back("rinda " + std::to_string(lineNo) + ": " + msg);
    }

public:
    // false = failu neizdevas atvert
    bool load(const std::string& path) {
        items_.clear();
        warnings_.clear();
        std::ifstream in(path);
        if (!in) return false;

        std::string line;
        int lineNo = 0;
        while (std::getline(in, line)) {
            ++lineNo;
            line = util::trim(line);
            if (line.empty() || line[0] == '#') continue;

            auto p = util::split(line, '|');
            if (p.size() != 5) {
                warn(lineNo, "nepareizs lauku skaits (vajag 5), rinda izlaista");
                continue;
            }
            for (auto& x : p) x = util::trim(x);

            std::string category = util::toLower(p[1]);
            if (p[0].empty() || p[2].empty()) {
                warn(lineNo, "tuksi nosaukums vai stils, rinda izlaista");
                continue;
            }
            if (category != "apgerbs" && category != "apavi" && category != "aksesuars") {
                warn(lineNo, "nezina kategorija '" + p[1] + "', rinda izlaista");
                continue;
            }
            int price = 0, sparkle = 0;
            if (!util::parseInt(p[3], price) || price < 0) {
                warn(lineNo, "nederiga cena, rinda izlaista");
                continue;
            }
            if (!util::parseInt(p[4], sparkle) || sparkle < 1 || sparkle > 10) {
                warn(lineNo, "spozums jabut 1..10, rinda izlaista");
                continue;
            }
            items_.emplace_back(p[0], category, util::toLower(p[2]), price, sparkle);
        }
        return true;
    }

    std::size_t size() const { return items_.size(); }
    const std::vector<std::string>& warnings() const { return warnings_; }

    std::vector<const Item*> byCategory(const std::string& category) const {
        std::vector<const Item*> result;
        for (const auto& it : items_)
            if (it.category() == category) result.push_back(&it);
        return result;
    }
};

//  ClientList - klientu saraksts, ielasa clients.txt
//  Formats: vards|gadijums|stils|budzets
class ClientList {
private:
    std::vector<Client> clients_;
    std::vector<std::string> warnings_;

    void warn(int lineNo, const std::string& msg) {
        warnings_.push_back("rinda " + std::to_string(lineNo) + ": " + msg);
    }

public:
    bool load(const std::string& path) {
        clients_.clear();
        warnings_.clear();
        std::ifstream in(path);
        if (!in) return false;

        std::string line;
        int lineNo = 0;
        while (std::getline(in, line)) {
            ++lineNo;
            line = util::trim(line);
            if (line.empty() || line[0] == '#') continue;

            auto p = util::split(line, '|');
            if (p.size() != 4) {
                warn(lineNo, "nepareizs lauku skaits (vajag 4), rinda izlaista");
                continue;
            }
            for (auto& x : p) x = util::trim(x);

            if (p[0].empty() || p[1].empty() || p[2].empty()) {
                warn(lineNo, "tukss lauks, rinda izlaista");
                continue;
            }
            int budget = 0;
            if (!util::parseInt(p[3], budget) || budget <= 0) {
                warn(lineNo, "nederigs budzets, rinda izlaista");
                continue;
            }
            clients_.emplace_back(p[0], p[1], util::toLower(p[2]), budget);
        }
        return true;
    }

    std::size_t size() const { return clients_.size(); }
    const Client& at(std::size_t i) const { return clients_.at(i); }
    const std::vector<std::string>& warnings() const { return warnings_; }
};

//  Player - spelētājs
class Player {
private:
    std::string name_;
    int stars_ = 0;
    int coins_ = 0;
    int rounds_ = 0;

public:
    explicit Player(std::string name = "Stiliste") : name_(name.empty() ? "Stiliste" : std::move(name)) {}

    void setName(const std::string& n) { name_ = n.empty() ? "Stiliste" : n; }
    void addResult(int stars, int tip) {
        stars_ += stars;
        coins_ += tip;
        ++rounds_;
    }

    const std::string& name() const { return name_; }
    int stars() const { return stars_; }
    int coins() const { return coins_; }
    int rounds() const { return rounds_; }
};

//  ScoreBoard - rekordu tabula, glabajas scores.txt
//  Formats: vards|zvaigznes|monetas
class ScoreBoard {
private:
    struct Entry {
        std::string name;
        int stars;
        int coins;
    };
    std::vector<Entry> entries_;
    std::vector<std::string> warnings_;

    void sortEntries() {
        std::stable_sort(entries_.begin(), entries_.end(), [](const Entry& a, const Entry& b) {
            if (a.stars != b.stars) return a.stars > b.stars;
            return a.coins > b.coins;
        });
        if (entries_.size() > 10) entries_.resize(10);
    }

public:
    // Ja faila nav - tabula vienkarsi sakas tuksa (tas nav kluda)
    void load(const std::string& path) {
        entries_.clear();
        warnings_.clear();
        std::ifstream in(path);
        if (!in) return;

        std::string line;
        int lineNo = 0;
        while (std::getline(in, line)) {
            ++lineNo;
            line = util::trim(line);
            if (line.empty() || line[0] == '#') continue;
            auto p = util::split(line, '|');
            int stars = 0, coins = 0;
            if (p.size() != 3 || util::trim(p[0]).empty() || !util::parseInt(util::trim(p[1]), stars) ||
                !util::parseInt(util::trim(p[2]), coins) || stars < 0 || coins < 0) {
                warnings_.push_back("rinda " + std::to_string(lineNo) + ": bojats ieraksts, izlaists");
                continue;
            }
            entries_.push_back({util::trim(p[0]), stars, coins});
        }
        sortEntries();
    }

    bool save(const std::string& path) const {
        std::ofstream out(path);
        if (!out) return false;
        out << "# vards|zvaigznes|monetas\n";
        for (const auto& e : entries_) out << e.name << '|' << e.stars << '|' << e.coins << '\n';
        return static_cast<bool>(out);
    }

    void add(const Player& p) {
        // '|' vardaa nedrikst but, lai neapjuktu formats
        std::string name = p.name();
        std::replace(name.begin(), name.end(), '|', '/');
        entries_.push_back({name, p.stars(), p.coins()});
        sortEntries();
    }

    void print() const {
        std::cout << "\n  *** REKORDU TABULA ***\n";
        if (entries_.empty()) {
            std::cout << "  (vel nav neviena rezultata)\n";
            return;
        }
        int i = 1;
        for (const auto& e : entries_) {
            std::cout << "  " << i++ << ". " << e.name << "  -  " << e.stars << " zvaigznes, " << e.coins
                      << " monetas\n";
        }
    }

    const std::vector<std::string>& warnings() const { return warnings_; }
};

//  Noklusejuma dati (ja fails nav atrasts, tiek izveidots)
namespace defaults {

const char* ITEMS = R"(# Terpu katalogs
# Formats: nosaukums|kategorija|stils|cena|spozums(1-10)
# Kategorijas: apgerbs, apavi, aksesuars
# Stili: romantisks, elegants, sportisks, kazual, rokigs, universals
# Rindas, kas sakas ar #, tiek ignoretas.

Roza tilla kleita|apgerbs|romantisks|45|8
Ziedu sundress|apgerbs|romantisks|38|6
Melna vakarkleita|apgerbs|elegants|80|9
Zida kostims|apgerbs|elegants|90|8
Pastela treninga komplekts|apgerbs|sportisks|35|4
Dzinsu kleita|apgerbs|kazual|30|5
Adas jaka ar nitem|apgerbs|rokigs|60|7
Balta bluze un svarki|apgerbs|universals|40|5

Balerinu kurpes|apavi|romantisks|25|5
Perlu sandales|apavi|romantisks|45|7
Augstpapedu kurpes|apavi|elegants|55|8
Balti kedi|apavi|sportisks|40|4
Converse stila kedi|apavi|kazual|35|4
Kaujas zabaki|apavi|rokigs|50|6
Bezas sandales|apavi|universals|20|3

Perlu kaklarota|aksesuars|elegants|40|9
Matu lentes ar bantiti|aksesuars|romantisks|8|4
Sirsnu saulesbrilles|aksesuars|romantisks|14|5
Sporta josta|aksesuars|sportisks|12|2
Salmu cepure|aksesuars|kazual|15|4
Naglu aproce|aksesuars|rokigs|18|6
Zelta auskari|aksesuars|universals|25|6
)";

const char* CLIENTS = R"(# Klientes
# Formats: vards|gadijums|stils|budzets
Anna|Randins parka|romantisks|110
Marta|Skolas balle|elegants|200
Liene|Rita skriesana|sportisks|90
Kate|Kafejnicas tiksanas|kazual|85
Roberta|Rokkoncerts|rokigs|130
Ieva|Dzimsanas diena|romantisks|120
Sofija|Biznesa vakars|elegants|220
)";

}  // namespace defaults

//  Game - spēles vadība
class Game {
private:
    static constexpr const char* ITEMS_FILE = "items.txt";
    static constexpr const char* CLIENTS_FILE = "clients.txt";
    static constexpr const char* SCORES_FILE = "scores.txt";
    static constexpr int ROUNDS = 5;

    Wardrobe wardrobe_;
    ClientList clients_;
    ScoreBoard scores_;
    std::mt19937 rng_;

    // ---- datu ielade ----
    static void printWarnings(const std::string& file, const std::vector<std::string>& w) {
        if (w.empty()) return;
        std::cout << "  ! " << file << ": atrastas problemas (" << w.size() << "):\n";
        for (const auto& s : w) std::cout << "      - " << s << "\n";
    }

    // Ja fails nav, izveido ar noklusejuma saturu
    static void ensureFile(const std::string& path, const char* content) {
        if (util::fileExists(path)) return;
        std::cout << "  ! Fails '" << path << "' nav atrasts. Izveidoju noklusejuma versiju.\n";
        std::ofstream out(path);
        if (out) {
            out << content;
        } else {
            std::cout << "  ! Neizdevas izveidot failu '" << path << "' (nav rakstisanas tiesibu?).\n";
        }
    }

    void loadData() {
        std::cout << "\nIelasu datus no failiem...\n";
        ensureFile(ITEMS_FILE, defaults::ITEMS);
        ensureFile(CLIENTS_FILE, defaults::CLIENTS);

        if (!wardrobe_.load(ITEMS_FILE)) std::cout << "  ! Neizdevas atvert '" << ITEMS_FILE << "'.\n";
        if (!clients_.load(CLIENTS_FILE)) std::cout << "  ! Neizdevas atvert '" << CLIENTS_FILE << "'.\n";
        scores_.load(SCORES_FILE);

        printWarnings(ITEMS_FILE, wardrobe_.warnings());
        printWarnings(CLIENTS_FILE, clients_.warnings());
        printWarnings(SCORES_FILE, scores_.warnings());

        std::cout << "  Terpu: " << wardrobe_.size() << ", klientu: " << clients_.size() << "\n";
    }

    // Vai ir pietiekami datu, lai spele butu speleta
    bool readyToPlay() const {
        if (clients_.size() == 0) {
            std::cout << "\n  Nav neviena derigas klientes - labo clients.txt un izvelies 'Parlasit datus'.\n";
            return false;
        }
        for (const char* cat : {"apgerbs", "apavi", "aksesuars"}) {
            if (wardrobe_.byCategory(cat).empty()) {
                std::cout << "\n  Katalogaa nav neviena elementa kategorija '" << cat
                          << "' - labo items.txt un izvelies 'Parlasit datus'.\n";
                return false;
            }
        }
        return true;
    }

    // ---- izvade ----
    static std::string starsText(int n) { return std::string(n, '*') + std::string(5 - n, '.'); }

    void showWardrobe() const {
        std::cout << "\n  *** TERPU KATALOGS ***\n";
        for (const char* cat : {"apgerbs", "apavi", "aksesuars"}) {
            std::cout << "\n  [" << cat << "]\n";
            for (const Item* it : wardrobe_.byCategory(cat)) {
                std::cout << "    " << it->name() << "  (" << it->style() << ", " << it->price()
                          << " EUR, spozums " << it->sparkle() << "/10)\n";
            }
        }
    }

    // Izvelas vienu elementu no kategorijas
    const Item* pickItem(const std::string& category, const std::string& title) const {
        auto list = wardrobe_.byCategory(category);
        std::cout << "\n  --- Izvelies: " << title << " ---\n";
        for (std::size_t i = 0; i < list.size(); ++i) {
            std::cout << "  " << i + 1 << ") " << list[i]->name() << "  [" << list[i]->style() << "]  "
                      << list[i]->price() << " EUR  spozums " << list[i]->sparkle() << "/10\n";
        }
        int n = askInt("  > ", 1, static_cast<int>(list.size()));
        return list[static_cast<std::size_t>(n - 1)];
    }

    // Novertejums: atgriez zvaigznes 0..5
    static int evaluate(const Client& c, const std::vector<const Item*>& outfit, int& total, bool& over) {
        int points = 0;
        total = 0;
        for (const Item* it : outfit) {
            total += it->price();
            if (it->style() == c.style())
                points += 3;
            else if (it->style() == "universals")
                points += 1;
            points += it->sparkle() / 5;  // 0..2
        }
        over = total > c.budget();
        if (over) points -= 4;
        int stars = (points * 5 + 7) / 15;  // max 15 punkti = 5 zvaigznes
        return std::max(0, std::min(5, stars));
    }

    static const char* comment(int stars) {
        switch (stars) {
            case 5: return "Perfekti! Klients ir sajuusmaa!";
            case 4: return "Loti skaisti, gandriz ideali!";
            case 3: return "Jauki, bet var vel labak.";
            case 2: return "Nu... ta nebija labaka izvele.";
            case 1: return "Hmm, stils gandriz netrapija.";
            default: return "Ak vai... klients aiziet bez pirkuma.";
        }
    }

    void playRound(const Client& c, int roundNo, Player& player) {
        std::cout << "\n==============================================\n";
        std::cout << " " << roundNo << ". klients: " << c.name() << "\n";
        std::cout << " Gadijums: " << c.occasion() << "\n";
        std::cout << " Velamais stils: " << c.style() << "\n";
        std::cout << " Budzets: " << c.budget() << " EUR\n";
        std::cout << "==============================================\n";

        std::vector<const Item*> outfit;
        outfit.push_back(pickItem("apgerbs", "APGERBS"));
        outfit.push_back(pickItem("apavi", "APAVI"));
        outfit.push_back(pickItem("aksesuars", "AKSESUARS"));

        int total = 0;
        bool over = false;
        int stars = evaluate(c, outfit, total, over);

        std::cout << "\n  Tavs terps: " << outfit[0]->name() << " + " << outfit[1]->name() << " + "
                  << outfit[2]->name() << "\n";
        std::cout << "  Cena: " << total << " EUR (budzets " << c.budget() << " EUR)";
        if (over) std::cout << "  <-- parsniegts budzets!";
        std::cout << "\n  Vertejums: " << starsText(stars) << "  " << comment(stars) << "\n";

        int tip = 0;
        if (stars >= 3) {
            tip = stars * 5;
            if (!over) tip += (c.budget() - total) / 2;
        }
        if (tip > 0) std::cout << "  Dzeramnauda: +" << tip << " monetas\n";
        player.addResult(stars, tip);
    }

    void playGame() {
        if (!readyToPlay()) return;

        std::string name = askLine("\nKa tevi sauc, stiliste? ");
        Player player(name);

        std::vector<std::size_t> order(clients_.size());
        for (std::size_t i = 0; i < order.size(); ++i) order[i] = i;
        std::shuffle(order.begin(), order.end(), rng_);
        int rounds = std::min<int>(ROUNDS, static_cast<int>(order.size()));

        for (int r = 0; r < rounds; ++r) {
            playRound(clients_.at(order[static_cast<std::size_t>(r)]), r + 1, player);
        }

        std::cout << "\n==============================================\n";
        std::cout << " SPELE BEIGTA, " << player.name() << "!\n";
        std::cout << " Zvaigznes: " << player.stars() << " / " << rounds * 5 << "\n";
        std::cout << " Monetas:   " << player.coins() << "\n";
        std::cout << "==============================================\n";

        scores_.add(player);
        if (!scores_.save(SCORES_FILE))
            std::cout << "  ! Neizdevas saglabat rezultatu failaa '" << SCORES_FILE << "'.\n";
        scores_.print();
    }

public:
    Game() : rng_(std::random_device{}()) {}

    void run() {
        std::cout << "\n  ~*~ STILA STUDIJA ~*~\n";
        std::cout << "  Esi stiliste un saposi perfektu terpu katrai klientei!\n";
        loadData();

        while (true) {
            std::cout << "\n----------- IZVELNE -----------\n"
                      << " 1) Sakt jaunu speli\n"
                      << " 2) Skatit terpu katalogu\n"
                      << " 3) Rekordu tabula\n"
                      << " 4) Parlasit datus no failiem\n"
                      << " 0) Iziet\n";
            int choice = askInt("> ", 0, 4);
            switch (choice) {
                case 1: playGame(); break;
                case 2: showWardrobe(); break;
                case 3: scores_.print(); break;
                case 4: loadData(); break;
                case 0: std::cout << "\nLidz nakamajai reizei! <3\n"; return;
            }
        }
    }
};

int main() {
    try {
        Game game;
        game.run();
    } catch (const InputClosed&) {
        std::cout << "\nIevade aizvērta, beidzu darbu.\n";
    }
    return 0;
}

