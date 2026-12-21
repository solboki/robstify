#!/usr/bin/env python3
"""Maintains the translations of Robstify.

    python3 tools/translations.py             refresh and check
    python3 tools/translations.py import DIR  also fill untranslated strings
                                              from DIR/<code>.json files
                                              ({"source": "translation"})
    python3 tools/translations.py check       only verify, change nothing
                                              (no lupdate needed; used by CI)

The .ts files in translations/ are the reference: translators edit them.
Each run
  - brings them in line with the qsTr() and tr() strings of qml/ and src/
    (Qt's lupdate),
  - checks that every translation keeps the %1 placeholders and the HTML
    tags of its source,
  - rewrites python/car_texts.json, the texts the car service shows (they
    are listed in qml/CarTexts.qml).
The source language is British English. Needs lupdate (Qt 5 tools).
"""
import json
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NAME = "robstify"
# The languages Robstify ships, as its catalogues are named (see catalogue()
# in src/robstify.cpp for how one is chosen on the phone).
LANGS = ("ar bg bn ca cs da de el es et eu fa fi fr gl he hi hr hu id it ja ko lt lv ms nb nl "
         "pl pt ro ru sk sl sr sv sw th tr uk ur vi yue zh_HK zh_Hans zh_Hant").split()
CAR_CONTEXT = "CarTexts"
# Technical strings that are the same in every language.
UNTRANSLATED = ("[%1] %2",)
MARKS = re.compile(r"%\d+|</?[a-z]+>")


def lupdate():
    tool = shutil.which("lupdate") or shutil.which("lupdate-qt5") or "/usr/lib/qt5/bin/lupdate"
    sources = [str(ROOT / "qml"), str(ROOT / "src")]
    subprocess.run([tool, "-silent", "-no-obsolete", "-locations", "none",
                    "-source-language", "en_GB"] + sources
                   + ["-ts", str(ROOT / "translations" / (NAME + ".ts"))],
                   check=True, stderr=subprocess.DEVNULL)
    for lang in LANGS:
        ts = ROOT / "translations" / ("%s-%s.ts" % (NAME, lang))
        subprocess.run([tool, "-silent", "-no-obsolete", "-locations", "none",
                        "-source-language", "en_GB", "-target-language", lang]
                       + sources + ["-ts", str(ts)], check=True, stderr=subprocess.DEVNULL)


def main():
    table_dir = Path(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[1] == "import" else None
    check_only = len(sys.argv) > 1 and sys.argv[1] == "check"
    if not check_only:
        lupdate()
    problems, car, count = [], {}, 0
    for lang in LANGS:
        ts = ROOT / "translations" / ("%s-%s.ts" % (NAME, lang))
        tree = ET.parse(ts)
        given = {}
        if table_dir:
            for name in (lang, lang.replace("_", "-")):
                if (table_dir / (name + ".json")).exists():
                    given = json.loads((table_dir / (name + ".json")).read_text(encoding="utf-8"))
        # a string already translated on another screen is reused
        known = {}
        for message in tree.getroot().iter("message"):
            text = (message.find("translation").text or "").strip()
            if text:
                known.setdefault(message.find("source").text or "", message.find("translation").text)
        count = 0
        for context in tree.getroot().iter("context"):
            in_car = context.find("name").text == CAR_CONTEXT
            for message in context.iter("message"):
                source = message.find("source").text or ""
                translation = message.find("translation")
                if not source.strip():
                    continue
                count += 1
                if source in UNTRANSLATED:
                    translation.text = source
                if not (translation.text or "").strip():
                    translation.text = given.get(source) or known.get(source) or ""
                text = (translation.text or "").strip()
                if not text:
                    translation.set("type", "unfinished")
                    problems.append("%s: no translation for %r" % (lang, source))
                    continue
                translation.attrib.pop("type", None)
                if sorted(MARKS.findall(text)) != sorted(MARKS.findall(source)):
                    problems.append("%s: placeholder or tag lost in %r" % (lang, source))
                if in_car and text != source:
                    car.setdefault(lang, {})[source] = text
        if check_only:
            continue
        tree.write(ts, encoding="utf-8", xml_declaration=True)
        # ElementTree drops the doctype Qt's tools expect.
        text = ts.read_text(encoding="utf-8")
        if "<!DOCTYPE TS>" not in text:
            text = text.replace("?>\n", "?>\n<!DOCTYPE TS>\n", 1)
        ts.write_text(text if text.endswith("\n") else text + "\n", encoding="utf-8")

    car_file = ROOT / "python" / "car_texts.json"
    car_text = json.dumps(car, ensure_ascii=False, indent=1, sort_keys=True) + "\n"
    if not check_only:
        car_file.write_text(car_text, encoding="utf-8")
    elif not car_file.exists() or car_file.read_text(encoding="utf-8") != car_text:
        problems.append("python/car_texts.json is out of date: run tools/translations.py")

    print("%d languages, %d strings" % (len(LANGS), count))
    if problems:
        print("\n".join(problems[:40]))
        print("%d problems" % len(problems))
        sys.exit(1)


if __name__ == "__main__":
    main()
