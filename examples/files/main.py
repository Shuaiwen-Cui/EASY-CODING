from pathlib import Path
from tempfile import TemporaryDirectory

with TemporaryDirectory() as folder:
    path = Path(folder) / "notes.txt"
    path.write_text("north\nsouth\n", encoding="utf-8")
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()

print(len(lines), lines[0])
