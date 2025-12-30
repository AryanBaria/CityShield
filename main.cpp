#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "GameController.h"
#include "Firefighter.h"
#include "UnitFactory.h"
#include "FireIncident.h"
#include "BasicFireSpreadStrategy.h"
#include "AggressiveFireSpreadStrategy.h"

// helper
static void printHelp() {
    std::cout <<
      "\nControls:\n"
      "  w = move up\n"
      "  s = move down\n"
      "  a = move left\n"
      "  d = move right\n"
      "  e = extinguish on current tile\n"
      "  u = undo last action\n"
      "  t = end turn\n"
      "  h = help\n"
      "  q = quit\n";
}

static void render(GameController& gc) {
    auto& st = gc.state();
    st.map.print();
    auto& u = st.activeUnit();
    std::cout << "Turn: " << st.turn
              << "  AP: " << u.getAP()
              << "  Score: " << st.score
              << "  Pos: (" << u.getX() << "," << u.getY() << ")\n";
}

// main
int main(int argc, char** argv) {
    // Seed randomness ONCE
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "Interactive console mode\n";

    GameController gc(GameState(7,7));
    gc.setFireStrategy(std::make_unique<AggressiveFireSpreadStrategy>());
    auto& st = gc.state();

    // Seed a couple of fires
    st.incidents.push_back(std::make_unique<FireIncident>(3,3));
    st.incidents.push_back(std::make_unique<FireIncident>(4,3));

    // Add unit
    st.units.push_back(
        UnitFactory::create(UnitType::Firefighter, &st.map, 2, 3, 6)
    );

    printHelp();
    render(gc);

    // Game loop
    for (;;) {
        std::cout << "\nEnter command (h for help): ";
        std::string cmd;
        if (!std::getline(std::cin, cmd)) break;
        if (cmd.empty()) continue;

        char c = cmd[0];
        bool changed = false;

        switch (c) {
            case 'w': changed = gc.moveActive(0, -1); break;
            case 's': changed = gc.moveActive(0,  1); break;
            case 'a': changed = gc.moveActive(-1, 0); break;
            case 'd': changed = gc.moveActive(1,  0); break;
            case 'e': changed = gc.extinguish(); break;
            case 'u': changed = gc.undo(); break;
            case 't': gc.endTurn(); changed = true; break;
            case 'h': printHelp(); break;
            case 'q':
                std::cout << "Goodbye.\n";
                return 0;
            default:
                std::cout << "Unknown command. Press h for help.\n";
                break;
        }

        if (changed) render(gc);
    }

    return 0;
}
