"""Check the lesson metadata and run the exact snippets published by MkDocs."""
from concurrent.futures import ThreadPoolExecutor
from contextlib import contextmanager
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "DOC"))
from course import DOCS, ROOT, SECTIONS, lessons


def build_commands():
    if shutil.which("gcc") and shutil.which("g++"):
        return {
            "c": ["gcc", "-std=c11", "-Wall", "-Wextra", "-pedantic"],
            "cpp": ["g++", "-std=c++17", "-Wall", "-Wextra", "-pedantic"],
        }
    if shutil.which("cl"):
        flags = ["cl", "/nologo", "/utf-8", "/W4", "/D_CRT_SECURE_NO_WARNINGS"]
        return {"c": flags + ["/std:c11"], "cpp": flags + ["/std:c++17", "/EHsc"]}
    sys.exit("Install gcc and g++ or use a Visual Studio Developer Command Prompt.")


def check_pages(pages):
    for section in SECTIONS:
        numbers = [p.number for p in pages if p.section == section]
        assert numbers and numbers == list(range(1, len(numbers) + 1)), (section, numbers)
    paths = [path for p in pages for path in p.sources.values()]
    assert len(paths) == len(set(paths)), "A program is used by multiple lessons"
    assert set(paths) == {p.relative_to(ROOT) for p in (ROOT / "examples").glob("*/main.*")}
    outline = (DOCS / "outline.md").read_text(encoding="utf-8")
    for page in pages:
        # Language links in the shared introductory table use the language name.
        caption = page.label if page.section == "basics" or page.number > 13 else SECTIONS[page.section]
        assert f"[{caption}]({page.uri})" in outline, f"Missing or stale outline entry: {page.uri}"
        for marker in ("<!-- demo -->", "<!-- examples -->", "写完再核对"):
            assert page.body.count(marker) == 1, (page.uri, marker)
        if page.number <= 5:  # The first five have interactive models in trace.js.
            continue
        if page.meta.get("diagram") == "recursion":
            assert len(page.sources) == 3
            for path in page.sources.values():
                program = (ROOT / path).read_text("utf-8")
                for statement in ("answer = sum_to(4)", "smaller = sum_to(n - 1)", "return n + smaller"):
                    assert program.count(statement) == 1, (path, statement)
            continue
        steps = page.meta["steps"]
        assert len(steps) >= 3, page.uri
        if page.section != "basics":
            source = (ROOT / page.sources[page.section]).read_text("utf-8").splitlines()
        previous = []
        for anchor, cards, note, *extra in steps:
            assert anchor and note, page.uri
            if isinstance(cards, dict):
                assert page.section == "c" and page.meta["diagram"] == page.slug, page.uri
                if "out" in cards:
                    assert page.meta["output"].startswith(cards["out"]), page.uri
                if page.slug == "pointer-array" and "start" in cards:
                    start, length = cards["start"], cards["length"]
                    assert 0 <= start <= start + length <= 4
                    if "total" in cards:
                        count = length if cards.get("done") else cards.get("i", -1) + 1
                        assert 0 <= count <= length
                        assert cards["total"] == sum([2, 5, 6, 7][start:start + count])
                if cards.get("phase") in ("write", "read"):
                    cells = cards["cells"]
                    if "i" in cards:
                        assert cells[cards["i"]] is not None
                    else:
                        assert None not in cells
            else:
                assert all("=" in c and c.strip("*").split("=", 1)[0] for c in cards.split("|")), (page.uri, cards)
            if extra:
                assert page.meta["diagram"] == "network" and len(extra) == 1
                path = extra[0]
                assert len(set(path)) == len(path)
                assert all(0 <= i < len(page.meta["nodes"]) for i in path)
                assert all([a, b] in page.meta["edges"] or [b, a] in page.meta["edges"]
                           for a, b in zip(path, path[1:])), (page.uri, path)
                assert [i for i, label in enumerate(anchor.split()) if label.startswith("*")] == path[-1:]
                assert previous == path or previous == path[:-1] or previous[:-1] == path, page.uri
                previous = path
            if page.section != "basics":
                assert sum(anchor in line for line in source) == 1, (page.uri, anchor)
            elif page.meta["diagram"] == "network":
                assert len(anchor.split()) == len(page.meta["nodes"]), (page.uri, anchor)
            elif page.meta["diagram"] == "grid":
                assert len({len(r.split()) for r in anchor.split(" / ")}) == 1, (page.uri, anchor)
        assert not previous, page.uri


@contextmanager
def build_directory():
    directory = tempfile.TemporaryDirectory()
    try:
        yield directory.name
    finally:
        # Windows may still hold a handle to demo.exe briefly after process exit.
        for attempt in range(6):
            try:
                directory.cleanup()
                break
            except PermissionError as error:
                if getattr(error, "winerror", None) != 32 or attempt == 5:
                    raise
                time.sleep(0.05 * 2**attempt)


def run_one(job):
    compilers, path, meta = job
    source = ROOT / path
    with build_directory() as tmp:
        if "recursion_start" in meta:
            variant = Path(tmp) / path.name
            code = source.read_text("utf-8").replace("answer = sum_to(4)", f"answer = sum_to({meta['recursion_start']})")
            variant.write_text(code, encoding="utf-8")
            source = variant
        if source.suffix == ".py":
            command = [sys.executable, "-X", "utf8", str(source)]
        else:
            compiler = compilers[source.suffix[1:]]
            name = "demo.exe" if os.name == "nt" else "demo"
            output = [f"/Fe{name}"] if compiler[0] == "cl" else ["-o", name]
            result = subprocess.run(compiler + [str(source)] + output, cwd=tmp, capture_output=True, timeout=60)
            if result.returncode:
                raise RuntimeError(f"{path}: {(result.stdout + result.stderr).decode(errors='replace')}")
            command = [str(Path(tmp) / name)]
        stdin = meta["stdin"] + "\n" if "stdin" in meta else ""
        actual = subprocess.run(command, cwd=tmp, input=stdin, capture_output=True, encoding="utf-8", timeout=8)
        expected = meta["output"] + "\n"
        if actual.returncode or actual.stdout != expected:
            raise AssertionError(f"{path}: expected {expected!r}, got {actual.stdout!r}, stderr {actual.stderr!r}")
    return path


def main():
    pages = list(lessons())
    check_pages(pages)
    compilers = build_commands()
    jobs = [(compilers, path, p.meta) for p in pages for path in p.sources.values()]
    variants = [(compilers, path, {"recursion_start": n, "output": expected})
                for p in pages if p.meta.get("diagram") == "recursion"
                for path in p.sources.values() for n, expected in [(0, "0"), (1, "1"), (2, "3")]]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for path in pool.map(run_one, jobs + variants):
            print("OK ", path.as_posix())
    print(f"Verified {len(pages)} lessons and {len(jobs)} programs plus {len(variants)} recursion variants.")


if __name__ == "__main__":
    main()
