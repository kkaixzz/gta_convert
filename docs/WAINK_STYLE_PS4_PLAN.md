# WAiNK-style PS4 project plan

This document defines an original, clean-room implementation for GTA V story mode on the PS4 target being investigated by this repository.

## Source and licensing boundary

The supplied WAiNK V Legacy package documents a feature set, but its LICENSE.txt prohibits modifying, decompiling, disassembling, deobfuscating, reverse engineering, or redistributing WAiNK.dll. This project must not inspect or alter that DLL, copy its code, or redistribute the supplied package.

Implementation must be original. Use only high-level feature descriptions as product requirements. Do not copy its branding, UI artwork, written descriptions, save format, or proprietary implementation. Any third-party source or assets added later must have a compatible license.

## Target and honesty rules

- Intended game: GTA V story mode on PS4, with the user's 1.57 environment as the initial test target.
- Candidate compiler: SC-CL, subject to verification of its actual PS4/PSX platform support and output format.
- Do not assume PS3, X360, PC, or a generic CSC output is loadable on PS4.
- Do not label a build as PS4-compatible until it has been compiled for the verified target and tested in the user's environment.
- Until then, this repository is a source-analysis and implementation project, not a working PS4 mod release.
- Keep the analyzer's `automatic_conversion_performed` false until a real translator and target compiler pipeline exist.

## Feature scope

### Phase 0 — target validation (blocking)
1. Record the exact SC-CL commit/version and build instructions.
2. Verify the supported platform enum and the compiler's CSC output behavior from source/docs.
3. Establish the expected PS4 script format, native-call conventions, runtime constraints, and installation/loading method using legitimate, documented sources.
4. Build the smallest harmless proof-of-concept script (for example, a simple on-screen status message) only after the target is confirmed.
5. Test it on the exact GTA V 1.57 setup before proceeding.

### Phase 1 — core framework
- Input binding and configurable controls.
- In-game state and player/vehicle context.
- Camera/target selection abstraction.
- Notification and simple report presentation.
- Persistent save data with versioning, validation, and reset handling.
- Diagnostic log and safe failure behavior.

### Phase 2 — scanner
- Vehicle identification and descriptive report.
- Pedestrian profile using only available in-game attributes.
- Wildlife identification where supported.
- Target confidence and unsupported-target messages.
- Scan history and basic statistics.

### Phase 3 — exploration
- Original configurable discovery-point dataset.
- Nearby discovery hints and collection progress.
- Categories for landmarks, curiosities, and sculptures.
- Original award definitions and progress tracking.

### Phase 4 — vehicle gameplay systems
- Fictional vehicle security ratings and game-only lock interactions.
- Alarm and wanted-level integration, if supported by verified game APIs.
- In-game tool inventory and progression.
- Tracker/heat simulation using game state only.
- Vehicle registration and diagnostics where supported.

### Phase 5 — economy and progression
- Original fence locations and interaction flow.
- Vehicle valuation with configurable model prices.
- Daily wanted vehicle rotation.
- Lead generation and delivery bonuses.
- Reputation progression, awards, stats, and save integration.

### Phase 6 — phone-style app
- Main navigation and status.
- Scanner history and vehicle collection.
- Exploration collection.
- Fence/wanted board and leads.
- Tool inventory and current-vehicle panel.
- Awards, stats, and settings.

## Compatibility design

Do not port PC-only dependencies such as ScriptHookVDotNet, .NET Framework, Windows Forms, ScriptHookV, ASI loading, or Windows APIs. Replace them only with verified PS4-target equivalents. If an equivalent cannot be verified, mark that feature unsupported rather than faking it.

Keep game-specific calls behind a small adapter layer so the scanner, collections, economy, and UI logic can be tested independently from GTA runtime calls.

## Initial acceptance criteria

- The compiler target and emitted file type are documented with evidence.
- A harmless proof-of-concept compiles and runs on the intended PS4 setup.
- No dependency on WAiNK.dll or its decompiled contents exists.
- Save data survives a restart and handles corrupt/older saves safely.
- Each feature has a test status: `not_started`, `compiled`, or `verified_in_game`.
- The README clearly distinguishes implemented, compiled, and in-game-verified features.
