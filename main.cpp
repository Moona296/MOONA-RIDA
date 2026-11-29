#include "heist.h"
using namespace std;

// Phase 3 Test: Custom GameException handling in main()
int main() {
    try {
        switchSection("color 0D");
        cout << "\n====================================================\n";
        cout << "             THE LOCKER HEIST\n";
        cout << "       A Detective Game Based on OOP\n";
        cout << "====================================================\n\n";
        system("pause");

        switchSection("color 0E");
        GameFileManager::displayFile("about.txt");
        cout << endl;
        system("pause");

        switchSection("color 0B");
        Scrabble board;
        board.place(Clue('P', 1, Word1));
        board.display();
        // Testing duplicate slot exception
        board.place(Clue('P', 1, Word1));
    }
    catch (const GameException& error) {
        cout << error.getMessage() << endl;
    }
    catch (...) {
        cout << "HEIST ERROR: An unexpected error occurred." << endl;
    }
    system("pause");
    return 0;
}