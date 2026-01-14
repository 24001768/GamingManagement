#ifndef MULTIPLAYERGAME_H
#define MULTIPLAYERGAME_H

#include <iostream>
#include "Game.h"

class MultiplayerGame : public Game {
public:
    MultiplayerGame(int gameId, const std::string& gameTitle, const std::string& gameGenre)
        : Game(gameId, gameTitle, gameGenre) {}

    void displayInfo() const override {
        std::cout << "[ID: " << id << "] "
                  << title << " | Genre: " << genre
                  << " | Type: Multiplayer\n";
    }

    // ✅ Multiple players allowed
    bool assignPlayer(Player* player) override {
        assignedPlayers.push_back(player);
        return true;
    }

    void playSession(Player& player) override {
        std::cout << "Player " << player.getId()
                  << " is playing multiplayer game: "
                  << title << '\n';
    }
};

#endif
