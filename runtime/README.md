# Runtime core prototype

This package contains the first original implementation of WAiNK-style gameplay data and rules.

## Included
- Vehicle, pedestrian, animal, object and landmark scan records.
- Scan history and vehicle collection.
- Configurable vehicle valuation and condition adjustment.
- Fictional in-game vehicle sale rules with tracker restrictions.
- Daily wanted-model rotation (stable for a given date).
- Discovery progress, reputation, leads and awards.
- Versioned JSON save/load with atomic file replacement.
- Unit tests for core rules and persistence.

## Important boundary
This is a Python reference core and test harness. It does not run inside GTA V, call game natives, generate CSC, or prove PS4 compatibility. A GTA runtime adapter and CSC build are blocked on verified PS4 target/runtime interfaces. No WAiNK DLL code is used.
