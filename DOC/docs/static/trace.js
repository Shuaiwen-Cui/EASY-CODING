/* Each step records the statement, its result and a view of the relevant state.
 * Statements are matched in the lesson’s actual source file, not in a second code listing. */
(() => {
  "use strict";
  const sum = n => n * (n + 1) / 2;

  function blocks(done, current) {
    const columns = [1, 2, 3, 4].map(n => {
      const state = n === current ? "pending" : n <= done ? "counted" : "";
      const label = n === current ? "i = " + n : "+" + n;
      return '<div class="bar ' + state + '">' + "<i></i>".repeat(n) + '<span>' + label + '</span></div>';
    });
    return '<div class="blocks" role="img" aria-label="已完成 ' + done + ' 轮，共 ' +
      sum(done) + ' 条">' + columns.join("") + '</div>';
  }

  const root = document.querySelector(".trace[data-lesson]");
  if (!root) return;
  const lesson = root.dataset.lesson;
  const find = selector => root.querySelector(selector);
  const output = /print\(|printf\(|std::cout/;
  const field = (name, value, active) =>
    '<div class="slot' + (active ? ' selected' : '') + '"><span>' + name +
    '</span><b>' + (value ?? '—') + '</b></div>';
  const row = html => '<div class="diagram-row">' + html + '</div>';
  const step = (pattern, picture, note) => ({pattern, picture, note});

  const lessons = {
    variables: {
      title: "旧值和新值", option: "起始温度", values: [18, 20, 0], edit: /temp = 18/, result: start => `${start} ${start + 3}`,
      frames(start) {
        const pair = (a, b, focus, arrow) => row(field("temp", a, focus === 1) +
          '<strong class="connector">' + arrow + '</strong>' + field("previous", b, focus === 2));
        return [
          step(/temp = 18/, pair(start, null, 1, "·"), "给 temp 赋初值。"),
          step(/previous = temp/, pair(start, start, 2, "→"), "把 temp 的值 " + start + " 记到 previous。"),
          step(/temp = temp/, pair(start + 3, start, 1, "+3 ↶"), start + " + 3 得到 " + (start + 3) + "，只写回 temp。"),
          step(output, pair(start + 3, start, 0, "·"), "先打印 previous，再打印 temp。输出 " + start + " " + (start + 3) + "。"),
        ];
      }
    },
    conditions: {
      title: "条件分支", option: "温度", values: [30, 29, 31], edit: /temp = 30/, result: temp => temp >= 30 ? "Hot" : "Mild",
      frames(temp) {
        const hot = temp >= 30;
        const branch = ready => '<div class="fork"><div class="question">' + temp + ' >= 30 ?</div>' +
          '<div class="paths"><div class="' + (ready && hot ? 'chosen' : '') + '">↙ 成立<b>Hot</b></div>' +
          '<div class="' + (ready && !hot ? 'chosen' : '') + '">↘ 不成立<b>Mild</b></div></div></div>';
        return [
          step(/temp = 30/, branch(false), "读数为 " + temp + "℃。条件成立吗？"),
          step(/if /, branch(true), temp + " >= 30 " + (hot ? "成立，进入 if 分支。" : "不成立，跳到 else 分支。")),
          step(hot ? /Hot/ : /Mild/, branch(true), "输出 " + (hot ? "Hot" : "Mild") + "。另一条分支不会执行。"),
        ];
      }
    },
    loops: {
      title: "逐轮累加",
      frames() {
        const picture = (n, i) => '<div class="loop-stack"><div class="loop-sum">total = ' +
          sum(n) + '</div>' + blocks(n, i) + '</div>';
        const frames = [step(/total = 0/, picture(0, 0), "循环前，total 清零。")];
        for (let i = 1; i <= 4; i++) {
          frames.push(step(/for /, picture(i - 1, i), "第 " + i + " 轮刚开始，虚线内的 " + i + " 条还没计入总数。"));
          frames.push(step(/total = total/, picture(i, 0), sum(i - 1) + " + " + i + " = " + sum(i) + "。实心方块都已计入总数。"));
        }
        frames.push(step(/for /, picture(4, 0), "第 4 轮结束，退出循环。"));
        frames.push(step(output, picture(4, 0), "打印 total，输出 10。"));
        return frames;
      }
    },
    arrays: {
      title: "并列处理", option: "更新条件", values: [">", ">="], edit: /if /, result: op => op === ">" ? "2" : "4",
      frames(op) {
        const t = [-8, -3, -6, -3];
        let best = 0;
        const picture = i => '<div class="temperatures">' + t.map((value, k) =>
          '<div class="day' + (k === best ? ' selected' : '') + (k === i ? ' current' : '') + '">' +
          '<small>第 ' + (k + 1) + ' 天</small><b>' + value + '°</b><span>t[' + k + ']</span>' +
          '<strong>' + (k === best ? 'best' : '') + (k === i ? ' ↑i' : '') + '</strong></div>'
        ).join("") + '</div>';
        const result = [step(/best = 0/, picture(null), "暂选第 1 天，best 记下标 0。")];
        for (let i = 1; i < t.length; i++) {
          result.push(step(/for /, picture(i), "i = " + i + "，查看第 " + (i + 1) + " 天。"));
          const take = op === ">" ? t[i] > t[best] : t[i] >= t[best];
          result.push(step(/if /, picture(i), t[i] + " " + op + " " + t[best] +
            (take ? " 成立，下一步更新 best。" : " 不成立，保留第 " + (best + 1) + " 天。")));
          if (take) {
            best = i;
            result.push(step(/best = i/, picture(i), "best 记下了新的下标 " + i + "。"));
          }
        }
        result.push(step(output, picture(null), "下标 " + best + " 加 1，输出第 " + (best + 1) + " 天。"));
        return result;
      }
    },
    functions: {
      title: "调用与返回", option: "偏移量", values: [3, -2, 0], edit: /adjust\(raw/, result: offset => `18 ${18 + offset}`,
      frames(offset) {
        const answer = 18 + offset;
        const call = (local, corrected, text) => '<div class="call">' +
          '<div class="level"><span>调用处</span>' + field("raw", 18) + field("corrected", corrected, corrected != null) + '</div>' +
          '<div class="bridge">' + text + '</div>' +
          '<div class="level' + (local == null ? " sleeping" : "") + '"><span>adjust</span>' +
          field("reading", local, local != null) + field("offset", local == null ? null : offset) + '</div></div>';
        return [
          step(/raw = 18/, call(null, null, "等待调用"), "原始读数 raw 为 18。"),
          step(/adjust\(raw/, call(18, null, "↓ 传入两个数"), "传入 18 和 " + offset + "，调用处等待结果。"),
          step(/reading = reading/, call(answer, null, "函数执行中"), "局部变量 reading 变成 " + answer + "。外面的 raw 仍然是 18。"),
          step(/return reading/, call(answer, null, "↑ 返回 " + answer), "函数把 " + answer + " 返回到调用处。"),
          step(/adjust\(raw/, call(null, answer, "调用结束"), "corrected 接收返回值。局部变量的作用域结束。"),
          step(output, call(null, answer, "调用结束"), "打印原始读数和校正结果，输出 18 " + answer + "。"),
        ];
      }
    },
  };

  const withCode = root.dataset.section !== "basics";
  const sample = document.querySelector("#listing + .highlight pre code");
  const source = withCode ? sample.textContent.trimEnd().split("\n") : [];
  const escapeText = text => {
    const span = document.createElement("span");
    span.textContent = text;
    return span.innerHTML;
  };
  function stateCards(packed) {
    const cards = packed.split("|").map(part => {
      const split = part.indexOf("=");
      const active = part.startsWith("*");
      return field(escapeText(part.slice(active ? 1 : 0, split)),
        escapeText(part.slice(split + 1)), active);
    });
    return '<div class="state-cards">' + cards.join("") + '</div>';
  }

  // * marks the current value, ~ a completed step and ! an excluded item.
  function board(spec, text, path = []) {
    const token = value => ({
      state: ({"*":"active", "~":"done", "!":"omitted"})[value[0]] || "",
      label: escapeText(value.replace(/^[*~!]/, "")),
    });
    if (spec.diagram === "network") {
      const points = text.split(" ").map(token);
      const edges = spec.edges.map(([a,b]) => {
        const [x1,y1] = spec.nodes[a], [x2,y2] = spec.nodes[b];
        const active = path.some((v, i) => i &&
          ((path[i-1] === a && v === b) || (path[i-1] === b && v === a)));
        return '<line class="' + (active ? "call-path" : "") + '" x1="' + x1 + '" y1="' + y1 + '" x2="' + x2 + '" y2="' + y2 + '"/>';
      });
      const nodes = spec.nodes.map(([x,y],i) => {
        const {state, label} = points[i];
        return '<g transform="translate(' + x + ',' + y + ')" class="' + state +
          '"><circle r="16"/><text y="5">' + label + '</text></g>';
      });
      return '<svg class="network" viewBox="0 0 300 144">' + edges.join("") + nodes.join("") + '</svg>';
    }
    const type = ["strip","chain","stack","grid","bars"].includes(spec.diagram) ? spec.diagram : "strip";
    const rows = text.split(" / ").map(line => {
      const cells = line.split(" ").map(token).map(({state, label}) => {
        const style = type === "bars" ? ' style="--height:' + Number(label) + '"' : "";
        return '<span class="cell ' + state + '"' + style + '>' + label + '</span>';
      });
      return '<div class="board-row">' + cells.join("") + '</div>';
    });
    return '<div class="board board-' + type + '">' + rows.join("") + '</div>';
  }

  const spec = JSON.parse(root.dataset.model);
  const view = lessonDiagrams.views[spec.diagram];
  const isRecursion = spec.diagram === "recursion";
  const model = isRecursion ? lessonDiagrams.recursion : spec.steps ? {
    title: view?.title ?? (withCode ? "关键步骤" : "分步图解"),
    frames() {
      return spec.steps.map(([anchor, fields, note, path]) => {
        const picture = view ? view.draw(fields) : (withCode ? "" : board(spec, anchor, path)) + stateCards(fields);
        return step({test: text => text.includes(anchor)}, '<div class="trace-scene">' + picture + '</div>', note);
      });
    }
  } : lessons[lesson];
  root.innerHTML = `
    <div class="trace-top"><strong>${model.title}</strong><div class="trace-options"></div></div>
    <div class="diagram"></div>
    <div class="statement">
      <span class="line-number"></span><samp></samp>
      <button type="button" aria-controls="trace-code" aria-expanded="false">展开代码</button>
    </div>
    <div class="explain" aria-live="polite"></div>
    <div class="player">
      <button type="button" data-action="restart" aria-label="回到起点" title="回到起点">↺</button>
      <button type="button" data-action="prev">上一步</button>
      <button type="button" data-action="next">下一步</button>
      <input type="range" min="0" value="0" aria-label="执行进度">
      <span class="frame-count"></span>
      <button type="button" data-action="play">播放</button>
      <select aria-label="播放速度" class="speed"><option>0.5×</option><option selected>1×</option><option>2×</option></select>
    </div>
    <div id="trace-code" hidden></div>`;
  const choices = find(".trace-options");
  const start = find('[data-action="restart"]');
  const prev = find('[data-action="prev"]');
  const next = find('[data-action="next"]');
  const play = find('[data-action="play"]');
  const progress = find('input');
  const speed = find('.speed');
  const listing = find("#trace-code");
  const expand = find(".statement button");
  if (!withCode) find(".statement").remove();
  expand.onclick = () => {
    listing.hidden = !listing.hidden;
    expand.setAttribute("aria-expanded", String(!listing.hidden));
    expand.textContent = listing.hidden ? "展开代码" : "收起代码";
    followLine();
  };
  const initial = model.values?.[0];
  const requested = new URLSearchParams(location.search).get("demo");
  let variant = model.values?.find(value => String(value) === requested) ?? initial;
  let frames = model.frames(variant), index = 0, timer = null;

  // A variant changes one literal or operator. Locate it only on the edited
  // statement (e.g. leave the threshold in "if temp >= 30" untouched).
  function bindSample() {
    if (!model.values) return () => {};
    const links = [...document.querySelectorAll(".same-example")];
    const originals = links.map(link => link.getAttribute("href"));
    const result = document.querySelector(".example-result + .highlight code");
    // A shared lesson can have one source file in each language tab.
    const samples = [...document.querySelectorAll("article .get-source")].map(download => {
      const code = download.closest(".tabbed-block")?.querySelector("pre code") ?? sample;
      const lines = code.textContent.trimEnd().split("\n");
      let line = -1;
      for (const node of code.children) {
        if (node.tagName === "A") line++;
        else if (node.textContent === String(initial) && model.edit.test(lines[line])) {
          return {code, download, originalURL: download.getAttribute("href"), token: node};
        }
      }
    });
    const hint = document.createElement("p");
    hint.className = "variant-hint";
    const reset = document.createElement("button");
    reset.type = "button";
    reset.textContent = "恢复初值";
    reset.onclick = () => choose(initial);
    document.querySelector("#listing")?.after(hint);
    return () => {
      const changed = variant !== initial;
      links.forEach((link, i) => {
        const suffix = changed ? "?demo=" + encodeURIComponent(variant) : "";
        link.setAttribute("href", originals[i] + suffix);
      });
      if (!samples.length || samples.some(item => !item)) return;
      hint.hidden = !changed;
      const choice = isRecursion ? "n = " + variant : model.option + " " + variant;
      hint.replaceChildren(choice + "，代码和输出已同步。", reset);
      if (result) result.lastChild.textContent = model.result(variant) + "\n";
      for (const item of samples) {
        item.token.textContent = String(variant);
        if (item.blobURL) URL.revokeObjectURL(item.blobURL);
        item.blobURL = changed ? URL.createObjectURL(
          new Blob([item.code.textContent], {type:"text/plain;charset=utf-8"})
        ) : null;
        item.download.setAttribute("href", item.blobURL ?? item.originalURL);
      }
    };
  }
  const syncSample = bindSample();
  const stop = () => {
    clearInterval(timer);
    timer = null;
    play.textContent = "播放";
  };
  function followLine() {
    if (listing.hidden) return;
    const active = listing.querySelector(".executing");
    if (active) listing.scrollTop = active.offsetTop - (listing.clientHeight - active.offsetHeight) / 2;
  }
  function drawCode(frame) {
    const code = sample.textContent.trimEnd().split("\n");
    const line = source.findIndex(text => frame.pattern.test(text));
    find(".line-number").textContent = "L" + (line + 1);
    find(".statement samp").textContent = code[line].trimEnd();
    const rows = code.map((text, i) => {
      const item = document.createElement("span");
      item.dataset.line = i + 1;
      item.className = i === line ? "executing" : "";
      item.textContent = text + (i < code.length - 1 ? "\n" : "");
      return item;
    });
    listing.replaceChildren(...rows);
    followLine();
  }
  function draw() {
    const frame = frames[index];
    if (withCode) drawCode(frame);
    find(".diagram").innerHTML = frame.picture;
    find(".explain").textContent = frame.note;
    choices.querySelectorAll("button").forEach(button => {
      button.setAttribute("aria-pressed", String(button.textContent === String(variant)));
    });
    find(".frame-count").textContent = (index + 1) + " / " + frames.length;
    progress.max = frames.length - 1;
    progress.value = index;
    prev.disabled = start.disabled = index === 0;
    next.disabled = index === frames.length - 1;
    if (next.disabled) stop();
  }

  function choose(value) {
    stop();
    const last = index === frames.length - 1;
    variant = value;
    frames = model.frames(value);
    index = isRecursion ? 0 : last ? frames.length - 1 : Math.min(index, frames.length - 1);
    syncSample();
    draw();
  }

  if (model.values) {
    syncSample();
    choices.textContent = model.option;
    model.values.forEach(value => {
      const button = document.createElement("button");
      button.type = "button";
      button.textContent = value;
      button.onclick = () => choose(value);
      choices.appendChild(button);
    });
  }
  function go(i) {
    stop();
    index = i;
    draw();
  }
  const delay = view || isRecursion || spec.steps?.[0].length === 4 ? 4500 : 1700;
  function run() {
    stop();
    if (next.disabled) go(0);
    play.textContent = "暂停";
    timer = setInterval(() => { index++; draw(); }, delay / parseFloat(speed.value));
  }
  play.onclick = () => timer ? stop() : run();
  start.onclick = () => go(0);
  prev.onclick = () => go(index - 1);
  next.onclick = () => go(index + 1);
  progress.oninput = () => go(Number(progress.value));
  speed.onchange = () => { if (timer) run(); };
  document.addEventListener("visibilitychange", () => { if (document.hidden) stop(); });
  window.addEventListener("pageshow", draw);
  draw();
})();
