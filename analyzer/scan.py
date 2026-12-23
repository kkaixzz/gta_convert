#!/usr/bin/env python3
"""Inventory GTA mod files and flag likely PC-only dependencies."""
import argparse, json, re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = {".c", ".cpp"}
HEADERS = {".h", ".hpp"}
CSHARP = {".cs"}
COMPILED = {".ysc"}
PLUGINS = {".asi", ".dll"}
CONFIG = {".ini", ".json", ".xml"}
ASSETS = {".yft", ".ytd", ".ydr", ".ydd", ".ymap", ".ytyp"}
PATTERNS = [
    ("ScriptHookV", r"\bScriptHookV\b|script\s*hook\s*v"),
    ("ScriptHookVDotNet", r"\bScriptHookVDotNet\b"),
    ("RAGE Plugin Hook", r"\bRagePluginHook\b|RAGEPluginHook"),
    ("Windows API", r"\b(Windows\.h|CreateFileW|GetModuleHandle|LoadLibraryA|WinMain)\b"),
    ("ASI/plugin entrypoint", r"\b(DllMain|scriptRegister|scriptUnregister)\b"),
    ("PC graphics/input API", r"\b(Direct3DCreate9|IDirect3DDevice9|XInputGetState)\b"),
]

def classify(path: Path) -> str:
    ext = path.suffix.lower()
    if ext in SOURCE: return "c_cpp_source"
    if ext in HEADERS: return "header"
    if ext in CSHARP: return "csharp_source_requires_port"
    if ext in COMPILED: return "compiled_gta_script_not_directly_convertible"
    if ext in PLUGINS: return "compiled_pc_plugin_not_directly_convertible"
    if ext in CONFIG: return "configuration"
    if ext in ASSETS: return "game_asset_not_script_source"
    return "unknown_or_dependency"

def scan_file(path: Path, base: Path) -> dict:
    result = {"path": path.relative_to(base).as_posix(), "type": classify(path),
              "size_bytes": path.stat().st_size, "warnings": []}
    ext = path.suffix.lower()
    if ext not in SOURCE | HEADERS | CSHARP:
        if ext in COMPILED: result["warnings"].append("Compiled script: source-level translation is not available.")
        elif ext in PLUGINS: result["warnings"].append("Compiled PC plugin: cannot be directly recompiled as PS4 CSC.")
        elif ext in ASSETS: result["warnings"].append("Game asset, not script source; asset conversion is outside this pipeline.")
        return result
    content = path.read_text(encoding="utf-8", errors="replace")
    hits = [name for name, pattern in PATTERNS if re.search(pattern, content, re.I)]
    if hits: result["warnings"].append("Review possible PC-specific dependencies: " + ", ".join(hits))
    if ext in CSHARP: result["warnings"].append("C# needs a separate manual port; SC-CL's C/C++ pipeline does not compile C#.")
    return result

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=ROOT / "input")
    parser.add_argument("--reports", type=Path, default=ROOT / "reports")
    args = parser.parse_args()
    base, out = args.input.resolve(), args.reports.resolve()
    base.mkdir(parents=True, exist_ok=True)
    out.mkdir(parents=True, exist_ok=True)
    paths = sorted(p for p in base.rglob("*") if p.is_file()
                   and not any(part.startswith(".") for part in p.relative_to(base).parts))
    records = [scan_file(p, base) for p in paths]
    count_source = sum(x["type"] == "c_cpp_source" for x in records)
    count_headers = sum(x["type"] == "header" for x in records)
    count_warnings = sum(len(x["warnings"]) for x in records)
    report = {
        "project": "GTA PC to PS4 compatibility analysis",
        "status": "analysis_only",
        "target_profile": "GTA V PS4 1.57 (not compiler-verified)",
        "summary": {"files": len(records), "c_cpp_sources": count_source,
                    "headers": count_headers, "warnings": count_warnings,
                    "automatic_conversion_performed": False},
        "files": records,
        "next_step": "Review PC dependencies and verify a PS4 CSC compiler/runtime profile before compilation."
    }
    (out / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    lines = ["# GTA mod compatibility report", "", f"- Files scanned: **{len(records)}**",
             f"- C/C++ source files: **{count_source}**", f"- Header files: **{count_headers}**",
             f"- Review warnings: **{count_warnings}**",
             "- Status: **Analysis only; no CSC was generated.**",
             "- Target: **GTA V PS4 1.57 (not compiler-verified)**", "", "## File results", ""]
    if not records: lines.append("No files found. Add a mod source project under input/ and run the workflow.")
    for item in records:
        lines.extend([f"### {item['path']}", f"- Type: {item['type']}", f"- Size: {item['size_bytes']} bytes"])
        lines.extend([f"- Warning: {w}" for w in item["warnings"]])
        if not item["warnings"]: lines.append("- No known warning pattern found; this does not prove PS4 compatibility.")
        lines.append("")
    lines += ["## Important", "", "A clean scan is not a successful port. PC and PS4 runtimes use different APIs and build targets. This report does not certify compatibility or produce a CSC file.", ""]
    (out / "report.md").write_text("\n".join(lines), encoding="utf-8")
    print(f"Scanned {len(records)} files; report written to {out}")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
