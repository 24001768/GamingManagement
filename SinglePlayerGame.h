#ifndef SINGLEPLAYERGAME_H
#define SINGLEPLAYERGAME_H

#include <iostream>
#include "Game.h"

class SinglePlayerGame : public Game {
public:
    SinglePlayerGame(int gameId, const std::string& gameTitle, const std::string& gameGenre)
        : Game(gameId, gameTitle, gameGenre) {}

    void displayInfo() const override {
        std::cout << "[ID: " << id << "] "
                  << title << " | Genre: " << genre
                  << " | Type: Single Player\n";
    }

    // ✅ Only ONE player allowed
    bool assignPlayer(Player* player) override {
        if (!assignedPlayers.empty()) {
            std::cout << "Single-player game already has a player assigned.\n";
            return false;
        }

        assignedPlayers.push_back(player);
        return true;
    }

    void playSession(Player& player) override {
        std::cout << "Player " << player.getId()
                  << " is playing single-player game: "
                  << title << '\n';
    }
};

#endif



