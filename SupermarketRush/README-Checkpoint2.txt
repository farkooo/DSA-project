Supermarket Rush
CIE 205  /  Checkpoint 2                                      Fall 2026
========================================================================

Build and run
-------------
Open SupermarketRush.slnx in Visual Studio 2026. Select x64 and build
with C++20, the v145 toolset and the Windows SDK. Install the Desktop
development with C++ workload. The dashboard uses Win32 and GDI.

Press Ctrl+F5. At the prompts, enter the input path and then the mode.

    ..\tests\checkpoint2\rush.txt
    gui

From the solution directory, the equivalent command is

    x64\Debug\SupermarketRush.exe tests\checkpoint2\rush.txt gui report.txt

For a second example, try requirements_sample.txt. Use gui+switch with
switch.txt to see customers move between lanes.

Modes
-----
silent     Run to completion. This is the default with a file path alone.
console    Press Enter to advance one tick.
gui        Start paused. Step advances one tick. Play/Pause runs or stops
           the clock. Faster and Slower adjust the delay from 50 to 4000
           ms. Scroll with the wheel. Closing the window finishes the run
           and writes the report.

Without a report path, the program appends .output.txt to the input path.
Add +switch to any mode to read an N by N distance matrix after the last
event. Distances must be nonnegative and the diagonal must be zero.

Tests
-----
Run these commands from the solution directory after building. Use a
Developer PowerShell for the last command.

    python tests/checkpoint2/verify.py
    python tests/checkpoint2/verify.py x64/Release/SupermarketRush.exe
    .\tests\RunTests.ps1

The verifier checks 17 cases in silent and console modes against the saved
reports. The ten numbered examples in Samples each pair a .txt input with
a matching .out report. Run those examples in silent mode.

Implementation notes
--------------------

Engine owns customers and pending bills. InputData owns the simulation,
catalogue and remaining events. The engine must be destroyed first. Only
committed bills enter TransactionHistory. Keep the pending bill per
counter to preserve the original price. Use Engine::step for all views.
Each tick finishes services by counter ID, updates breaks and opening,
dispatches events, escalates overdue customers, then assigns customers.
Equal finish times in the final report use accepted items then ID.

customers arriving before opening wait in a separate FIFO. On opening,
place them before new arrivals. Low stock means 1 to 5 units. Product
reports use insertion sort on pointers (O(P^2) time, O(P) space) for a
simple stable catalogue order. Express priority uses the existing heap
score and tie breaks.

In switch mode, after normal assignments, consider the front of each
Regular line waiting more than two ticks, avoiding immediate moves for
short delays. Nearest free destination wins, then Standard, then lower
ID. Search O(N) per candidate, matrix space O(N^2). Reserve the lane
until arrival. Walking is part of elapsed waiting time. Stock is checked
at arrival. Leave cancels the reservation immediately. Manual and
automatic escalation change priority during a walk. The customer joins
the Express heap on arrival, when the reservation ends. No switching in
base modes.

Express priority minimizes twice the check-in time plus requested units.
Earlier arrivals gain two points per tick relative to new arrivals, so a
finite large cart eventually outranks new small carts.

Engine handles check-ins, leave and escalation events.
ProductEventHandler processes catalogue events. At checkout,
preparePurchase deducts accepted stock once. TransactionHistory commits
the bill at completion and undoLast reverses revenue. restoreStock
reports missing products and overflow separately.
