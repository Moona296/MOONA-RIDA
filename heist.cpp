// Complete UI and Gameplay Loop
void GameEngine::run() {
    // 1. Title Screen
    switchSection("color 0D"); // Pink text on black background for Title
    cout << "\n====================================================\n";
    cout << "             THE LOCKER HEIST\n";
    cout << "       A Detective Game Based on OOP\n";
    cout << "====================================================\n\n";
    system("pause");

    // 2. Clear Screen & Show About
    switchSection("color 0E"); // Yellow text on black background for About
    try { GameFileManager::displayFile("about.txt"); }
    catch (const GameException& error) { cout << error.getMessage() << endl; }
    cout << endl;
    system("pause");

    // 3. Clear Screen & Show Main Menu
    switchSection("color 0D"); // Back to Pink text for Main Menu
    while (state != Exit) {
        cout << "\n--------------- MAIN MENU ---------------\n";
        cout << "[1] New Game\n[2] View Leader/Score Board\n[3] About\n[4] Rules\n[5] Exit\n";
        int choice = readChoice("Choice: ", 1, 5);
        try {
            switch (choice) {
            case NewGame:
                playGame();
                switchSection("color 0D");
                break;
            case ViewLeaderScoreBoard:
                switchSection("color 0B");
                cout << "\n------------ LEADER / SCORE BOARD ------------\n";
                scoreboard->displayScores();
                system("pause");
                switchSection("color 0D");
                break;
            case About:
                switchSection("color 0E");
                GameFileManager::displayFile("about.txt");
                system("pause");
                switchSection("color 0D");
                break;
            case Rules: {
                switchSection("color 0A");
                int t, c, w, ww;
                GameFileManager::readRules(t, c, w, ww);
                cout << "\n------------------- RULES --------------------\n";
                cout << "Maximum turns: " << t << "\nStarting credibility: " << c
                    << "\nWrong step penalty: -" << w << "\nWrong word penalty: -" << ww
                    << "\nWin: Accuse the correct culprit\nLose: Credibility reaches zero or turns are exhausted\n\n";
                system("pause");
                switchSection("color 0D");
                break;
            }
            case ExitGame:
                state = Exit;
                cout << "Thank you for playing.\n";
                break;
            }
        }
        catch (const GameException& error) {
            cout << error.getMessage() << endl;
            system("pause");
            switchSection("color 0D");
        }
    }
}

void GameEngine::advanceTurn() {
    if (state != Playing) return;
    detective->setTurns(detective->getTurns() + 1);
    if (detective->getCredibility() <= 0 || detective->getTurns() >= maxturns) endGame(false);
}

void GameEngine::playGame() {
    clearGameObjects();
    try { if (!loadData()) return; }
    catch (const GameException& error) {
        cout << error.getMessage() << endl;
        system("pause");
        return;
    }

    switchSection("color 0B");
    string name;
    while (true) {
        cout << "Enter detective name (no spaces; use _ or . instead): ";
        cin >> name;
        bool valid = !name.empty();
        for (size_t i = 0; i < name.size(); ++i) {
            if (name[i] == ' ' || name[i] == '\t' || name[i] == '\n' || name[i] == '\r') valid = false;
        }
        if (valid) break;
        cout << "Name cannot be empty or contain spaces.\n";
    }
    detective = new Detective(name, startingcredibility);
    scrabble = new Scrabble();
    scrabble->setTargetWords(word1, word2);
    locationrack = new TileRack();
    personrack = new TileRack();
    word1solved = false;
    word2solved = false;
    resultsaved = false;
    state = Playing;

    switchSection("color 0B");
    cout << "\nA culprit has been secretly selected. Your investigation begins!\n";
    while (state == Playing) {
        cout << "\n---------------------------------------------\n";
        detective->display();
        cout << "Location Rack: "; locationrack->display();
        cout << "\nPerson Rack: "; personrack->display();
        cout << "\nDetective Rack: "; detective->getRack().display();
        cout << "\n" << *scrabble << endl;
        cout << "\n--------------- GAME MENU ------------------\n";
        cout << "[1] Visit a Location\n[2] Interview a Person\n[3] View Scrabble Board (free)\n";
        cout << "[4] Form a Word\n[5] Accuse a Suspect\n[6] Quit\n";
        int choice = readChoice("Choice: ", 1, 6);
        if (choice == 3) {
            switchSection("color 0D");
            cout << "\n-------------- SCRABBLE BOARD --------------\n";
            scrabble->display();
            system("pause");
            switchSection("color 0B");
            continue;
        }
        if (choice == 6) {
            endGame(false);
            break;
        }
        try {
            if (choice == 1) visitLocation();
            else if (choice == 2) interviewPerson();
            else if (choice == 4) formWord();
            else if (choice == 5) accuse();
        }
        catch (const GameException& error) {
            cout << error.getMessage() << endl;
            detective->changeCredibility(-wrongturn);
            system("pause");
        }
        if (state == Playing) {
            advanceTurn();
            if (state == Playing) {
                system("pause");
                switchSection("color 0B");
            }
        }
    }
}

void GameEngine::visitLocation() {
    switchSection("color 0E");
    cout << "\n--------------- LOCATIONS ------------------\n";
    cottage->display();
    int selected = readChoice("Select location (1-7): ", 1, 7);
    Location& loc = cottage->getLocation(selected - 1);
    if (loc.locsearchflag) {
        cout << "This location has already been searched.\n";
        if (!askYesNo("Would you like to view its clue again?")) return;
        cout << "Previously collected clue: " << loc.letterclueloc << " at position " << loc.boardposloc << endl;
        return;
    }
    if (!askYesNo("Search " + loc.locname + "?")) return;
    loc.locsearchflag = true;
    Clue clue(loc.letterclueloc, loc.boardposloc, Word1);
    scrabble->place(clue);
    locationrack->add(Tile(clue.clueletter, true));
    detective->collectTile(Tile(clue.clueletter, true));
    cout << "Letter " << clue.clueletter << " collected at position " << clue.clueposition << " of Word 1.\n";
}

void GameEngine::interviewPerson() {
    switchSection("color 0A");
    cout << "\n------------- INTERVIEW MENU --------------\n";
    cout << "1. " << victim->getName() << " (Victim) - " << (victim->hasInterviewed() ? "Interviewed" : "NOT Interviewed") << endl;
    for (int i = 0; i < suspects.size(); ++i)
        cout << i + 2 << ". " << suspects[i]->getName() << " (" << suspects[i]->getRole() << ") - "
        << (suspects[i]->hasInterviewed() ? "Interviewed" : "NOT Interviewed") << endl;
    int selected = readChoice("Select person (1-8): ", 1, 8);
    if (selected == 1) {
        if (victim->hasInterviewed()) {
            cout << "Victim has already been interviewed.\n";
            if (!askYesNo("View the clue again?")) return;
            Clue clue = victim->getClue();
            cout << clue.clueletter << " at position " << clue.clueposition << endl;
            return;
        }
        if (!victim->canInterview(detective->getCredibility())) {
            cout << "Victim can only be interviewed at credibility 80 or above.\n";
            detective->changeCredibility(-wrongturn);
            return;
        }
        if (!askYesNo("Interview the victim?")) return;
        Clue clue = victim->getClue();
        scrabble->place(clue);
        personrack->add(Tile(clue.clueletter, true));
        detective->collectTile(Tile(clue.clueletter, true));
        victim->setInterviewed(true);
        cout << "Victim clue: " << clue.clueletter << " at position " << clue.clueposition << endl;
        return;
    }
    Suspect* person = suspects[selected - 2];
    if (person->hasInterviewed()) {
        cout << "This person has already been interviewed.\n";
        if (!askYesNo("View the clue again?")) return;
        Clue clue = person->getClue();
        cout << clue.clueletter << " at position " << clue.clueposition << endl;
        return;
    }
    if (!person->canInterview(detective->getCredibility())) {
        cout << "Your credibility is too low to interview this person.\n";
        detective->changeCredibility(-wrongturn);
        return;
    }
    if (!askYesNo("Interview " + person->getName() + "?")) return;
    Clue clue = person->getClue();
    scrabble->place(clue);
    personrack->add(Tile(clue.clueletter, true));
    detective->collectTile(Tile(clue.clueletter, true));
    person->setInterviewed(true);
    cout << "Letter " << clue.clueletter << " collected at position " << clue.clueposition << " of Word 2.\n";
}

void GameEngine::formWord() {
    switchSection("color 09");
    cout << "\n--------------- FORM A WORD ---------------\n";
    bool available = false;
    for (int row = 0; row < 2; ++row) {
        WordRow current = (row == 0) ? Word1 : Word2;
        bool solved = (row == 0) ? word1solved : word2solved;
        if (solved) continue;
        if (!scrabble->isFull(current)) continue;
        available = true;
        string formed = scrabble->getWord(current);
        cout << "Completed letters: " << formed << endl;
        string target = scrabble->getTargetWord(current);
        for (size_t i = 0; i < target.size(); ++i) target[i] = toUpperChar(target[i]);
        while (true) {
            cout << "Enter the word: ";
            string entered;
            cin >> entered;
            for (size_t i = 0; i < entered.size(); ++i) entered[i] = toUpperChar(entered[i]);
            Clue left(formed.empty() ? ' ' : formed[0], 1, current);
            Clue right(target.empty() ? ' ' : target[0], 1, current);
            if (entered == target && left == right) {
                if (row == 0) word1solved = true;
                else word2solved = true;
                cout << "Correct! Word " << (row + 1) << " solved.\n";
                break;
            }
            detective->changeCredibility(-wrongword);
            cout << "Wrong word! Credibility reduced by " << wrongword << ".\n";
            if (detective->getCredibility() <= 0) {
                endGame(false);
                return;
            }
        }
        break;
    }
    if (!available) cout << "No unsolved row is complete yet. Collect all its letters first.\n";
    if (word1solved && word2solved) {
        TileRack combined = (*locationrack) + (*personrack);
        cout << "\nBoth words solved: " << word1 << " + " << word2
            << " identify the culprit role: " << culpritrole << ".\n";
        cout << "Combined clue racks: ";
        combined.display();
        cout << "\nThe identified culprit is: " << culpritname << ".\n";
    }
}

void GameEngine::accuse() {
    switchSection("color 0C");
    if (!word1solved || !word2solved) {
        cout << "You must form both words before accusing a suspect.\n";
        detective->changeCredibility(-wrongturn);
        return;
    }
    cout << "\n--------------- SUSPECTS ------------------\n";
    for (int i = 0; i < suspects.size(); ++i)
        cout << i + 1 << ". " << suspects[i]->getName() << " (" << suspects[i]->getRole() << ")\n";
    int selected = readChoice("Accuse suspect (1-7): ", 1, suspects.size());
    if (suspects[selected - 1]->getIsCulprit()) {
        cout << suspects[selected - 1]->getName() << " is the culprit!\n";
        endGame(true);
    }
    else {
        cout << "Incorrect accusation. Credibility -" << wrongturn << ".\n";
        detective->changeCredibility(-wrongturn);
    }
}

void GameEngine::endGame(bool won) {
    if (state != Playing || resultsaved) return;
    state = won ? Won : Lost;
    resultsaved = true;
    switchSection(won ? "color 0A" : "color 0C");
    cout << "\n====================================================\n";
    cout << (won ? "                 YOU WIN!" : "                 YOU LOSE") << "\n";
    cout << "Detective: " << detective->getName() << "\nFinal credibility: " << detective->getCredibility()
        << "\nTurns used: " << detective->getTurns() << "\nTurns left: " << maxturns - detective->getTurns()
        << "\nCulprit: " << culpritname << " (" << culpritrole << ")\n";
    cout << "====================================================\n";
    string date = "29-11-26";
    try {
        scoreboard->addScore(detective->getName(), won ? "WIN" : "LOSE", detective->getCredibility(),
            maxturns - detective->getTurns(), culpritrole, date);
    }
    catch (const GameException& error) { cout << error.getMessage() << endl; }
    cout << "\nReturning to Main Menu...\n";
    system("pause");
}