# Feature implementation status

This repository is being built as a clean-room implementation. The original WAiNK
DLL is not decompiled, modified, or redistributed.

## Implemented as platform-independent code

- Scan record storage for vehicles, pedestrians, animals, landmarks, and objects.
- Vehicle collection, condition-based valuation, acquisition state, and tracker rules.
- Daily wanted-vehicle selection (up to five entries).
- Discovery tracking, leads, awards, inventory, reputation, and save/load.
- Original catalog data: 41 discovery entries, 30 wildlife identifiers, four fence
  definitions, scan categories, phone tabs, and scanner tool identifiers.
- Phone application view model that renders live gameplay state into structured
  screen payloads.
- Automated tests run through GitHub Actions.

## Not implemented as an in-game PS4 mod yet

- A verified PS4 1.57 game-native adapter.
- Native player/vehicle/pedestrian/animal observation.
- Native scanner input and on-screen UI rendering.
- Verified game-side save integration.
- A compiled and tested PS4-compatible CSC artifact.

SC-CL documents GTA V CSC output and a PSX (Playstation) platform option. Its
documentation does not identify PS4 or establish compatibility with GTA V 1.57.
A compiler flag alone is not proof of runtime compatibility. Do not install any
generated file as a PS4 mod until the target format and runtime have been verified.

## Current code entry points

- runtime/core.py: gameplay rules and persistence.
- runtime/content.py: clean-room content catalogs.
- runtime/phone.py: phone screen view model.
- tests/: automated behavior and catalog tests.