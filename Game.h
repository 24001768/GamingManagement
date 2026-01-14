#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include <iostream>
#include "Player.h"

class Game {
protected:
    int id;
    std::string title;
    std::string genre;
    std::vector<Player*> assignedPlayers;   // ✅ NEW

public:
    Game(int gameId, const std::string& gameTitle, const std::string& gameGenre)
        : id(gameId), title(gameTitle), genre(gameGenre) {}

    virtual ~Game() = default;

    virtual void displayInfo() const = 0;
    virtual void playSession(Player& player) = 0;

    // ✅ Assign player (polymorphic rule)
    virtual bool assignPlayer(Player* player) = 0;

    // ✅ Shared display logic
    virtual void displayAssignedPlayers() const {
        if (assignedPlayers.empty()) {
            std::cout << "  No players assigned.\n";
            return;
        }

        std::cout << "  Players assigned:\n";
        for (const auto* p : assignedPlayers) {
            std::cout << "   - Player ID: " << p->getId() << '\n';
        }
    }

    int getId() const { return id; }
};

#endif
