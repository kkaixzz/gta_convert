"""Platform-independent gameplay/data core for an original GTA V WAiNK-style mod.

This module is a reference implementation and test harness. It is NOT a GTA runtime
plugin and does not emit CSC. Game-native calls belong in a separately verified adapter.
"""
from __future__ import annotations

from dataclasses import asdict, dataclass, field
from datetime import date
import hashlib
import json
from pathlib import Path
from typing import Any


SAVE_VERSION = 1


@dataclass
class VehicleRecord:
    model: str
    display_name: str
    value: int
    condition: int = 100
    security: str = "standard"
    tracker: bool = False
    stolen: bool = False
    scanned_at: str = ""

    def __post_init__(self) -> None:
        if not self.model.strip():
            raise ValueError("vehicle model is required")
        self.value = max(0, int(self.value))
        self.condition = max(0, min(100, int(self.condition)))


@dataclass
class ScanRecord:
    kind: str
    label: str
    details: dict[str, Any] = field(default_factory=dict)
    timestamp: str = ""


@dataclass
class PlayerProgress:
    cash_earned: int = 0
    reputation: int = 0
    scans: int = 0
    vehicles_sold: int = 0
    discoveries: list[str] = field(default_factory=list)
    awards: list[str] = field(default_factory=list)


@dataclass
class GameState:
    version: int = SAVE_VERSION
    progress: PlayerProgress = field(default_factory=PlayerProgress)
    scan_history: list[ScanRecord] = field(default_factory=list)
    vehicle_collection: dict[str, VehicleRecord] = field(default_factory=dict)
    inventory: dict[str, int] = field(default_factory=dict)
    wanted_models: list[str] = field(default_factory=list)
    completed_leads: list[str] = field(default_factory=list)


class WainkCore:
    """Game-independent rules. Caller supplies observations from a verified game adapter."""

    def __init__(self, state: GameState | None = None, prices: dict[str, int] | None = None):
        self.state = state or GameState()
        self.prices = {str(k): max(0, int(v)) for k, v in (prices or {}).items()}

    def record_scan(self, kind: str, label: str, details: dict[str, Any] | None = None,
                    timestamp: str = "") -> ScanRecord:
        if kind not in {"vehicle", "pedestrian", "animal", "landmark", "object"}:
            raise ValueError(f"unsupported scan type: {kind}")
        record = ScanRecord(kind, label, details or {}, timestamp)
        self.state.scan_history.append(record)
        self.state.progress.scans += 1
        if kind == "vehicle" and label:
            self.state.vehicle_collection.setdefault(
                label, VehicleRecord(label, label, self.prices.get(label, 0), scanned_at=timestamp)
            )
        return record

    def add_discovery(self, discovery_id: str) -> bool:
        if not discovery_id:
            raise ValueError("discovery id is required")
        if discovery_id in self.state.progress.discoveries:
            return False
        self.state.progress.discoveries.append(discovery_id)
        self.state.progress.reputation += 5
        return True

    def set_daily_wanted(self, models: list[str], day: date) -> list[str]:
        """Choose a stable daily subset; repeated calls for a day return same list."""
        unique = sorted(set(m for m in models if m))
        if not unique:
            self.state.wanted_models = []
            return []
        seed = hashlib.sha256(day.isoformat().encode()).digest()
        offset = int.from_bytes(seed[:4], "big") % len(unique)
        rotated = unique[offset:] + unique[:offset]
        count = min(5, len(rotated))
        self.state.wanted_models = rotated[:count]
        return list(self.state.wanted_models)

    def quote_vehicle(self, model: str, condition: int = 100) -> int:
        base = self.prices.get(model, 0)
        condition = max(0, min(100, int(condition)))
        return base * condition // 100

    def sell_vehicle(self, model: str, condition: int = 100, *, has_tracker: bool = False) -> int:
        if model not in self.state.vehicle_collection:
            raise ValueError("vehicle must be scanned and recorded before sale")
        if has_tracker:
            raise ValueError("tracked vehicles cannot be sold")
        vehicle = self.state.vehicle_collection[model]
        if not vehicle.stolen:
            raise ValueError("vehicle is not marked as acquired in the game")
        if vehicle.tracker:
            raise ValueError("tracked vehicles cannot be sold")
        payout = self.quote_vehicle(model, condition)
        self.state.progress.cash_earned += payout
        self.state.progress.vehicles_sold += 1
        self.state.progress.reputation += 10
        del self.state.vehicle_collection[model]
        return payout

    def mark_vehicle_acquired(self, model: str) -> None:
        vehicle = self.state.vehicle_collection.get(model)
        if vehicle is None:
            raise ValueError("vehicle must be scanned before it can be registered")
        vehicle.stolen = True

    def set_vehicle_tracker(self, model: str, active: bool) -> None:
        vehicle = self.state.vehicle_collection.get(model)
        if vehicle is None:
            raise ValueError("unknown vehicle")
        vehicle.tracker = bool(active)

    def add_item(self, item_id: str, quantity: int = 1) -> int:
        if not item_id or int(quantity) <= 0:
            raise ValueError("item id and positive quantity are required")
        self.state.inventory[item_id] = self.state.inventory.get(item_id, 0) + int(quantity)
        return self.state.inventory[item_id]

    def consume_item(self, item_id: str, quantity: int = 1) -> int:
        quantity = int(quantity)
        if quantity <= 0:
            raise ValueError("quantity must be positive")
        available = self.state.inventory.get(item_id, 0)
        if available < quantity:
            raise ValueError("not enough items")
        remaining = available - quantity
        if remaining:
            self.state.inventory[item_id] = remaining
        else:
            self.state.inventory.pop(item_id, None)
        return remaining

    def dashboard(self) -> dict[str, Any]:
        return {
            "scans": self.state.progress.scans,
            "discoveries": len(self.state.progress.discoveries),
            "vehicles_collected": len(self.state.vehicle_collection),
            "vehicles_sold": self.state.progress.vehicles_sold,
            "cash_earned": self.state.progress.cash_earned,
            "reputation": self.state.progress.reputation,
            "wanted_models": list(self.state.wanted_models),
            "inventory": dict(self.state.inventory),
            "awards": list(self.state.progress.awards),
        }

    def complete_lead(self, lead_id: str, reward: int = 0) -> bool:
        if not lead_id:
            raise ValueError("lead id is required")
        if lead_id in self.state.completed_leads:
            return False
        self.state.completed_leads.append(lead_id)
        self.state.progress.cash_earned += max(0, int(reward))
        self.state.progress.reputation += 3
        return True

    def award(self, award_id: str) -> bool:
        if award_id in self.state.progress.awards:
            return False
        self.state.progress.awards.append(award_id)
        return True

    def to_dict(self) -> dict[str, Any]:
        return asdict(self.state)

    def save(self, path: str | Path) -> None:
        destination = Path(path)
        destination.parent.mkdir(parents=True, exist_ok=True)
        payload = json.dumps(self.to_dict(), indent=2, sort_keys=True)
        temporary = destination.with_suffix(destination.suffix + ".tmp")
        temporary.write_text(payload, encoding="utf-8")
        temporary.replace(destination)

    @classmethod
    def load(cls, path: str | Path, prices: dict[str, int] | None = None) -> "WainkCore":
        raw = json.loads(Path(path).read_text(encoding="utf-8"))
        if raw.get("version") != SAVE_VERSION:
            raise ValueError(f"unsupported save version: {raw.get('version')}")
        progress = PlayerProgress(**raw.get("progress", {}))
        scans = [ScanRecord(**x) for x in raw.get("scan_history", [])]
        vehicles = {k: VehicleRecord(**v) for k, v in raw.get("vehicle_collection", {}).items()}
        state = GameState(
            version=SAVE_VERSION, progress=progress, scan_history=scans,
            vehicle_collection=vehicles, inventory=raw.get("inventory", {}),
            wanted_models=raw.get("wanted_models", []),
            completed_leads=raw.get("completed_leads", []),
        )
        return cls(state, prices)
