#include <iostream>
using namespace std;
#include "Counter.h"
#include "Simulation.h"
int main()
{
   
        Simulation simulation(2, 2, 3, 1, 2, 10);

        bool added = simulation.addCounter(
            0, CounterType::Express, 0, 3, 2
        );

        cout << "Added: " << added << '\n';
        cout << "Counter count: "
            << simulation.getCounterCount() << '\n';

        Counter* counter = simulation.getCounter(0);

        if (counter != nullptr)
        {
            cout << "Counter ID: " << counter->getId() << '\n';
        }

        return 0;
    
}

