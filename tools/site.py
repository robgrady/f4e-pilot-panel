"""Validate workshop links and make the static Pages site with two downloads."""
import csv
import hashlib
from html.parser import HTMLParser
from pathlib import Path
import shutil
from urllib.parse import unquote, urlsplit
import zipfile

root = Path(__file__).resolve().parents[1]
src = root / "Workshop"
out = root / "dist"


class Links(HTMLParser):
    def handle_starttag(self, tag, attrs):
        for key, value in attrs:
            if key not in ("href", "src") or not value:
                continue
            url = urlsplit(value)
            if url.scheme or not url.path:
                continue
            p = (page.parent / unquote(url.path)).resolve()
            assert p.is_relative_to(src) and p.is_file(), (page, value)


for page in src.rglob("*.html"):
    Links().feed(page.read_text(encoding="utf-8"))
with (src / "Print/Slice results.csv").open(encoding="utf-8-sig") as fh:
    checks = list(csv.DictReader(fh))
    assert len(checks) == 45
    for row in checks:
        path = src / "Print" / row["Folder"] / row["File"]
        assert hashlib.sha256(path.read_bytes()).hexdigest() == row["SHA256"], path
        assert int(row["Exit"]) == 0 and int(row["Layers"]) > 0

# Keep the source tree, local build tools and dependencies out of Pages.
if out.exists():
    raise SystemExit("Use a clean build folder. Move the existing dist folder before running again.")
shutil.copytree(src, out, ignore=shutil.ignore_patterns(".*", "__pycache__", "*.pyc"))
paths = sorted(f.relative_to(out) for f in out.rglob("*") if f.is_file())
shutil.copyfile(out / "Panel viewer.html", out / "index.html")
shop = [f for f in paths if f.parts[0] in {
    "Print", "Reference", "Rig firmware", "Schedules", "Start here.pdf", "Pad maps.pdf",
    "Quote request.txt", "Verification.txt"
} and f.name not in {"Breadboard test.csv", "Panel atlas.pdf"} and f.suffix != ".html"]
assert len(shop) > 100 and not any(f.suffix == ".xlsx" for f in shop)
for name, files in [("P04-Workshop", paths), ("P04-Shop", shop)]:
    archive = out / (name + ".zip")
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED, compresslevel=5) as z:
        for path in files:
            z.write(out / path, name + "/" + path.as_posix())
    with zipfile.ZipFile(archive) as z:
        assert not z.testzip() and len(z.namelist()) == len(files)
    print(archive.name, len(files), "files")

