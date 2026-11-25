#include "heist.h"

// Clears console screen and applies black background with given text color
void switchSection(const char* colorCmd) {
    system("cls");
    system(colorCmd);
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

// Victim constructor and interrogation eligibility check
Victim::Victim(const string& n, const string& nat, char letter, int pos)
    : Character(n, "Business Owner", nat), cluerowchar(Word2),
    lettercluechar(letter), boardposchar(pos), interviewed(false) {}

void Victim::display() const {
    cout << charactername << " (" << characterrole << ") - " << nationality << " [Victim]" << endl;
}

bool Victim::canInterview(int credibility) const { return credibility >= 80; }
Clue Victim::getClue() const { return Clue(lettercluechar, boardposchar, cluerowchar); }
bool Victim::hasInterviewed() const { return interviewed; }
void Victim::setInterviewed(bool value) { interviewed = value; }

// Detective constructor and status management
Detective::Detective(const string& n, int c)
    : Character(n, "Detective", "Malay"), credibility(c), turns(0) {}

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

void Suspect::display() const {
    cout << charactername << " (" << characterrole << ") - " << nationality << endl;
}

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