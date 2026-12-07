"""Fail when a rendered README image points to a missing local file."""

from __future__ import annotations

import re
import sys
from pathlib import Path
from urllib.parse import unquote, urlparse

ROOT = Path(__file__).resolve().parents[1]
README = ROOT / "README.md"
COMMENT = re.compile(r"<!--.*?-->", re.DOTALL)
MARKDOWN_IMAGE = re.compile(r"!\[([^\]]*)\]\((<[^>]+>|[^\s)]+)")
HTML_IMAGE = re.compile(r"<img\b[^>]*\bsrc=[\"']([^\"']+)[\"'][^>]*>", re.IGNORECASE)


def check(readme: Path) -> list[str]:
    rendered = COMMENT.sub("", readme.read_text(encoding="utf-8"))
    targets = [match.group(2) for match in MARKDOWN_IMAGE.finditer(rendered)]
    targets += [match.group(1) for match in HTML_IMAGE.finditer(rendered)]
    failures: list[str] = []
    for raw in targets:
        target = unquote(raw.strip("<>").split("#", 1)[0])
        if urlparse(target).scheme or target.startswith("//"):
            continue
        path = (ROOT / target.lstrip("/")) if target.startswith("/") else readme.parent / target
        if not path.is_file():
            failures.append(raw)
    return failures


def main() -> int:
    failures = check(README)
    for target in failures:
        print(f"Missing README image: {target}", file=sys.stderr)
    print(f"README image check: {len(failures)} missing")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
