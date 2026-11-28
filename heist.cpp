#include "heist.h"

// Custom exception constructor prefixing HEIST ERROR
GameException::GameException(const string& msg) {
    message = (msg.find("HEIST ERROR") == 0) ? msg : "HEIST ERROR: " + msg;
}

string GameException::getMessage() const { return message; }

// Clears console screen and applies black background with given text color
void switchSection(const char* colorCmd) {
    system("cls");
    system(colorCmd);
}

// Custom string-to-integer conversion without atoi
int stringToInt(const string& text) {
    int result = 0;
    int sign = 1;
    size_t i = 0;
    while (i < text.size() && (text[i] == ' ' || text[i] == '\t' || text[i] == '\r')) {
        ++i;
    }
    if (i < text.size() && (text[i] == '-' || text[i] == '+')) {
        if (text[i] == '-') sign = -1;
        ++i;
    }
    while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
        result = result * 10 + (text[i] - '0');
        ++i;
    }
    return result * sign;
}

// Custom uppercase conversion without cctype
char toUpperChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return ch - ('a' - 'A');
    }
    return ch;
}

// Initializes base character attributes
Character::Character(const string& n, const string& r, const string& nat)
    : charactername(n), characterrole(r), nationality(nat), isculprit(false) {}

Character::~Character() {}
string Character::getName() const { return charactername; }
string Character::getRole() const { return characterrole; }
string Character::getNationality() const { return nationality; }
bool Character::getIsCulprit() const { return isculprit; }
void Character::setIsCulprit(bool value) { isculprit = value; }

// Overloaded stream operators for Character
ostream& operator<<(ostream& out, const Character& c) {
    out << c.charactername << " (" << c.characterrole << ") - " << c.nationality;
    return out;
}

istream& operator>>(istream& in, Character& c) {
    in >> c.charactername >> c.characterrole >> c.nationality;
    return in;
}

// Victim constructor and interrogation eligibility check
Victim::Victim(const string& n, const string& nat, char letter, int pos)
    : Character(n, "Business Owner", nat), cluerowchar(Word2),
    lettercluechar(letter), boardposchar(pos), interviewed(false) {}

void Victim::display() const { cout << *this << " [Business Owner]" << endl; }
bool Victim::canInterview(int credibility) const { return credibility >= 80; }
Clue Victim::getClue() const { return Clue(lettercluechar, boardposchar, cluerowchar); }
bool Victim::hasInterviewed() const { return interviewed; }
void Victim::setInterviewed(bool value) { interviewed = value; }

// Detective constructor, Rule of Three, and status management
Detective::Detective(const string& n, int c)
    : Character(n, "Detective", "Malay"), credibility(c), turns(0), rack(new TileRack()) {}

Detective::Detective(const Detective& other)
    : Character(other.charactername, other.characterrole, other.nationality),
    credibility(other.credibility), turns(other.turns), rack(new TileRack(*other.rack)) {}

Detective& Detective::operator=(const Detective& other) {
    if (this != &other) {
        charactername = other.charactername;
        characterrole = other.characterrole;
        nationality = other.nationality;
        isculprit = other.isculprit;
        credibility = other.credibility;
        turns = other.turns;
        TileRack* temprack = new TileRack(*other.rack);
        delete rack;
        rack = temprack;
    }
    return *this;
}

Detective::~Detective() { delete rack; }
void Detective::collectTile(const Tile& tile) { rack->add(tile); }
TileRack& Detective::getRack() { return *rack; }

void Detective::display() const {
    cout << charactername << " | Credibility: " << credibility << " | Turns used: " << turns << endl;
}

int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }
void Detective::setTurns(int value) { turns = value; }

void Detective::changeCredibility(int amount) {
    credibility += amount;
    if (credibility < 0) credibility = 0;
}

// Suspect base constructor and clue retrieval
Suspect::Suspect(const string& n, const string& r, const string& nat, char letter, int pos)
    : Character(n, r, nat), cluerowchar(Word2),
    lettercluechar(letter), boardposchar(pos), interviewed(false) {}

void Suspect::display() const { cout << *this << endl; }
Clue Suspect::getClue() const { return Clue(lettercluechar, boardposchar, cluerowchar); }
bool Suspect::hasInterviewed() const { return interviewed; }
void Suspect::setInterviewed(bool value) { interviewed = value; }

// Intermediate virtual inheritance classes
BusinessRelations::BusinessRelations(const string& n, const string& r, const string& nat, char l, int p)
    : Suspect(n, r, nat, l, p) {}

HouseHelp::HouseHelp(const string& n, const string& r, const string& nat, char l, int p)
    : Suspect(n, r, nat, l, p) {}

CloseRelations::CloseRelations(const string& n, const string& r, const string& nat, char l, int p)
    : Suspect(n, r, nat, l, p) {}

// Derived Suspect Roles
Partner::Partner(const string& n, const string& nat, char l, int p)
    : Suspect(n, "Partner", nat, l, p), BusinessRelations(n, "Partner", nat, l, p) {}
void Partner::display() const { Suspect::display(); }
bool Partner::canInterview(int c) const { return c >= 50; }

PA::PA(const string& n, const string& nat, char l, int p)
    : Suspect(n, "PA", nat, l, p),
    BusinessRelations(n, "PA", nat, l, p), CloseRelations(n, "PA", nat, l, p) {}
void PA::display() const { Suspect::display(); }
bool PA::canInterview(int c) const { return c >= 35; }

Cook::Cook(const string& n, const string& nat, char l, int p)
    : Suspect(n, "Cook", nat, l, p), HouseHelp(n, "Cook", nat, l, p) {}
void Cook::display() const { Suspect::display(); }
bool Cook::canInterview(int) const { return true; }

Guard::Guard(const string& n, const string& nat, char l, int p)
    : Suspect(n, "Guard", nat, l, p), HouseHelp(n, "Guard", nat, l, p) {}
void Guard::display() const { Suspect::display(); }
bool Guard::canInterview(int) const { return true; }

Servant::Servant(const string& n, const string& nat, char l, int p)
    : Suspect(n, "Servant", nat, l, p), HouseHelp(n, "Servant", nat, l, p) {}
void Servant::display() const { Suspect::display(); }
bool Servant::canInterview(int) const { return true; }

Child::Child(const string& n, const string& nat, char l, int p)
    : Suspect(n, "Child", nat, l, p), CloseRelations(n, "Child", nat, l, p), age(17), panicked(true) {}
void Child::display() const {
    Suspect::display();
    cout << "Age: " << age << " | Panicked: " << (panicked ? "Yes" : "No") << endl;
}
bool Child::canInterview(int c) const { return c >= 75; }

// TileRack methods and overloaded + operator
void TileRack::add(const Tile& tile) {
    if (tiles.size() >= 16) throw GameException("TileRack is full.");
    tiles.add(tile);
}

Tile TileRack::removeLast() {
    if (tiles.empty()) throw GameException("Cannot remove a tile from an empty rack.");
    Tile result = tiles[tiles.size() - 1];
    DynamicArray<Tile> temp;
    for (int i = 0; i < tiles.size() - 1; ++i) temp.add(tiles[i]);
    tiles = temp;
    return result;
}

int TileRack::size() const { return tiles.size(); }
bool TileRack::empty() const { return tiles.empty(); }

void TileRack::display() const {
    if (tiles.empty()) { cout << "(empty)"; return; }
    for (int i = 0; i < tiles.size(); ++i) cout << tiles[i] << ' ';
}

TileRack TileRack::operator+(const TileRack& other) const {
    TileRack merged;
    for (int i = 0; i < tiles.size(); ++i) merged.add(tiles[i]);
    merged.add(Tile(' ', true));
    for (int j = 0; j < other.tiles.size(); ++j) merged.add(other.tiles[j]);
    return merged;
}

// Cottage methods
Cottage::Cottage() {
    loccache.add(Location("Bedroom 1"));
    loccache.add(Location("Bedroom 2"));
    loccache.add(Location("Study Room"));
    loccache.add(Location("Garden"));
    loccache.add(Location("Kitchen"));
    loccache.add(Location("Dining Room"));
    loccache.add(Location("Living Room"));
}

Cottage::Cottage(const Cottage& other) : loccache(other.loccache) {}
Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) loccache = other.loccache;
    return *this;
}
Cottage::~Cottage() {}
int Cottage::getLocationCount() const { return loccache.size(); }
Location& Cottage::getLocation(int i) { return loccache[i]; }
const Location& Cottage::getLocation(int i) const { return loccache[i]; }
bool Cottage::isSearched(int i) const { return loccache[i].locsearchflag; }
void Cottage::display() const {
    for (int i = 0; i < loccache.size(); ++i) cout << i + 1 << ". " << loccache[i] << endl;
}

// Scrabble board methods
Scrabble::Scrabble() {
    for (int i = 0; i < 7; ++i) wordone.add(Tile());
    for (int j = 0; j < 8; ++j) wordtwo.add(Tile());
}

Scrabble::Scrabble(const Scrabble& other)
    : wordone(other.wordone), wordtwo(other.wordtwo), targetone(other.targetone), targettwo(other.targettwo) {}

Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) {
        wordone = other.wordone;
        wordtwo = other.wordtwo;
        targetone = other.targetone;
        targettwo = other.targettwo;
    }
    return *this;
}

Scrabble::~Scrabble() {}

void Scrabble::setTargetWords(const string& first, const string& second) {
    targetone = first;
    targettwo = second;
}

void Scrabble::clear() {
    wordone.clear();
    wordtwo.clear();
    for (int i = 0; i < 7; ++i) wordone.add(Tile());
    for (int j = 0; j < 8; ++j) wordtwo.add(Tile());
}

void Scrabble::place(const Clue& clue) {
    if (clue.clueposition < 1) throw GameException("Clue position must be between 1 and the row size.");
    DynamicArray<Tile>& row = (clue.cluerow == Word1) ? wordone : wordtwo;
    if (clue.clueposition > row.size()) throw GameException("Clue position is outside the Scrabble row.");
    Tile& slot = row[clue.clueposition - 1];
    if (slot.filled) throw GameException("This Scrabble position is already filled.");
    slot = Tile(clue.clueletter, true);
}

bool Scrabble::isFull(WordRow row) const {
    const DynamicArray<Tile>& cells = (row == Word1) ? wordone : wordtwo;
    for (int i = 0; i < cells.size(); ++i) if (!cells[i].filled) return false;
    return true;
}

string Scrabble::getWord(WordRow row) const {
    if (!isFull(row)) throw GameException("Word row is not complete yet.");
    const DynamicArray<Tile>& cells = (row == Word1) ? wordone : wordtwo;
    string result;
    for (int i = 0; i < cells.size(); ++i) result += cells[i].tileletter;
    return result;
}

string Scrabble::getTargetWord(WordRow row) const {
    return (row == Word1) ? targetone : targettwo;
}

void Scrabble::display() const { cout << *this << endl; }

// Overloaded stream and comparison operators
ostream& operator<<(ostream& out, const Tile& tile) {
    out << (tile.filled ? tile.tileletter : '_');
    return out;
}

istream& operator>>(istream& in, Tile& tile) {
    in >> tile.tileletter;
    if (in) tile.filled = true;
    return in;
}

ostream& operator<<(ostream& out, const Location& loc) {
    out << loc.locname << " - " << (loc.locsearchflag ? "Searched" : "NOT Searched");
    return out;
}

istream& operator>>(istream& in, Location& loc) {
    getline(in, loc.locname);
    return in;
}

ostream& operator<<(ostream& out, const Scrabble& board) {
    out << "Word 1: ";
    for (int i = 0; i < board.wordone.size(); ++i) out << '[' << board.wordone[i] << "] ";
    out << "\nWord 2: ";
    for (int j = 0; j < board.wordtwo.size(); ++j) out << '[' << board.wordtwo[j] << "] ";
    return out;
}

istream& operator>>(istream& in, Scrabble& board) {
    for (int i = 0; i < board.wordone.size(); ++i) in >> board.wordone[i];
    for (int j = 0; j < board.wordtwo.size(); ++j) in >> board.wordtwo[j];
    return in;
}

bool operator==(const Clue& a, const Clue& b) { return a.clueletter == b.clueletter; }
bool operator!=(const Clue& a, const Clue& b) { return !(a == b); }

// LeaderScoreBoard file reading and appending methods
LeaderScoreBoard::LeaderScoreBoard(const string& name) : filename(name) {}

void LeaderScoreBoard::displayScores() const {
    ifstream in(filename.c_str());
    if (!in) throw GameException("Scoreboard file not found. Keep leader/scoreBoard.txt beside the program.");
    string line;
    while (getline(in, line)) cout << line << endl;
}

void LeaderScoreBoard::addScore(const string& name, const string& result, int credibility, int turnsleft,
    const string& culprit, const string& date) const {
    ofstream out(filename.c_str(), ios::app);
    if (!out) throw GameException("Cannot append to leader/scoreBoard.txt.");
    out << name << '|' << result << '|' << credibility << '|' << turnsleft << '|' << culprit << '|' << date << endl;
}

// GameFileManager methods for reading about.txt and rules.txt
void GameFileManager::displayFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in) throw GameException(filename + " was not found.");
    string line;
    while (getline(in, line)) cout << line << endl;
}

void GameFileManager::readRules(int& turns, int& credibility, int& wrongstep, int& wrongwordpenalty) {
    turns = 25;
    credibility = 100;
    wrongstep = 5;
    wrongwordpenalty = 10;
    ifstream in("rules.txt");
    if (!in) return;
    string line;
    int found = 0, t = 25, c = 100, w = 5, ww = 10;
    while (getline(in, line)) {
        size_t split = line.find('=');
        if (split == string::npos) continue;
        string key = line.substr(0, split), value = line.substr(split + 1);
        int number = stringToInt(value);
        if (number < 0) number = -number;
        if (key == "Max_Turns") { t = number; ++found; }
        else if (key == "Starting_Credibility") { c = number; ++found; }
        else if (key == "Every_Wrong_Turn") { w = number; ++found; }
        else if (key == "Every_Wrong_Word") { ww = number; ++found; }
    }
    if (found == 4 && t > 0 && c > 0 && w >= 0 && ww >= 0) {
        turns = t;
        credibility = c;
        wrongstep = w;
        wrongwordpenalty = ww;
    }
}