🕵️‍♂️ LOCKER HEIST

An Object-Oriented Detective Mystery & Word-Deduction Engine in C++

Search a 7-room cottage, interrogate suspects, protect your credibility, and piece together hidden letter clues on a Scrabble-style deduction board to unmask the culprit.

📖 About The Project

Locker Heist is a console-based detective strategy game built entirely in C++ without relying on high-level STL containers (such as std::vector or std::sstream). Every data structure, file parser, and memory lifecycle is engineered from scratch to showcase real-world Object-Oriented Programming (OOP) principles.

🎯 Core Gameplay Loop
Explore the Cottage: Search 7 distinct rooms to uncover hidden letter clues for Word 1 (7 letters).

Interrogate Characters: Interview the victim and suspects to unlock letter clues for Word 2 (8 letters).

Protect Your Credibility: Start with 100 Credibility. Wrong moves (-5) and false word guesses (-10) lower your standing—drop below 80, and witnesses refuse to talk!

Deduce & Accuse: Place collected letters onto the 2-row Scrabble board, deduce both secret words, and accuse the culprit to record your score on the persistent leaderboard.

      Software Architecture & OOP Design

                        ┌──────────────────────┐
                        │     GameEngine       │  ◄── Singleton Pattern
                        │    (Controller)      │
                        └──────────┬───────────┘
                                   │
          ┌────────────────────────┼────────────────────────┐
          ▼                        ▼                        ▼
┌───────────────────┐    ┌───────────────────┐    ┌───────────────────┐
│     Character     │    │      Cottage      │    │     Scrabble      │
│  (Abstract Base)  │    │  (7 Room Cache)   │    │  (2-Row Board)    │
└─────────┬─────────┘    └─────────┬─────────┘    └─────────┬─────────┘
          │                        │                        │
   ┌──────┼──────┐                 ▼                        ▼
   ▼      ▼      ▼        ┌─────────────────┐      ┌─────────────────┐
Victim Detective Suspect  │ DynamicArray<T> │      │ DynamicArray<T> │
                 │        │   (Location)    │      │     (Tile)      │
                 ▼        └─────────────────┘      └─────────────────┘
      ┌──────────┴──────────┐
      ▼                     ▼
  Partner, PA,         Guard, Servant,
     Cook                   Child





     Key Technical HighlightsOOP PrincipleImplementation in Locker HeistAbstractionCharacter defines pure virtual interfaces (virtual void display() const = 0) and a virtual ~Character() destructor for safe polymorphic cleanup.InheritanceHierarchical (Character $\rightarrow$ Victim, Detective, Suspect), Multilevel (Character $\rightarrow$ Suspect $\rightarrow$ Cook / Partner / PA / Guard / Servant / Child), and Single (std::exception $\rightarrow$ GameException).PolymorphismGameEngine manages all suspects uniformly through DynamicArray<Suspect*> base pointers, dispatching role-specific behavior at runtime.Design PatternsSingleton Pattern on GameEngine (private constructor, deleted copy operations, static getInstance()) ensures a single centralized game state.Custom TemplatesDynamicArray<T> replaces std::vector with manual heap allocation (new[] / delete[]), automatic capacity doubling (resize()), and bounds checking.Memory SafetyDetective implements the Rule of Three (Destructor, Deep-Copy Constructor, Copy Assignment with self-assignment guard) for its TileRack* pointer.RelationshipsComposition (Detective $\rightarrow$ TileRack, Cottage $\rightarrow$ Location), Aggregation (GameEngine $\rightarrow$ Suspect*), and Association (Scrabble::place(const Clue&)).


     📁 Repository Structure

Locker-Heist/
├── 📄 heist.h              # Class hierarchy, DynamicArray<T> template & structs
├── 📄 heist.cpp            # Core logic, custom file parsers & game loop
├── 📄 main.cpp             # Program entry point & RNG initialization
├── 🗂️ Characters.txt       # Suspect/Victim profiles, Word 2 indices & clues
├── 🗂️ locations.txt        # 7 Cottage rooms, Word 1 indices & profile letters
├── 🗂️ clue.txt             # 7 culprit scenarios with target Word 1 & Word 2
├── 🗂️ rules.txt            # In-game rules and instructions
├── 🗂️ about.txt            # Storyline and game background
├── 🗂️ scoreBoard.txt       # Persistent high-score storage
└── 📘 README.md            # Project documentation


🚀 Getting Started

Prerequisites

A C++ compiler supporting C++11 or later (g++, MinGW, Clang, or MSVC).

Windows OS is recommended for native console styling (system("cls") and system("color")).

Build & Run

Clone the repository:

git clone https://github.com/your-username/Locker-Heist.git
cd Locker-Heist


Compile the source files:

g++ main.cpp heist.cpp -o LockerHeist


Run the executable (ensure all .txt files are in the same directory):

./LockerHeist



🔮 Future Enhancements

Save & Resume System: Serialize mid-game state (searched rooms, board tiles, credibility) to allow resuming sessions.

Procedural Scenario Engine: Dynamically generate puzzle combinations beyond the 7 pre-configured profiles.

Graphical Interface: Migrate from console I/O to SFML or Qt with interactive room navigation and drag-and-drop tiles.



👥 Authors & ContributionsContributorRole & Responsibilities
  Maimoona     
  System Architecture, Character Hierarchy, DynamicArray<T> Template, Cottage & Scrabble Boards, GameEngine Singleton & File Parsing (loadData)
  Rida
  Suspect Derived Roles, TileRack, GameFileManager, LeaderScoreBoard, Console UI & Core Gameplay Mechanics.
