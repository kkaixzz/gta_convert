from runtime.content import (
    ANIMAL_CATALOG, DISCOVERIES, FENCES, PHONE_TABS,
    SCAN_CATEGORIES, SCANNER_TOOLS, validate_catalogs,
)


def test_catalog_sizes_and_unique_discovery_ids():
    validate_catalogs()
    assert len(DISCOVERIES) == 41
    assert len({item.id for item in DISCOVERIES}) == 41


def test_animal_and_fence_catalogs():
    assert len(ANIMAL_CATALOG) == 30
    assert len(FENCES) == 4
    assert len({item.id for item in FENCES}) == 4


def test_phone_and_scanner_sections_are_defined():
    assert {"dashboard", "scanner", "vehicles", "wanted", "leads",
            "discoveries", "inventory", "awards", "settings"} == set(PHONE_TABS)
    assert "vehicle_report" in SCANNER_TOOLS
    assert {item.id for item in SCAN_CATEGORIES} >= {
        "vehicle", "pedestrian", "animal", "landmark"
    }
