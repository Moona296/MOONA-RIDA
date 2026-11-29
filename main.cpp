#include "heist.h"
using namespace std;

// Phase 4 Test: Singleton GameEngine instance verification
int main() {
    try {
        GameEngine* engine = GameEngine::getInstance();
        if (engine != NULL) {
            cout << "Singleton GameEngine initialized successfully.\n";
        }
    }
    catch (const GameException& error) {
        cout << error.getMessage() << endl;
    }
    system("pause");
    return 0;
}