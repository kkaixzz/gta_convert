from runtime.core import WainkCore
from runtime.phone import PhoneApp


def test_phone_tabs_render_live_core_state():
    core = WainkCore(prices={"adder": 100000})
    core.record_scan("vehicle", "adder", timestamp="2026-12-23")
    core.add_item("scanner_battery", 2)
    phone = PhoneApp(core)

    dashboard = phone.render()
    assert dashboard["active_tab"] == "dashboard"
    assert dashboard["content"]["scans"] == 1

    vehicles = phone.open_tab("vehicles")
    assert vehicles["content"][0]["model"] == "adder"

    inventory = phone.open_tab("inventory")
    assert inventory["content"] == {"scanner_battery": 2}

    scanner = phone.open_tab("scanner")
    assert scanner["content"]["recent_scans"][0]["label"] == "adder"


def test_phone_rejects_unknown_tab():
    phone = PhoneApp(WainkCore())
    try:
        phone.open_tab("not-a-real-tab")
    except ValueError:
        pass
    else:
        raise AssertionError("unknown tabs must be rejected")
