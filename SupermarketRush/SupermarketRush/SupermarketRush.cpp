#include <iostream>
#include <string>
#include "InputLoader.h"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: SupermarketRush <input-file>\n";
        return 1;
    }

    std::string filename;
    if (argc == 2)
        filename = argv[1];
    else {
        std::cout << "Input file: ";
        std::getline(std::cin, filename);
    }

    InputLoader loader;
    std::string error;
    InputData* data = loader.load(filename, error);
    if (data == nullptr) {
        std::cerr << error << '\n';
        return 1;
    }

    std::cout << "Input loaded successfully.\n"
        << "Counters: " << data->getSimulation().getCounterCount() << '\n'
        << "Pending events: " << data->getEvents().getSize() << '\n';

    // Checkpoint 2 will run the engine using these same loaded objects.
    delete data;
    return 0;
}

