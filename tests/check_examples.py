"""Check the lesson metadata and run the exact snippets published by MkDocs."""
import argparse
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
from course import DOCS, LANGUAGES, ROOT, SECTIONS, lessons


def build_commands(languages=("c", "cpp")):
    commands = {
        "c": ["gcc", "-std=c11", "-Wall", "-Wextra", "-pedantic"],
        "cpp": ["g++", "-std=c++17", "-Wall", "-Wextra", "-pedantic"],
    }
    if all(shutil.which(commands[lang][0]) for lang in languages):
        return commands
    if shutil.which("cl"):
        flags = ["cl", "/nologo", "/utf-8", "/W4", "/D_CRT_SECURE_NO_WARNINGS"]
        return {"c": flags + ["/std:c11"], "cpp": flags + ["/std:c++17", "/EHsc"]}
    required = "、".join(commands[lang][0] for lang in languages)
    sys.exit(f"请安装 {required}，或使用 Visual Studio 开发者命令提示符。")


def check_pages(pages):
    for section in SECTIONS:
        numbers = [p.number for p in pages if p.section == section]
        assert numbers and numbers == list(range(1, len(numbers) + 1)), (section, numbers)
        if section in LANGUAGES:
            exams = [p.exam for p in pages if p.section == section and p.exam]
            assert exams and exams == list(range(1, len(exams) + 1)), (section, exams)
    paths = [path for p in pages for path in p.sources.values()]
    assert len(paths) == len(set(paths)), "A program is used by multiple lessons"
    assert set(paths) == {p.relative_to(ROOT) for p in (ROOT / "examples").glob("*/main.*")}
    outline = (DOCS / "outline.md").read_text(encoding="utf-8")
    for page in pages:
        # Language links in the shared introductory table use the language name.
        caption = SECTIONS[page.section] if page.section in LANGUAGES and page.number <= 13 else page.label
        assert f"[{caption}]({page.uri})" in outline, f"Missing or stale outline entry: {page.uri}"
        for marker in ("<!-- demo -->", "<!-- examples -->", "<!-- sample -->" if page.exam else "写完再核对"):
            assert page.body.count(marker) == 1, (page.uri, marker)
        if page.exam:
            assert page.meta["stdin"] and page.meta["cases"], page.uri
            assert (ROOT / page.exercise_path()).is_file(), page.uri
        elif page.number <= 5:  # The introductory chapters have interactive models in trace.js.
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
        if page.section in LANGUAGES and not page.exam:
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
            if page.section in LANGUAGES and not page.exam:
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
        cases = [(stdin, meta["output"] + "\n"), *meta.get("cases", [])]
        for number, (data, expected) in enumerate(cases, 1):
            actual = subprocess.run(command, cwd=tmp, input=data, capture_output=True, encoding="utf-8",
                                    errors="replace", timeout=8)
            if actual.returncode or actual.stdout != expected:
                raise AssertionError(
                    f"{path} 第 {number} 组未通过\n输入 {data!r}\n预期 {expected!r}\n实际 {actual.stdout!r}"
                    f"\n退出码 {actual.returncode}\n{actual.stderr}"
                )
    return path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--exam", nargs=2, metavar=("LANG", "NUMBER"), help="自测机考练习，如 --exam cpp 6")
    args = parser.parse_args()
    pages = list(lessons())
    if args.exam:
        lang, number = args.exam
        if lang not in LANGUAGES:
            parser.error("语言选 c、cpp 或 python。")
        exams = {p.exam: p for p in pages if p.section == lang and p.exam}
        if not number.isdecimal() or int(number) not in exams:
            parser.error(f"题号选 1～{len(exams)}。")
        page = exams[int(number)]
        compilers = {} if lang == "python" else build_commands([lang])
        try:
            run_one((compilers, page.exercise_path(), page.meta))
        except subprocess.TimeoutExpired:
            sys.exit("编译或运行超时，请检查循环退出条件。")
        except (AssertionError, RuntimeError, OSError) as error:
            sys.exit(str(error))
        print(f"{page.label} · {LANGUAGES[lang]} 通过全部 {1 + len(page.meta['cases'])} 组测试。")
        return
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
