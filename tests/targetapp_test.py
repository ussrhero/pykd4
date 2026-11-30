"""The targetapp fixture must be available to the Python tests.

Two things are checked:

* the built debuggee and its PDB sit next to pykd.pyd (tests read symbols from
  targetapp.pdb and start the exe with pykd.startProcess);
* the headers stay in tests/targetapp/include, because source-compilation tests
  (pykd.getSymbolProviderFromSource and friends) need them at generation time.
"""

from pathlib import Path


def test_targetapp_executable(targetapp_exe: Path):
    assert targetapp_exe.suffix == ".exe"
    assert targetapp_exe.name == "targetapp.exe"


def test_targetapp_pdb(targetapp_pdb: Path):
    assert targetapp_pdb.suffix == ".pdb"
    assert targetapp_pdb.stat().st_size > 0


def test_targetapp_include_dir(targetapp_include: Path):
    assert (targetapp_include / "test" / "testfunc.h").is_file()
    assert (targetapp_include / "test" / "testvars.h").is_file()


def test_targetapp_sources(targetapp_source: Path):
    assert (targetapp_source / "targetapp.cpp").is_file()
    assert (targetapp_source / "testvars.cpp").is_file()
