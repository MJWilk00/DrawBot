"""Copies the control page into the robot program, so the robot can serve it.

Usage: python3 tools/embed_page.py path/to/index.html
"""
import pathlib
import sys

page = pathlib.Path(sys.argv[1]).read_text(encoding="utf-8")
out = pathlib.Path(__file__).parent.parent / "firmware/DrawBot/src/esp32/PageHtml.h"
if ')DRAWBOT"' in page:
    sys.exit("The page contains the end marker used here; change the marker.")
out.write_text(
    "#pragma once\n// Made by tools/embed_page.py from the control page. Do not edit by hand.\n"
    '#include <Arduino.h>\n\nconst char kPageHtml[] PROGMEM = R"DRAWBOT(' + page + ')DRAWBOT";\n',
    encoding="utf-8")
print("Wrote", out)
