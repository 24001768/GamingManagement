#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "Player.h"
#include "SinglePlayerGame.h"
#include "MultiplayerGame.h"

class GameManager {
private:
    std::vector<std::unique_ptr<Game>> games;
    std::vector<std::unique_ptr<Player>> players;
    int nextGameId = 100;
    int nextPlayerId = 200;

public:
    void addGame() {
        int type;
        std::string title, genre;

        std::cout << "Choose Game Type (1: Single Player, 2: Multiplayer): ";
        std::cin >> type;
        std::cin.ignore();

        std::cout << "Enter Game Title: ";
        std::getline(std::cin, title);

        std::cout << "Enter Game Genre: ";
        std::getline(std::cin, genre);

        if (type == 1) {
            games.push_back(
                std::make_unique<SinglePlayerGame>(nextGameId++, title, genre)
            );
        } else {
            games.push_back(
                std::make_unique<MultiplayerGame>(nextGameId++, title, genre)
            );
        }

        std::cout << "Game added successfully!\n";
    }

    void registerPlayer() {
        std::string name;
        int level;

        std::cout << "Enter Player Name: ";
        std::cin.ignore();
        std::getline(std::cin, name);

        players.push_back(
            std::make_unique<Player>(nextPlayerId++, name)
        );

        std::cout << "Player registered successfully!\n";
    }

   void assignPlayerToGame() {
    int playerId, gameId;

    std::cout << "Enter Player ID: ";
    std::cin >> playerId;

    std::cout << "Enter Game ID: ";
    std::cin >> gameId;

    Player* playerPtr = nullptr;
    Game* gamePtr = nullptr;

    for (auto& p : players)
        if (p->getId() == playerId)
            playerPtr = p.get();

    for (auto& g : games)
        if (g->getId() == gameId)
            gamePtr = g.get();

    if (!playerPtr || !gamePtr) {
        std::cout << "Invalid Player ID or Game ID!\n";
        return;
    }

    if (gamePtr->assignPlayer(playerPtr)) {
        std::cout << "Player assigned successfully!\n";
    }
}


    void displayAllGames() const {
        for (const auto& g : games)
            g->displayInfo();
    }

    void displayAllPlayers() const {
        for (const auto& p : players)
            p->displayProfile();
    }

    void playGameSession() {
        std::cout << "\nAvailable Games and Assigned Players:\n";

        for (const auto& g : games) {
            g->displayInfo();
            g->displayAssignedPlayers();
            std::cout << "-----------------------------\n";
        }

        int gameId, playerId;

        std::cout << "Enter Game ID: ";
        std::cin >> gameId;

        std::cout << "Enter Player ID: ";
        std::cin >> playerId;

        Player* playerPtr = nullptr;
        Game* gamePtr = nullptr;

        for (auto& p : players)
            if (p->getId() == playerId)
                playerPtr = p.get();

        for (auto& g : games)
            if (g->getId() == gameId)
                gamePtr = g.get();

        if (!playerPtr || !gamePtr) {
            std::cout << "Invalid Player ID or Game ID!\n";
            return;
        }

        gamePtr->playSession(*playerPtr);
    }

    void run() {
        while (true) {
            std::cout << "\n=== Gaming Management System ===\n";
            std::cout << "1. Add Game\n";
            std::cout << "2. Register Player\n";
            std::cout << "3. Assign Player to Game\n";
            std::cout << "4. Display All Games\n";
            std::cout << "5. Display All Players\n";
            std::cout << "6. Play Game Session\n";
            std::cout << "7. Exit\n";
            std::cout << "Choose an option: ";

            int choice;
            std::cin >> choice;

            switch (choice) {
                case 1: addGame(); break;
                case 2: registerPlayer(); break;
                case 3: assignPlayerToGame(); break;
                case 4: displayAllGames(); break;
                case 5: displayAllPlayers(); break;
                case 6: playGameSession(); break;
                case 7:
                    std::cout << "Exiting program. Goodbye!\n";
                    return;
                default:
                    std::cout << "Invalid choice. Try again.\n";
            }
        }
    }
};

#endif
