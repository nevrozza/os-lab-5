import math
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

p1, p2, lib1 = map(lambda x: Path(x).resolve(), sys.argv[1:4])
linked = int(sys.argv[4])


def run(program, commands, cwd=None):
    return subprocess.run([str(program)], input=commands, text=True, capture_output=True,
                          cwd=cwd or program.parent, timeout=15)


def check_output(result, expected):
    assert result.returncode == 0, result.stderr
    assert result.stdout.splitlines() == expected, (result.stdout, result.stderr)


# Linked program: both contracts, including the final partial integration step.
result = run(p1, '2 10\n2 -10\n2 0\n1 0 0.75 0.5\n')
assert result.returncode == 0, result.stderr
positive, negative, zero, integral = result.stdout.splitlines()
base = '1010' if linked == 1 else '101'
assert [positive, negative, zero] == [base, '-' + base, '0']
expected = 0.25 * math.sin(0.5)
if linked == 2:
    expected = 0.5 * math.sin(0.5) / 2 + 0.25 * (math.sin(0.5) + math.sin(0.75)) / 2
assert abs(float(integral) - expected) < 1e-6

# Dynamic program: both implementations, switch back and recover from invalid input.
result = run(p2, '2 10\n1 0 1 1\n0\n2 10\n1 0 1 1\n0\n1 0 1 0\n2 10\n')
assert result.returncode == 0, result.stderr
binary, left, ternary, trapezoid, binary_again = result.stdout.splitlines()
assert [binary, ternary, binary_again] == ['1010', '101', '1010']
assert float(left) == 0 and abs(float(trapezoid) - math.sin(1) / 2) < 1e-6
assert 'Error:' in result.stderr

with tempfile.TemporaryDirectory() as directory:
    d = Path(directory)
    exe = d / p2.name
    shutil.copy2(p2, exe)
    result = run(exe, '', d)
    assert result.returncode != 0 and ('dlopen' in result.stderr or 'LoadLibrary' in result.stderr)
    shutil.copy2(lib1, d / lib1.name)
    result = run(exe, '2 10\n0\n2 10\n', d)
    check_output(result, ['1010', '1010'])
    assert any(word in result.stderr for word in ('dlopen', 'LoadLibrary'))

print('All lab5 checks passed')
