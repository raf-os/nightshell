# pyright: reportUnusedCallResult=false
# pyright: reportUnusedVariable=false
#
from __future__ import annotations

import argparse
import importlib.util
import os
import re
import subprocess
import sys
from pathlib import Path

parser = argparse.ArgumentParser(
  prog="Nightshell config generator",
  description="Generates .h and .cpp files based on schemas defined in the ../schemas/ folder.",
  add_help=True,
)
parser.add_argument("-c", "--classname", type=str, required=True)
parser.add_argument("-i", "--input", action="append", type=Path)
parser.add_argument("-o", "--output", type=Path, help="Output path (REQUIRED)")
parser.add_argument(
  "-n", "--namespace", type=str, help="Namespace to wrap definitions (OPTIONAL)"
)
parser.add_argument(
  "-d", "--declarative", type=Path, help="Output path for QML declarations (OPTIONAL)"
)
parser.add_argument("--noclangd", help="Do not run clangd afterwards")
args = parser.parse_args()


def toLowerCamelCase(s: str) -> str:
  return s[:1].lower() + s[1:]


def toUpperCamelCase(s: str) -> str:
  return s[:1].upper() + s[1:]
