"""Check repository-local Markdown targets without requiring network access."""

from __future__ import annotations

import re
import sys
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]
LINK = re.compile(r"(?<!!)\[[^\]]+\]\(([^)]+)\)|!\[[^\]]*\]\(([^)]+)\)")
COMMENT = re.compile(r"<!--.*?-->", re.DOTALL)
SOURCES = [
    ROOT / "README.md",
    *sorted((ROOT / "docs").rglob("*.md")),
    *sorted((ROOT / "MiniSatFdir" / "Components").glob("*/docs/*.md")),
]


def main() -> int:
    failures: list[str] = []
    checked = 0
    for source in SOURCES:
        rendered = COMMENT.sub("", source.read_text(encoding="utf-8"))
        for match in LINK.finditer(rendered):
            raw = match.group(1) or match.group(2)
            target = unquote(raw.split("#", 1)[0].strip().strip("<>"))
            if not target or re.match(r"^[a-z][a-z0-9+.-]*:", target, re.I):
                continue
            checked += 1
            path = source.parent / target
            if not path.exists():
                failures.append(f"{source.relative_to(ROOT)}: {raw}")
    for failure in failures:
        print(f"Broken local link: {failure}", file=sys.stderr)
    print(f"Checked {checked} local Markdown links in {len(SOURCES)} files")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
