#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <iostream>

class Player
{
private:
    int id;
    std::string name;

public:
    Player(int playerId, const std::string &playerName)
        : id(playerId), name(playerName) {}

    void displayProfile() const
    {
        std::cout << "[ID: " << id << "] "
                  << "Name: " << name;
    }

    int getId() const { return id; }
};

#endif
