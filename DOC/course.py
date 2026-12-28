"""Build the navigation, diagrams and downloads from the lesson files."""
from html import escape
from io import BytesIO
import json
import re
from pathlib import Path
from textwrap import indent
from zipfile import ZIP_DEFLATED, ZipFile

from mkdocs.structure.files import File
from mkdocs.utils.meta import get_data

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "DOC" / "docs"
LANGUAGES = {"c": "C", "cpp": "C++", "python": "Python"}
SECTIONS = {"basics": "编程基础", **LANGUAGES}
EXTENSIONS = {"c": "c", "cpp": "cpp", "python": "py"}
GROUPS = {
    "basics": {6: "基础语法", 14: "数据结构", 23: "常用算法", 35: "综合练习"},
    "c": {6: "基础语法", 15: "指针与内存", 20: "编程实践"},
    "cpp": {6: "基础语法", 14: "容器与算法", 21: "类与对象"},
    "python": {6: "基础语法", 14: "对象与容器", 19: "标准库与实践"},
}


class Lesson:
    def __init__(self, path):
        self.uri = path.relative_to(DOCS).as_posix()
        self.section, self.slug = path.parent.name, path.stem
        self.body, self.meta = get_data(path.read_text(encoding="utf-8"))
        if "chapter" not in self.meta or not self.body.startswith("# "):
            raise ValueError(f"{self.uri}: missing chapter metadata or heading")
        self.number = self.meta["chapter"]
        self.title = self.body.splitlines()[0][2:]
        self.label = f"{self.number:02} {self.title}"
        self.sources = {}
        if "output" in self.meta:
            languages = LANGUAGES if self.section == "basics" else [self.section]
            for lang in languages:
                name = f"main.{EXTENSIONS[lang]}"
                self.sources[lang] = Path("examples", self.meta.get("example", self.slug), name)


def lessons():
    for section in SECTIONS:
        pages = (Lesson(path) for path in (DOCS / section).glob("*.md"))
        yield from sorted(pages, key=lambda page: page.number)


def navigation(pages):
    nav = []
    for section, name in SECTIONS.items():
        items = group = []
        for page in pages:
            if page.section != section:
                continue
            if page.number in GROUPS[section]:
                group = []
                items.append({GROUPS[section][page.number]: group})
            group.append({page.label: page.uri})
        if section == "basics":
            items.append({"资料": [
                {"课程大纲": "outline.md"}, {"运行指南": "run.md"}, {"语法速查": "reference.md"},
            ]})
        nav.append({name: items})
    return nav


def on_files(files, config):
    pages = list(lessons())
    config.nav = navigation(pages)
    # Keep the lesson beside its siblings in the source tree, but serve it at /.
    files.get_file_from_path("basics/variables.md").dest_uri = "index.html"
    for directory, target in {
        "basics": "../",
        "basics/variables": "../../",
        **{language: "variables/" for language in LANGUAGES},
    }.items():
        redirect = (
            '<!doctype html><html lang="zh"><meta charset="utf-8">'
            f'<meta http-equiv="refresh" content="0;url={target}">'
            f'<title>EASY-CODING</title><a href="{target}">进入第一章</a></html>'
        )
        files.append(File.generated(config, f"{directory}/index.html", content=redirect))

    # Package the same source and test data used in the lessons for offline practice.
    data = BytesIO()
    with ZipFile(data, "w", compression=ZIP_DEFLATED) as archive:
        for page in pages:
            files.get_file_from_path(page.uri).lesson = page
            for lang, path in page.sources.items():
                files.append(File.generated(config, path.as_posix(), abs_src_path=str(ROOT / path)))
                part = "basics" if page.section == "basics" else "lessons"
                folder = f"{lang}/{part}/{page.number:02}-{page.slug}"
                archive.write(ROOT / path, f"{folder}/{path.name}")
                archive.writestr(f"{folder}/output.txt", page.meta["output"] + "\n")
                if "stdin" in page.meta:
                    archive.writestr(f"{folder}/input.txt", page.meta["stdin"] + "\n")
    files.append(File.generated(config, "examples.zip", content=data.getvalue()))
    return files


def on_nav(nav, **kwargs):
    nav.homepage = nav.pages[0]
    # Leave the previous/next buttons connected across groups within a course.
    for page in nav.pages:
        for direction in ("previous_page", "next_page"):
            other = getattr(page, direction)
            if other and Path(other.file.src_uri).parent != Path(page.file.src_uri).parent:
                setattr(page, direction, None)
    return nav


def lesson_code(lesson):
    if not lesson.sources:
        links = "　 / 　".join(
            f"[{name}](../{key}/{lesson.slug}.md){{ .same-example }}" for key, name in LANGUAGES.items()
        )
        return f"**示例代码**　{links}"

    parts = ["## 完整代码 { #listing }"]
    for lang, path in lesson.sources.items():
        source = (ROOT / path).read_text(encoding="utf-8").rstrip()
        code = (
            f'~~~{lang} title="{path.name}"\n{source}\n~~~\n\n'
            f'[下载 {path.name}](../{path.as_posix()}){{ download="{path.name}" .get-source }}'
        )
        if len(lesson.sources) > 1:
            code = f'=== "{LANGUAGES[lang]}"\n\n' + indent(code, "    ")
        parts.append(code)

    if "stdin" in lesson.meta:
        parts.append(f'**示例输入**　运行后粘贴到终端，按回车。\n\n~~~text\n{lesson.meta["stdin"]}\n~~~')
    parts.append(f'**示例输出**\n{{ .example-result }}\n\n~~~text\n{lesson.meta["output"]}\n~~~')
    resources = ["[运行指南](../run.md)", "[语法速查](../reference.md)", "[课程大纲](../outline.md)"]
    if lesson.section != "basics" and (DOCS / "basics" / f"{lesson.slug}.md").exists():
        resources.insert(0, f"[概念回顾](../basics/{lesson.slug}.md){{ .same-example }}")
    if lesson.section == "basics" and "example" in lesson.meta:
        links = "　/　".join(f"[{name}](../{lang}/{lesson.slug}.md)" for lang, name in LANGUAGES.items())
        parts.append(f"**同类练习**　{links}")
    parts.append("　".join(resources) + "\n{ .lesson-links }")
    return "\n\n".join(parts)


def on_page_markdown(markdown, page, **kwargs):
    lesson = getattr(page.file, "lesson", None)
    if not lesson:
        return markdown
    page.meta["title"] = f"{SECTIONS[lesson.section]} · {lesson.label}"
    markdown = markdown.replace(f"# {lesson.title}\n", f"# {lesson.label} {{ #{lesson.number} }}\n", 1)
    data = {key: lesson.meta[key] for key in ("diagram", "steps", "nodes", "edges") if key in lesson.meta}
    model = escape(json.dumps(data, ensure_ascii=False))
    trace = (
        f'<section class="trace" data-lesson="{lesson.slug}" data-section="{lesson.section}" '
        f'data-model="{model}" data-search-exclude aria-label="{escape(lesson.title)}">'
        '<noscript>开启 JavaScript 可以逐步查看图解。</noscript></section>'
    )
    return markdown.replace("<!-- demo -->", trace).replace("<!-- examples -->", lesson_code(lesson))


def on_page_content(html, page, **kwargs):
    # Material indexes the rendered h1. Include the course for search results
    # and screen readers, keeping chapter anchors and compact headings intact.
    lesson = getattr(page.file, "lesson", None)
    if not lesson:
        return html
    section = escape(SECTIONS[lesson.section])
    prefix = f'<span class="course-name">{section} · </span>'
    return re.sub(r"(<h1\b[^>]*>)", r"\1" + prefix, html, count=1)
