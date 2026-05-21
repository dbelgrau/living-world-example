# Turn-Based World Simulator

A console-based ecosystem simulation written in C++17.  
Organisms live on a 2D grid, move, eat, reproduce, and die over successive turns. Each turn, the world sorts entities by their initiative and lets them act – from consuming neighbours to spawning offspring at nearby free cells.

The simulation includes binary save/load functionality, full ancestry tracking for every organism, and a factory pattern for adding new species. All game logic is built on `std::shared_ptr` for memory management and STL algorithms for board processing. The board itself is displayed as a simple text grid in the terminal.

Organism behaviours and simulation rules are credited in the LICENSE file.