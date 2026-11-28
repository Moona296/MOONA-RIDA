#include "heist.h"
using namespace std;

// Phase 3 Test: Overloaded stream and rack + operators
int main() {
    try {
        switchSection("color 0A");
        TileRack rack1, rack2;
        rack1.add(Tile('P', true));
        rack1.add(Tile('H', true));
        rack2.add(Tile('P', true));
        rack2.add(Tile('Y', true));

        TileRack combined = rack1 + rack2;
        cout << "Combined Clue Racks: ";
        combined.display();
        cout << endl;

        Scrabble board;
        board.place(Clue('P', 1, Word1));
        cout << board << endl;
    }
    catch (const GameException& error) {
        cout << error.getMessage() << endl;
    }
    system("pause");
    return 0;
}