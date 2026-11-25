#include "heist.h"
using namespace std;

// Driver file to test Phase 1 foundation modules and main menu flow
int main() {
    switchSection("color 0D");
    cout << "\n====================================================\n";
    cout << "             THE LOCKER HEIST\n";
    cout << "       A Detective Game Based on OOP\n";
    cout << "====================================================\n\n";
    system("pause");

    GameState state = Menu;
    while (state != Exit) {
        switchSection("color 0D");
        cout << "\n--------------- MAIN MENU ---------------\n";
        cout << "[1] New Game (Preview Characters)\n";
        cout << "[2] View Leader/Score Board\n";
        cout << "[3] About\n";
        cout << "[4] Rules\n";
        cout << "[5] Exit\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == NewGame) {
            switchSection("color 0B");
            Detective player("Agent_Halim", 100);
            Victim victim("Mr.Leonardo", "French", 'S', 1);
            PA pa("Mr.Jad", "Egyptian", 'I', 8);
            Cook cook("Mr.Enzo", "Italian", 'P', 2);

            cout << "\n--- PHASE 1 CHARACTER HIERARCHY PREVIEW ---\n";
            player.display();
            victim.display();
            pa.display();
            cook.display();
            cout << endl;
            system("pause");
        }
        else if (choice == ViewLeaderScoreBoard || choice == About || choice == Rules) {
            switchSection("color 0E");
            cout << "\nModule 6 (File I/O) will be integrated in Phase 2.\n\n";
            system("pause");
        }
        else if (choice == ExitGame) {
            state = Exit;
            cout << "Exiting game...\n";
        }
        else {
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    return 0;
}