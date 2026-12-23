import importlib.util
from pathlib import Path
MODULE = Path(__file__).parents[1] / 'analyzer' / 'scan.py'
SPEC = importlib.util.spec_from_file_location('scan', MODULE)
scan = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(scan)

def test_classifies_source_and_headers():
    assert scan.classify(Path('main.cpp')) == 'c_cpp_source'
    assert scan.classify(Path('native_map.h')) == 'header'

def test_classifies_compiled_inputs():
    assert scan.classify(Path('trainer.asi')) == 'compiled_pc_plugin_not_directly_convertible'
    assert scan.classify(Path('script.ysc')) == 'compiled_gta_script_not_directly_convertible'

def test_classifies_assets():
    assert scan.classify(Path('car.yft')) == 'game_asset_not_script_source'
