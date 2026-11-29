#include "heist.h"
using namespace std;

// Final Main Entry Point for The Locker Heist
int main() {
    try {
        switchSection("color 0D");
        GameEngine::getInstance()->run();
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