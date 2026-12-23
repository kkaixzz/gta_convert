import json
from datetime import date

import pytest

from runtime.core import GameState, VehicleRecord, WainkCore


def test_scan_increments_and_collects_vehicle():
    core = WainkCore(prices={"adder": 100000})
    core.record_scan("vehicle", "adder")
    assert core.state.progress.scans == 1
    assert core.state.vehicle_collection["adder"].value == 100000


def test_discovery_is_unique():
    core = WainkCore()
    assert core.add_discovery("vinewood_sign") is True
    assert core.add_discovery("vinewood_sign") is False
    assert core.state.progress.reputation == 5


def test_wanted_list_is_stable_and_limited():
    core = WainkCore()
    models = [f"car_{i}" for i in range(12)]
    first = core.set_daily_wanted(models, date(2026, 12, 23))
    second = core.set_daily_wanted(models, date(2026, 12, 23))
    assert first == second
    assert len(first) == 5


def test_quote_respects_condition():
    core = WainkCore(prices={"sultan": 50000})
    assert core.quote_vehicle("sultan", 50) == 25000
    assert core.quote_vehicle("unknown", 100) == 0


def test_sale_requires_scanned_owned_untracked_vehicle():
    core = WainkCore(prices={"sultan": 50000})
    core.record_scan("vehicle", "sultan")
    with pytest.raises(ValueError):
        core.sell_vehicle("sultan")
    vehicle = core.state.vehicle_collection["sultan"]
    vehicle.stolen = True
    assert core.sell_vehicle("sultan", 80) == 40000
    assert core.state.progress.cash_earned == 40000


def test_tracked_vehicle_cannot_be_sold():
    core = WainkCore(prices={"sultan": 50000})
    core.record_scan("vehicle", "sultan")
    vehicle = core.state.vehicle_collection["sultan"]
    vehicle.stolen = True
    vehicle.tracker = True
    with pytest.raises(ValueError):
        core.sell_vehicle("sultan")


def test_leads_and_awards_are_unique():
    core = WainkCore()
    assert core.complete_lead("lead_01", 250) is True
    assert core.complete_lead("lead_01", 250) is False
    assert core.award("first_scan") is True
    assert core.award("first_scan") is False
    assert core.state.progress.cash_earned == 250


def test_save_round_trip(tmp_path):
    core = WainkCore(prices={"sultan": 1000})
    core.record_scan("vehicle", "sultan", {"color": "blue"}, "2026-12-23T12:00:00")
    core.add_discovery("pier")
    target = tmp_path / "save.json"
    core.save(target)
    restored = WainkCore.load(target, {"sultan": 1000})
    assert restored.to_dict() == core.to_dict()


def test_rejects_unknown_save_version(tmp_path):
    target = tmp_path / "save.json"
    target.write_text(json.dumps({"version": 999}), encoding="utf-8")
    with pytest.raises(ValueError):
        WainkCore.load(target)



def test_vehicle_registration_tracker_and_dashboard():
    core = WainkCore(prices={"buffalo": 12000})
    core.record_scan("vehicle", "buffalo")
    core.mark_vehicle_acquired("buffalo")
    core.set_vehicle_tracker("buffalo", True)
    with pytest.raises(ValueError):
        core.sell_vehicle("buffalo")
    core.set_vehicle_tracker("buffalo", False)
    assert core.dashboard()["vehicles_collected"] == 1


def test_inventory_add_and_consume():
    core = WainkCore()
    assert core.add_item("scanner_battery", 2) == 2
    assert core.consume_item("scanner_battery") == 1
    assert core.consume_item("scanner_battery") == 0
    with pytest.raises(ValueError):
        core.consume_item("scanner_battery")
