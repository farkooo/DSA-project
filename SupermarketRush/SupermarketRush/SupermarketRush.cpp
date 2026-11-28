#include <iostream>
using namespace std;
#include "Counter.h"
int main()
{
	Counter counter(1, CounterType::Express, 0, 3, 2);

	cout << "Counter ID: " << counter.getId() << '\n';
	cout << "Open time: " << counter.getOpenTime() << '\n';
	cout << "Break after: " << counter.getBreakAfter() << '\n';
	cout << "Break duration: " << counter.getBreakDuration() << '\n';
}

