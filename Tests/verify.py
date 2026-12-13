"""Test tracked source with a host compiler. No hardware needed."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

os.chdir(Path(__file__).resolve().parents[1])
os.environ.setdefault("MPLBACKEND","Agg")
if not __debug__:
    raise SystemExit("Run Python without -O")
zig = shutil.which("zig")
with tempfile.TemporaryDirectory() as tmp:
    target = Path(tmp) / "check.exe"
    compiler = [zig,"c++","-nostdlib++"] if zig else ["g++"]
    subprocess.run(compiler + "-Wall -Wextra -Werror Tests/check.cpp -o".split() + [str(target)], check=True)
    data = subprocess.check_output([str(target)], text=True).splitlines()
    assert len(data)==501 and data[0]==Path('Results/response.csv').read_text().splitlines()[0]
    assert abs(float(data[-1].split(',')[1]))<0.1
    print("PASS controller assertions and 500 simulated samples")
