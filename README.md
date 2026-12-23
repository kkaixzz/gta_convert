# GTA PC to PS4 Script Compatibility Lab

A GitHub Actions workflow for inspecting GTA V PC mod source and preparing a compatibility report for a possible PS4 CSC port.

> Early prototype: this does not yet automatically convert arbitrary PC mods into working PS4 scripts. PC plugins, compiled scripts, native calls, and platform APIs differ. The PS4 1.57 target still needs a verified compiler/runtime profile.

## What to upload

Place an extracted mod source project under input/, preserving its folder structure. Include source and dependency headers where available.

| File | Handling |
|---|---|
| .c, .cpp, .h, .hpp | Analyze as source |
| .cs | Detect; requires a separate translation process |
| .ysc | Detect as compiled script; no direct source conversion |
| .asi, .dll | Detect as compiled PC plugin; cannot directly become CSC |
| .ini, .json, .xml | Preserve as configuration/reference |
| .yft, .ytd, .ydr | Assets, not CSC source |

Only upload mods you have permission to use and modify. Follow the original mod's license and attribution requirements.

## Run it

1. Add the mod's source folder under input/.
2. Commit and push.
3. Open Actions and select GTA source compatibility report.
4. Download the gta-compatibility-report artifact.

## First version

- Inventories source, headers, configuration, compiled plugins, scripts, and assets.
- Flags common PC-only frameworks and API references for manual review.
- Produces Markdown and JSON reports.
- Never claims an unsupported file was converted.

## Compiler research

The compiler being evaluated is NativeFunction/SC-CL. Its GTA script output does not by itself prove a PS4-compatible target for GTA V 1.57. Do not assume a PS3 target is compatible with PS4.

## Roadmap

- [x] GitHub Actions source intake and report artifact
- [x] File-type classification
- [x] Initial PC framework/API warning scan
- [ ] Verify SC-CL build and target options in CI
- [ ] Establish a tested PS4 1.57 CSC target profile
- [ ] Add source-to-source adapters for documented APIs
- [ ] Compile and validate output against known-good test cases
