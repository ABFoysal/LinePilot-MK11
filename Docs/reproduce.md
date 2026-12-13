# Reproduce the checks

[Project overview](../README.md)

Start in a disposable checkout at the repository root. Some examples regenerate tracked outputs.



Host tests use Python 3.12 and GCC or Zig 0.14.1. Install PlatformIO for the firmware build.

```powershell
python -m pip install -r requirements.txt
pio run -d Firmware
python Tests/verify.py
```

With wheels raised, use a 115200 baud terminal. Send `c` and sweep both surfaces for five seconds. Confirm READY after reset. Use `g` to start and `s` to stop.
