#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

// Class Begin: GameException Class for custom error handling
class GameException {
    string message;
public:
    GameException(const string& msg);
    string getMessage() const;
};

// Enumerations for game states, menu options, and Scrabble rows
enum WordRow { Word1, Word2 };
enum GameState { Menu, Playing, Won, Lost, Exit };
enum MenuChoice { NewGame = 1, ViewLeaderScoreBoard, About, Rules, ExitGame };

// Struct utilized to represent a single letter tile on the board
struct Tile {
    char tileletter;
    bool filled;
    friend ostream& operator<<(ostream&, const Tile&);
    friend istream& operator>>(istream&, Tile&);
    Tile(char letter = ' ', bool state = false)
        : tileletter(letter), filled(state) {}
};

// Struct utilized as a carrier to pass clue letters and positions
struct Clue {
    char clueletter;
    int clueposition;
    WordRow cluerow;
    Clue(char letter = ' ', int position = 0, WordRow row = Word1)
        : clueletter(letter), clueposition(position), cluerow(row) {}
};

// Struct utilized to store cottage location details
struct Location {
    string locname;
    char letterclueloc;
    int boardposloc;
    WordRow locrow;
    bool locsearchflag;
    friend ostream& operator<<(ostream&, const Location&);
    friend istream& operator>>(istream&, Location&);
    Location(string name = "", char letter = ' ', int pos = 0,
        WordRow row = Word1, bool searched = false)
        : locname(name), letterclueloc(letter), boardposloc(pos),
        locrow(row), locsearchflag(searched) {}
};

// Class Begin: Generic Template DynamicArray for DMA management
template <class T>
class DynamicArray {
    T* data;
    int count;
    int capacity;

    void grow() {
        int next = capacity == 0 ? 2 : capacity * 2;
        T* temp = new T[next];
        for (int i = 0; i < count; ++i)
            temp[i] = data[i];
        delete[] data;
        data = temp;
        capacity = next;
    }

public:
    DynamicArray() : data(NULL), count(0), capacity(0) {}

    DynamicArray(const DynamicArray& other)
        : data(NULL), count(other.count), capacity(other.capacity) {
        if (capacity) data = new T[capacity];
        for (int i = 0; i < count; ++i)
            data[i] = other.data[i];
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            T* temp = other.capacity ? new T[other.capacity] : NULL;
            for (int i = 0; i < other.count; ++i)
                temp[i] = other.data[i];
            delete[] data;
            data = temp;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    void add(const T& value) {
        if (count == capacity) grow();
        data[count++] = value;
    }

    void clear() {
        delete[] data;
        data = NULL;
        count = capacity = 0;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    T& operator[](int index) {
        if (index < 0 || index >= count)
            throw GameException("DynamicArray index out of range.");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count)
            throw GameException("DynamicArray index out of range.");
        return data[index];
    }
};

// Class Begin: Abstract Base Class Character with friend operators and friend class
class Character {
protected:
    string charactername, characterrole, nationality;
    bool isculprit;
public:
    Character(const string&, const string&, const string&);
    virtual ~Character();
    virtual void display() const = 0;
    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;
    void setIsCulprit(bool);
    friend ostream& operator<<(ostream&, const Character&);
    friend istream& operator>>(istream&, Character&);
    friend class GameEngine;
};

// Class Begin: Victim Class derived from Character
class Victim : public Character {
    WordRow cluerowchar;
    char lettercluechar;
    int boardposchar;
    bool interviewed;
public:
    Victim(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
    Clue getClue() const;
    bool hasInterviewed() const;
    void setInterviewed(bool);
};

class TileRack;

// Class Begin: Detective Class (Player) derived from Character
class Detective : public Character {
    int credibility, turns;
    TileRack* rack;
public:
    Detective(const string&, int);
    Detective(const Detective&);
    Detective& operator=(const Detective&);
    ~Detective();
    void collectTile(const Tile&);
    TileRack& getRack();
    void display() const;
    int getCredibility() const;
    int getTurns() const;
    void setTurns(int);
    void changeCredibility(int);
};

// Class Begin: Suspect Abstract Class derived from Character
class Suspect : public Character {
protected:
    WordRow cluerowchar;
    char lettercluechar;
    int boardposchar;
    bool interviewed;
public:
    Suspect(const string&, const string&, const string&, char, int);
    virtual bool canInterview(int) const = 0;
    virtual void display() const;
    Clue getClue() const;
    bool hasInterviewed() const;
    void setInterviewed(bool);
};

// Class Begin: Virtual Base Branches to solve Diamond Problem
class BusinessRelations : virtual public Suspect {
public:
    BusinessRelations(const string&, const string&, const string&, char, int);
};

class HouseHelp : virtual public Suspect {
public:
    HouseHelp(const string&, const string&, const string&, char, int);
};

class CloseRelations : virtual public Suspect {
public:
    CloseRelations(const string&, const string&, const string&, char, int);
};

// Class Begin: Concrete Suspect Classes
class Partner : public BusinessRelations {
public:
    Partner(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

class PA : public BusinessRelations, public CloseRelations {
public:
    PA(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

class Cook : public HouseHelp {
public:
    Cook(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

class Guard : public HouseHelp {
public:
    Guard(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

class Servant : public HouseHelp {
public:
    Servant(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

class Child : public CloseRelations {
    int age;
    bool panicked;
public:
    Child(const string&, const string&, char, int);
    void display() const;
    bool canInterview(int) const;
};

// Class Begin: TileRack Class with overloaded + operator
class TileRack {
    DynamicArray<Tile> tiles;
public:
    void add(const Tile&);
    Tile removeLast();
    int size() const;
    bool empty() const;
    void display() const;
    TileRack operator+(const TileRack&) const;
};

// Class Begin: Cottage Class managing 7 locations
class Cottage {
    DynamicArray<Location> loccache;
public:
    Cottage();
    Cottage(const Cottage&);
    Cottage& operator=(const Cottage&);
    ~Cottage();
    int getLocationCount() const;
    Location& getLocation(int);
    const Location& getLocation(int) const;
    bool isSearched(int) const;
    void display() const;
};

// Class Begin: Scrabble Class with friend stream operators
class Scrabble {
    DynamicArray<Tile> wordone, wordtwo;
    string targetone, targettwo;
public:
    Scrabble();
    Scrabble(const Scrabble&);
    Scrabble& operator=(const Scrabble&);
    ~Scrabble();
    void setTargetWords(const string&, const string&);
    void clear();
    void place(const Clue&);
    bool isFull(WordRow) const;
    string getWord(WordRow) const;
    string getTargetWord(WordRow) const;
    void display() const;
    friend ostream& operator<<(ostream&, const Scrabble&);
    friend istream& operator>>(istream&, Scrabble&);
};

// Class Begin: LeaderScoreBoard Class for persistent score tracking
class LeaderScoreBoard {
    string filename;
public:
    LeaderScoreBoard(const string & = "leader/scoreBoard.txt");
    void displayScores() const;
    void addScore(const string&, const string&, int, int,
        const string&, const string&) const;
};

// Class Begin: GameFileManager Class for reading rules and info files
class GameFileManager {
public:
    static void displayFile(const string&);
    static void readRules(int&, int&, int&, int&);
};

// Overloaded comparison and stream operators
bool operator==(const Clue&, const Clue&);
bool operator!=(const Clue&, const Clue&);
ostream& operator<<(ostream&, const Tile&);
istream& operator>>(istream&, Tile&);
ostream& operator<<(ostream&, const Location&);
istream& operator>>(istream&, Location&);
void switchSection(const char* colorCmd);
int stringToInt(const string&);
char toUpperChar(char);

#endif