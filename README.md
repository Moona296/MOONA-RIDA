🕵️‍♂️ Locker Heist — Object-Oriented Mystery & Word-Deduction Game (C++)

Locker Heist is a console-based detective mystery and word-puzzle game built in C++ using core Object-Oriented Programming (OOP) principles. Step into the shoes of a detective, explore a 7-room cottage, interview suspects while managing your credibility, collect hidden letter clues on a Scrabble-style board, and unmask the culprit before your chances run out!

🎮 Game Overview

A high-profile heist has occurred inside a private cottage. As the lead detective, your mission is to uncover the culprit among 7 possible suspects (Partner, PA, Cook, Guard, Servant, Child, and Victim clues).

Explore the Cottage: Search 7 distinct rooms to uncover hidden clues for Word 1 (7 letters).

Interrogate Suspects: Interview characters to unlock clues for Word 2 (8 letters).

Manage Credibility: Start with 100 credibility. Making wrong turns (-5) or incorrect word guesses (-10) lowers your credibility—if it drops below 80, suspects refuse to cooperate!

Deduce & Accuse: Piece together both secret words on the Scrabble board to identify the true culprit and claim a spot on the leaderboard.

🏗️ OOP Architecture & Design Concepts

This project was engineered from scratch without STL containers like std::vector to demonstrate low-level memory management and clean OOP design:

1. Inheritance & Polymorphism

Abstract Base Class (Character): Defines the core interface (virtual void display() const = 0, getClue(), virtual ~Character()).

Hierarchical Inheritance: Victim, Detective, and Suspect inherit publicly from Character.

Multilevel Inheritance: Partner, PA, Cook, Guard, Servant, and Child inherit from Suspect (Character -> Suspect -> Role).

Exception Inheritance: GameException inherits from std::exception for structured runtime error handling.

2. Design Patterns & Templates

Singleton Pattern (GameEngine): Uses a private constructor, deleted copy semantics, and a static getInstance() method to guarantee a single centralized game controller.

Custom Generic Template (DynamicArray<T>): A dynamic heap-allocated array (new[] / delete[]) with automatic capacity doubling (resize()), bounds checking, and deep-copy support.

3. Class Relationships

Composition (Strong Ownership):

Detective owns a dynamically allocated TileRack* (implements the Rule of Three: Destructor, Copy Constructor, and Copy Assignment Operator with self-assignment protection).

Cottage owns 7 Location objects; Scrabble owns Tile rows (Word1 & Word2).

Aggregation (Weak Ownership):

GameEngine maintains a DynamicArray<Suspect*> storing polymorphic pointers to externally instantiated suspect objects.

Association (Temporary Interaction):

Scrabble::place(const Clue&) temporarily reads Clue structs passed by const reference without owning them.

4. File I/O & Dynamic Scenario Loading

Dynamically parses Characters.txt, locations.txt, and clue.txt using custom delimiter parsing (|).

Randomly selects 1 of 7 culprit profiles per session (srand(time(0))) and safely cleans up prior game state via clearGameObjects() to prevent memory leaks.

📂 Project Structure

Locker-Heist/
├── heist.h              # Class declarations, templates, structs, and OOP hierarchy
├── heist.cpp            # Member function definitions, file parsing, and game loop
├── main.cpp             # Entry point & RNG seeding
├── Characters.txt       # Character names, roles, Word 2 positions & profile letters
├── locations.txt        # Cottage room names, Word 1 positions & profile letters
├── clue.txt             # 7 culprit profiles with target Word 1 & Word 2 solutions
├── rules.txt            # In-game rules & instructions
├── about.txt            # Story background & credits
├── scoreBoard.txt       # Persistent high-score leaderboard
└── README.md            # Project documentation


⚙️ How to Compile & Run

Prerequisites

A C++ compiler supporting C++11 or higher (g++, MinGW, MSVC, or Clang).

Windows OS recommended (uses system("cls") and system("color") for console styling).

Compilation (Using g++)

g++ main.cpp heist.cpp -o LockerHeist
./LockerHeist


Important: Make sure all .txt data files (Characters.txt, locations.txt, clue.txt, rules.txt, about.txt, scoreBoard.txt) are located in the same working directory as the compiled executable.

🚀 Future Improvements

Save & Resume State: Serialize active game progress (searched rooms, board tiles, credibility) so players can resume interrupted sessions.

Procedural Puzzle Generation: Expand beyond 7 static profiles by dynamically generating culprit word combinations.

Graphical User Interface (GUI): Port the console interface to SFML or Qt for interactive room exploration and drag-and-drop Scrabble tiles.

👥 Contributors

Maimoona — Core OOP Architecture, Character Hierarchy, DynamicArray<T> Template, Cottage & Scrabble Boards, GameEngine Singleton & Dynamic File Loading (loadData).

Rida — Suspect Subclasses, TileRack, GameFileManager, LeaderScoreBoard, Console UI & Gameplay Mechanics.
