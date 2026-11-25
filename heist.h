#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// Enumerations for game states, menu options, and Scrabble rows
enum WordRow { Word1, Word2 };
enum GameState { Menu, Playing, Won, Lost, Exit };
enum MenuChoice { NewGame = 1, ViewLeaderScoreBoard, About, Rules, ExitGame };

// Struct utilized to represent a single letter tile on the board
struct Tile {
    char tileletter;
    bool filled;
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
    Location(string name = "", char letter = ' ', int pos = 0,
        WordRow row = Word1, bool searched = false)
        : locname(name), letterclueloc(letter), boardposloc(pos),
        locrow(row), locsearchflag(searched) {}
};

// Class Begin: Abstract Base Class Character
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

// Class Begin: Detective Class (Player) derived from Character
class Detective : public Character {
    int credibility, turns;
public:
    Detective(const string&, int);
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

void switchSection(const char* colorCmd);

#endif#pragma once
