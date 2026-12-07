"""The README guard must reject missing rendered images but allow future captures."""

from pathlib import Path

from scripts.check_readme_images import check


def test_readme_image_guard(tmp_path: Path) -> None:
    readme = tmp_path / "README.md"
    readme.write_text(
        "![Rendered image](missing.png)\n"
        "<!-- ![Future GDS capture](not-yet-captured.png) -->\n",
        encoding="utf-8",
    )
    assert check(readme) == ["missing.png"]
    (tmp_path / "missing.png").write_bytes(b"test")
    assert check(readme) == []
