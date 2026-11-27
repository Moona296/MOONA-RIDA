#include "heist.h"
using namespace std;

// Phase 2 Test: Cottage, Scrabble, and TileRack functionality
int main() {
    switchSection("color 0B");
    Cottage cottage;
    Scrabble board;
    Detective player("Agent_Halim", 100);

    cout << "--- COTTAGE LOCATIONS ---\n";
    cottage.display();

    board.place(Clue('A', 1, Word1));
    player.collectTile(Tile('A', true));

    cout << "\n--- SCRABBLE BOARD & RACK ---\n";
    board.display();
    cout << "Rack: ";
    player.getRack().display();
    cout << endl;

    system("pause");
    return 0;
}