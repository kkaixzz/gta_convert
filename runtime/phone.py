"""Phone-style menu view model for the original mod.

A future game adapter can render these payloads in a verified native UI. This
module deliberately contains no GTA native calls or platform assumptions.
"""
from __future__ import annotations

from typing import Any

from .content import PHONE_TABS
from .core import WainkCore


class PhoneApp:
    def __init__(self, core: WainkCore):
        self.core = core
        self.active_tab = "dashboard"

    def open_tab(self, tab: str) -> dict[str, Any]:
        if tab not in PHONE_TABS:
            raise ValueError(f"unknown phone tab: {tab}")
        self.active_tab = tab
        return self.render()

    def render(self) -> dict[str, Any]:
        state = self.core.state
        base: dict[str, Any] = {
            "title": "Field Operations",
            "active_tab": self.active_tab,
            "tabs": list(PHONE_TABS),
        }
        if self.active_tab == "dashboard":
            base["content"] = self.core.dashboard()
        elif self.active_tab == "scanner":
            base["content"] = {
                "recent_scans": [
                    {"kind": x.kind, "label": x.label, "timestamp": x.timestamp}
                    for x in state.scan_history[-10:][::-1]
                ],
                "total_scans": state.progress.scans,
            }
        elif self.active_tab == "vehicles":
            base["content"] = [
                {
                    "model": v.model,
                    "name": v.display_name,
                    "value": v.value,
                    "condition": v.condition,
                    "security": v.security,
                    "tracker": v.tracker,
                    "acquired": v.stolen,
                }
                for v in state.vehicle_collection.values()
            ]
        elif self.active_tab == "wanted":
            base["content"] = list(state.wanted_models)
        elif self.active_tab == "leads":
            base["content"] = {"completed": list(state.completed_leads)}
        elif self.active_tab == "discoveries":
            base["content"] = list(state.progress.discoveries)
        elif self.active_tab == "inventory":
            base["content"] = dict(state.inventory)
        elif self.active_tab == "awards":
            base["content"] = list(state.progress.awards)
        else:
            base["content"] = {"save_version": state.version}
        return base
