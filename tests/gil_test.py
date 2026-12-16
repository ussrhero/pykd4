"""Tests for GIL handling around blocking debugger calls."""

from __future__ import annotations

import threading
import time

import pykd


def _initialize():
    try:
        pykd.initialize()
    except pykd.DbgException:
        pass


def test_go_releases_gil(targetapp_exe):
    _initialize()
    # "multithread" starts four threads and only then hits __debugbreak(), so
    # go() blocks long enough for another Python thread to get scheduled.
    pykd.startProcess(f'"{targetapp_exe}" multithread')
    started = threading.Event()
    ran = threading.Event()

    def worker():
        started.wait()
        time.sleep(0.02)
        ran.set()

    thread = threading.Thread(target=worker, daemon=True)
    thread.start()
    started.set()
    try:
        pykd.go()
        assert ran.is_set(), "another Python thread did not run during pykd.go()"
    finally:
        try:
            pykd.killProcess()
        except Exception:  # noqa: BLE001 - cleanup best effort
            pass
