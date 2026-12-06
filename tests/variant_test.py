"""Tests for pykd.numVariant.

Reference semantics (pykd 0.3.4.15): arithmetic is done by converting the value
to a Python int/float and applying the normal Python operation, so division
follows Python rules (true division -> float, floor division -> int).
"""

import pytest

import pykd


def test_construct_from_int():
    value = pykd.numVariant(42)
    assert int(value) == 42
    assert value.isInteger() is True
    assert str(value) == "42"


def test_construct_from_float():
    value = pykd.numVariant(1.0)
    assert float(value) == 1.0
    assert int(value) == 1
    assert value.isInteger() is False


def test_construct_from_bool():
    assert int(pykd.numVariant(True)) == 1
    assert bool(pykd.numVariant(True)) is True


def test_arithmetic():
    assert pykd.numVariant(2) + 3 == 5
    assert 3 + pykd.numVariant(2) == 5
    assert pykd.numVariant(5) - 3 == 2
    assert 5 - pykd.numVariant(3) == 2
    assert pykd.numVariant(4) * 3 == 12
    assert 3 * pykd.numVariant(4) == 12
    assert pykd.numVariant(5) / 2 == 2.5
    assert 5 / pykd.numVariant(2) == 2.5
    assert pykd.numVariant(5) // 2 == 2
    assert 5 // pykd.numVariant(2) == 2
    assert pykd.numVariant(5) % 2 == 1
    assert 5 % pykd.numVariant(2) == 1


def test_bit_operations():
    assert pykd.numVariant(1) << 3 == 8
    assert pykd.numVariant(8) >> 2 == 2
    assert pykd.numVariant(0b1100) & 0b1010 == 0b1000
    assert pykd.numVariant(0b1100) | 0b1010 == 0b1110
    assert pykd.numVariant(0b1100) ^ 0b1010 == 0b0110
    assert ~pykd.numVariant(0) == -1


def test_unary():
    assert -pykd.numVariant(5) == -5
    assert +pykd.numVariant(5) == 5


def test_comparisons():
    assert pykd.numVariant(5) == 5
    assert pykd.numVariant(5) != 4
    assert pykd.numVariant(5) > 4
    assert pykd.numVariant(5) >= 5
    assert pykd.numVariant(5) < 6
    assert pykd.numVariant(5) <= 5


def test_string_and_hex():
    assert str(pykd.numVariant(100)) == "100"
    assert hex(pykd.numVariant(100)) == "0x64"


def test_unsigned_64bit():
    value = pykd.numVariant(0xFFFFFFFFFFFFFFFF)
    assert int(value) == 0xFFFFFFFFFFFFFFFF


def test_overflow_is_rejected():
    with pytest.raises(OverflowError):
        pykd.numVariant(1 << 64)


def test_bad_argument_type_is_rejected():
    with pytest.raises(TypeError):
        pykd.numVariant("not a number")
