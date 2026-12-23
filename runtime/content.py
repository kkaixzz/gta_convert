"""Original content definitions for the clean-room vehicle/discovery game mode.

These are data-only definitions. They do not claim to map to verified game natives,
coordinates, or PS4 runtime behavior.
"""
from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True)
class ScanCategory:
    id: str
    label: str
    group: str


@dataclass(frozen=True)
class Fence:
    id: str
    label: str
    district_hint: str


@dataclass(frozen=True)
class Discovery:
    id: str
    label: str
    category: str


SCAN_CATEGORIES = (
    ScanCategory("vehicle", "Vehicles", "transport"),
    ScanCategory("pedestrian", "People", "living"),
    ScanCategory("animal", "Wildlife", "living"),
    ScanCategory("landmark", "Landmarks", "places"),
    ScanCategory("curiosity", "Curiosities", "objects"),
    ScanCategory("sculpture", "Sculptures", "objects"),
)

ANIMAL_CATALOG = (
    "boar", "cat", "chicken", "chimp", "cormorant", "cow", "coyote",
    "crow", "deer", "dolphin", "fish", "hen", "humpback", "husky",
    "killer_whale", "mountain_lion", "pig", "pigeon", "poodle",
    "pug", "rabbit", "rat", "retriever", "rottweiler", "seagull",
    "shepherd", "stingray", "tiger_shark", "westy", "whale_shark",
)

PEDESTRIAN_GROUPS = (
    "civilian", "worker", "service", "security", "emergency", "special",
)

FENCES = (
    Fence("fence_docks", "Harbor Exchange", "Port of Los Santos"),
    Fence("fence_sandy", "Desert Motor Exchange", "Sandy Shores"),
    Fence("fence_city", "Downtown Auto Exchange", "Los Santos"),
    Fence("fence_county", "County Vehicle Exchange", "Blaine County"),
)

DISCOVERIES = (
    Discovery("landmark_01", "Vinewood Sign", "landmark"),
    Discovery("landmark_02", "Galileo Observatory", "landmark"),
    Discovery("landmark_03", "Del Perro Pier", "landmark"),
    Discovery("landmark_04", "Kortz Center", "landmark"),
    Discovery("landmark_05", "Maze Bank Tower", "landmark"),
    Discovery("landmark_06", "Los Santos International Airport", "landmark"),
    Discovery("landmark_07", "Port of Los Santos", "landmark"),
    Discovery("landmark_08", "Sandy Shores Airfield", "landmark"),
    Discovery("landmark_09", "Mount Chiliad", "landmark"),
    Discovery("landmark_10", "Altruist Camp", "landmark"),
    Discovery("landmark_11", "Palmer-Taylor Power Station", "landmark"),
    Discovery("landmark_12", "Humane Labs", "landmark"),
    Discovery("landmark_13", "Bolingbroke Penitentiary", "landmark"),
    Discovery("landmark_14", "Fort Zancudo", "landmark"),
    Discovery("landmark_15", "Tataviam Mountains", "landmark"),
    Discovery("landmark_16", "Vespucci Canals", "landmark"),
    Discovery("landmark_17", "Mirror Park", "landmark"),
    Discovery("landmark_18", "Tongva Hills", "landmark"),
    Discovery("landmark_19", "Banham Canyon", "landmark"),
    Discovery("landmark_20", "Paleto Bay Pier", "landmark"),
    Discovery("curiosity_01", "Abandoned Mine Entrance", "curiosity"),
    Discovery("curiosity_02", "Underwater Hatch", "curiosity"),
    Discovery("curiosity_03", "Sunken Cargo", "curiosity"),
    Discovery("curiosity_04", "Deserted Farmhouse", "curiosity"),
    Discovery("curiosity_05", "Remote Mountain Cabin", "curiosity"),
    Discovery("curiosity_06", "Hidden Cave", "curiosity"),
    Discovery("curiosity_07", "Storm Drain Passage", "curiosity"),
    Discovery("curiosity_08", "Shipwreck Remains", "curiosity"),
    Discovery("curiosity_09", "Abandoned Quarry", "curiosity"),
    Discovery("curiosity_10", "Old Radio Tower", "curiosity"),
    Discovery("curiosity_11", "Rural Graveyard", "curiosity"),
    Discovery("curiosity_12", "Deserted Motel", "curiosity"),
    Discovery("sculpture_01", "Modernist Metal Figure", "sculpture"),
    Discovery("sculpture_02", "Abstract Garden Form", "sculpture"),
    Discovery("sculpture_03", "Oversized Concrete Chair", "sculpture"),
    Discovery("sculpture_04", "Public Art Installation", "sculpture"),
    Discovery("sculpture_05", "Sculpted Stone Arch", "sculpture"),
    Discovery("sculpture_06", "Steel Wave Monument", "sculpture"),
    Discovery("sculpture_07", "Desert Rock Formation", "sculpture"),
    Discovery("sculpture_08", "Coastal Memorial", "sculpture"),
    Discovery("sculpture_09", "Vinewood Art Garden", "sculpture"),
)

PHONE_TABS = (
    "dashboard", "scanner", "vehicles", "wanted", "leads",
    "discoveries", "inventory", "awards", "settings",
)

SCANNER_TOOLS = (
    "vehicle_report", "person_profile", "wildlife_guide",
    "landmark_log", "curiosity_log",
)


def validate_catalogs() -> None:
    """Raise ValueError when IDs collide or required catalog sizes drift."""
    ids = [item.id for item in DISCOVERIES]
    if len(ids) != len(set(ids)):
        raise ValueError("discovery IDs must be unique")
    if len(DISCOVERIES) != 41:
        raise ValueError("the discovery catalog must contain 41 entries")
    if len(ANIMAL_CATALOG) != 30:
        raise ValueError("the animal catalog must contain 30 entries")
    if len(FENCES) != 4:
        raise ValueError("the fence catalog must contain four entries")
    if len(PHONE_TABS) != len(set(PHONE_TABS)):
        raise ValueError("phone tab IDs must be unique")
