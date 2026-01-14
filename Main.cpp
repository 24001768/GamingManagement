#include <iostream>
#include <cstdlib>
#include <ctime>
#include "GameManager.h"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(0)));
    GameManager manager;
    manager.run();
    return 0;
}
