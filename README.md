# EASY-CODING

面向想重新练习独立编程的读者。网站使用 MkDocs Material，四个栏目都从各自第一章开始。全书共 137 章，附分步图解、动手练习和 200 个可独立运行的程序。

- [编程基础](DOC/docs/basics/variables.md)共 39 章，覆盖程序执行、数据结构、算法和五个综合练习。前 5 章链接同题的语言课，后 34 章各有三种语言实现。
- [C](DOC/docs/c/variables.md)共 32 章，从基本语法讲到指针、内存管理、模块拆分与传感器数据处理。
- [C++](DOC/docs/cpp/variables.md)共 33 章，包括容器、标准算法、类、资源管理与日志分析。
- [Python](DOC/docs/python/variables.md)共 33 章，包括对象引用、推导式、标准库与 CSV 数据汇总。

三门语言课各以 10 道 ACM 机考题收尾，练习输入输出、字符串拆分与查找、混合记录处理。可直接从 [C](DOC/docs/c/exam-pair.md)、[C++](DOC/docs/cpp/exam-pair.md) 或 [Python](DOC/docs/python/exam-pair.md) 开始，配有[练习文件](Exercise/README.md)和[本地自测](DOC/docs/run.md#exam)。

[课程大纲](DOC/docs/outline.md) · [运行指南](DOC/docs/run.md) · [语法速查](DOC/docs/reference.md) · [全部示例](examples/)

## 本地阅读

在项目根目录使用 Python 3.9 或更高版本安装站点依赖并启动预览。macOS 和 Linux 如有需要可将 `python` 换为 `python3`。

```sh
python -m pip install -r DOC/requirements.txt
python -m mkdocs serve -f DOC/mkdocs.yml
```

打开 [http://127.0.0.1:8765/](http://127.0.0.1:8765/)。装好依赖后也可在 Windows 双击 `preview.bat`，在 macOS 或 Linux 执行 `bash preview.sh`。

## 构建与检查

```sh
python -m mkdocs build --strict -f DOC/mkdocs.yml
python tests/check_examples.py
```

构建输出在 `DOC/site/`。站内运行指南可下载 `examples.zip`，包含源文件、需要时提供的标准输入以及预期输出。

源码放在 `examples/<课名>/main.py`、`main.c` 和 `main.cpp`。构建时 `DOC/course.py` 将这些文件插入课文并生成下载链接，分步图解在网站中显示。示例检查需要 GCC 和 G++，或在 Visual Studio 开发者终端中使用 MSVC。

## 维护章节

`DOC/docs/{basics,c,cpp,python}/` 中的 Markdown 文件按 YAML 的 `chapter` 排列。侧栏、页标题和搜索结果共用 Markdown 一级标题，写主题名即可，例如“指针”“内存扩容”。章号由构建脚本添加。`DOC/course.py` 负责组装侧栏、前后章链接与下载包。新增或改名时同步编辑 [课程大纲](DOC/docs/outline.md)。

- 机考题用 `exam` 指定自测题号，用 `<!-- sample -->` 插入样例和自测命令，三门语言共用 `examples/<课名>/exercise.yml` 中的样例、图解和测试数据。`cases` 每组依次写完整输入和预期输出，包含实际换行。练习文件放在 `Exercise/<语言>/机考专项/<两位题号>-<标题>/`。
- 保留 `<!-- demo -->` 与 `<!-- examples -->` 两个插入点。最初五章的交互模型在 `DOC/docs/static/trace.js` 中，递归的调用栈由 `DOC/docs/static/diagrams.js` 根据起点生成。其他课程使用 `steps` 逐帧描述。
- 语言课的一帧依次写源码中唯一的一段文字、状态格、解释。状态格用 `|` 分隔，星号标记当前变化的值。可参照 [C 的输入输出](DOC/docs/c/input.md)。[指针](DOC/docs/c/pointers.md)等五章将状态格改为一组命名字段，由 `diagrams.js` 绘制地址和内存。`data-lab` 用于放置独立试验，不会更改正文源码。
- 编程基础的第一项改为图中元素。空格分隔元素，` / ` 分行，`*` 高亮当前项，`~` 表示已处理，`!` 表示排除。网络图还可用第四项列出当前调用路径上的结点下标，从 0 开始编号，返回时去掉末项。可参照 [迷宫](DOC/docs/basics/maze.md)和[树](DOC/docs/basics/tree.md)。
- 基础课和语言课同名但题目不同时，用 `example` 指定 `examples/` 下的独立目录。有完整程序时，`output` 写入准确输出，需要键盘输入时另写 `stdin`。多行文本使用 YAML 的 `|-`，末尾的换行由构建与测试脚本添加。
