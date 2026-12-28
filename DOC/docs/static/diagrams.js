/* Address diagrams show object lifetimes, not numerical machine addresses. */
const lessonDiagrams = (() => {
  "use strict";
  const text = value => String(value).replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
  const band = (caption, graphic) => `<div class="lesson-figure"><div class="fig-caption">${text(caption)}</div>${graphic}</div>`;
  const box = (label, value, active, flag = "") =>
    `<div class="mem-box ${active ? "lit" : ""} ${flag}"><small>${text(label)}</small><b>${text(value)}</b></div>`;
  const arrow = (on = true) => `<span class="mem-arrow" aria-hidden="true">${on ? "⟶" : ""}</span>`;

  function pointer({p, reading, before, focus, out}) {
    const x = p === "B" ? before : reading;
    const caption = out ? "输出  " + out : p ? `p = ${p}　·　*p = ${x}` : "先给整数 reading 赋值";
    const left = box("int *p", p ?? "—", focus === "p", !p ? "pending" : "");
    const a = box("A · reading", reading, focus === "reading");
    const b = box("B · before", before ?? "—", focus === "before", before == null ? "pending" : "");
    return band(caption, `<div class="address-map ${p === "B" ? "point-b" : ""}">
      <div class="address-source">${left}${arrow(Boolean(p))}</div>
      <div class="address-a">${a}</div><div class="address-b">${b}</div>
    </div>`);
  }

  const values = [2, 5, 6, 7];
  function arrayView({start, length, i, size, total, out, done}) {
    const range = start != null;
    const valid = !range || length <= values.length - start;
    let caption = "values　·　原数组";
    if (size) caption = "length = 4　·　共 4 项";
    if (range) caption = `sum(values${start ? " + " + start : ""}, ${length})`;
    if (out) caption = "输出  " + out;
    const cells = values.map((v, j) => {
      const local = j - start;
      const inside = range && valid && local >= 0 && local < length;
      const active = inside && i === local;
      const below = inside ? `data[${local}]` : "";
      return `<div class="mem-index ${inside ? "in-range" : ""}">
        <small>[${j}]</small>${box("",v,active)}
        <strong>${j === start ? "↑" : ""}</strong><small>${below}</small></div>`;
    });
    let detail = "每格存一个 int";
    if (range) {
      if (!valid) detail = `剩 ${values.length-start} 项，不能读取 ${length} 项`;
      else if (done) detail = `返回 ${total}`;
      else if (total != null) detail = `${i != null ? "i = " + i + "　·　" : ""}total = ${total}`;
      else detail = `从下标 ${start} 开始，读取 ${length} 项`;
    }
    if (start === values.length) detail = "起点在最后一项之后　·　" + detail;
    if (out) detail = "all = 20　·　part = 11";
    return band(caption, `<div class="array-map">${cells.join("")}</div>
      <div class="fig-detail ${valid ? "" : "invalid"}">${text(detail)}</div>`);
  }

  function argumentsView({boxes, loose, live, focus, out, targets, writing}) {
    const [full, rest] = targets ?? ["boxes","loose"];
    const active = writing ?? (focus === "boxes" ? "full" : focus === "loose" ? "rest" : "");
    const pointerBox = (name, dest) =>
      box("int *" + name, live ? "&" + dest : "—", active === name, live ? "" : "pending");
    // With both pointers aimed at the same integer, separate the two arrowheads.
    const wire = (name, from, dest) => {
      const to = (dest === "boxes" ? 47 : 153) + (full === rest ? (name === "full" ? -10 : 10) : 0);
      return `<g class="${!active || active === name ? 'selected' : ''}">
        <path d="M0 ${from} C65 ${from},35 ${to},84 ${to}"/>
        <polygon points="83,${to-6} 99,${to} 83,${to+6}"/></g>`;
    };
    const lines = live ? wire("full",47,full) + wire("rest",153,rest) : "";
    const caption = targets ? `pack(20, 6, &${full}, &${rest});` :
      out ? "输出  " + out : focus === "boxes" ? "20 / 6 = 3" :
      focus === "loose" ? "20 % 6 = 2" : live ? "传入两个地址" : "准备两个接收结果的变量";
    return band(caption, `<div class="arguments-map">
      <small>pack · ${live ? "执行中" : out ? "已返回" : "尚未调用"}</small><span></span><small>main · 接收结果</small>
      ${pointerBox("full",full)}<div class="wires"><svg viewBox="0 0 100 200" preserveAspectRatio="none" aria-hidden="true">${lines}</svg></div>
      ${box("int boxes",boxes,focus === "boxes")}
      ${pointerBox("rest",rest)}${box("int loose",loose,focus === "loose")}</div>`);
  }

  function allocation({phase, block, cells, i, out, failed, stage}, resize) {
    const freed = phase === "free";
    const newBlock = resize && phase !== "old" && !failed;
    const adopted = ["adopt","write","read"].includes(phase);
    const ref = (name, value) => {
      const expired = value === "失效";
      const live = value === block && Boolean(block) && !freed;
      return `<div class="heap-ref">${box(name, value, live, expired ? "expired" : live ? "" : "pending")}${arrow(live)}</div>`;
    };
    let pointers;
    if (resize) {
      const data = freed || (newBlock && !adopted) ? "失效" : block;
      const grown = failed ? "NULL" : freed ? "失效" : phase === "old" ? "—" : block;
      pointers = ref("data", data) + ref("grown", grown);
    } else {
      pointers = ref("squares", freed ? "失效" : failed ? "NULL" : block ?? "—");
    }
    const status = {
      plan: "尚未申请", fail: "申请失败", allocate: "申请成功", check: "检查返回值", old: "扩容前",
      result: failed ? "申请失败" : block === "A" ? "原址扩容成功" : "搬迁成功",
      adopt: "已接收新地址", write: "写入 [" + i + "]", read: "读取", free: "已释放",
    };
    const caption = out ? `${status[phase]}　·　输出 ${out}` : status[phase];
    const heading = stage ? stage + (i == null ? "" : `　·　试读 [${i}]`) : caption;
    let body;
    if (freed || !cells) {
      body = `<div class="heap-block ${freed ? "expired" : "pending"}">${freed ? "已归还，不能再访问" : failed ? "没有拿到空间" : "计划申请 3 个整数"}</div>`;
    } else {
      const items = cells.map((value, k) => box("[" + k + "]",value ?? "?",i === k,value == null ? "pending" : ""));
      const count = cells.filter(v => v != null).length;
      body = `<div class="heap-block"><div>动态空间 ${text(block)}</div>
        <div class="heap-items">${items.join("")}</div>
        <small>容量 ${cells.length}　·　已写入 ${count} 项</small></div>`;
    }
    return band(heading, `<div class="heap-map"><div class="heap-refs">${pointers}</div>${body}</div>`);
  }

  const views = {
    pointers: {title:"地址与整数", draw:pointer},
    "pointer-array": {title:"读取范围", draw:arrayView},
    "pointer-args": {title:"写回结果", draw:argumentsView},
    memory: {title:"动态内存", draw:state => allocation(state, false)},
    resize: {title:"扩容演示", draw:state => allocation(state, true)}
  };

  // Each call enters once and returns once. A waiting caller keeps its n.
  const recursion = {
    title: "调用栈", option: "起点 n", values: [4, 2, 1, 0],
    edit: /answer = sum_to\(4\)/, result: n => String(n * (n + 1) / 2),
    frames(start) {
      const frames = [];
      const stack = [];
      const returned = [];
      function snapshot(phase, statement, note, value) {
        const rows = stack.slice().reverse().map((n, index) => {
          const now = index === 0;
          const returning = now && value != null;
          const action = returning ? n === 0 ? "0" : `${n} + ${value - n} = ${value}` : n + " + ?";
          return `<div class="call-frame ${now ? "lit" : ""}">
            <b>sum_to(${n})</b><small>${now ? phase : "等待"}</small><b>${action}</b></div>`;
        });
        // Keep every call at a fixed height. Dashed rows are outside the stack.
        const guide = Array.from({length:start + 1 - stack.length}, (_, n) =>
          `<div class="call-guide"><b>sum_to(${n})</b>
            <small>${returned[n] == null ? "未调用" : "已返回"}</small><b>${returned[n] ?? "—"}</b></div>`);
        const picture = `<div class="call-map">
          <div class="stack-info"><span>实线在栈内，栈顶在上</span><strong>${stack.length} 层</strong></div>
          <div class="call-frames">${guide.join("")}${rows.join("")}</div>
          <div class="stack-result">调用处　answer = ${stack.length ? "?" : value}</div>
          <samp>${statement}</samp>
        </div>`;
        frames.push({picture,note});
      }
      for (let n = start; n > 0; n--) {
        stack.push(n);
        snapshot("调用", "smaller = sum_to(n - 1)",
          `调用 sum_to(${n-1})。本层保留 n = ${n}，等结果回来再加。`);
      }
      stack.push(0);
      snapshot("出口", "return 0", start ?
        "到达出口，返回 0 给 sum_to(1)。" :
        "起点就是出口，直接返回 0。", 0);
      returned[stack.pop()] = 0;
      let result = 0;
      while (stack.length) {
        const n = stack[stack.length - 1];
        const smaller = result;
        result += n;
        snapshot("返回", "return n + smaller",
          `smaller 收到 ${smaller}。把 ${n} + ${smaller} 的结果 ${result} 返回给${n < start ? " sum_to(" + (n + 1) + ")" : "调用处"}。`, result);
        returned[stack.pop()] = result;
      }
      snapshot("完成", "打印 " + result, `共调用 ${start+1} 次，加了 ${start} 次，打印 ${result}。`, result);
      return frames;
    }
  };

  // Practice panels change only the illustrated experiment, not the source program.
  function controls(root, name, title, options, onChange) {
    const group = document.createElement("div");
    group.className = "lab-controls";
    group.setAttribute("role", "group");
    group.setAttribute("aria-label", name);
    if (title) {
      const heading = document.createElement("span");
      heading.textContent = title;
      group.append(heading);
    }
    const buttons = options.map(label => {
      const button = document.createElement("button");
      button.type = "button";
      button.textContent = label;
      button.onclick = () => onChange(label);
      group.append(button);
      return button;
    });
    root.append(group);
    return value => buttons.forEach((button, i) =>
      button.setAttribute("aria-pressed", String(options[i] === value)));
  }

  function practice(root) {
    const mode = root.dataset.lab;
    const title = {pointer:"改指向，再写值",slice:"数组边界",pack:"写入位置",memory:"读取检查",resize:"扩容结果"}[mode];
    root.innerHTML = `<div class="trace-top"><strong>${title}</strong><span>试一试</span></div>
      <div class="lab-choices"></div><div class="diagram"></div>
      <div class="lab-actions"></div><div class="explain" aria-live="polite"></div>`;
    const area = root.querySelector(".lab-choices");
    const actions = root.querySelector(".lab-actions");
    const show = (html, note) => {
      root.querySelector(".diagram").innerHTML = html;
      root.querySelector(".explain").textContent = note;
    };
    if (mode === "pointer") {
      const a = "p = &reading;", b = "p = &before;";
      let selected = a, wrote = false;
      const mark = controls(area,"选择地址","",[a,b], value => {
        selected = value;
        draw();
      });
      const write = "*p = before + 3;";
      controls(actions,"指针操作","",[write,"重置"], value => {
        wrote = value === write;
        if (!wrote) selected = a;
        draw();
      });
      const run = actions.querySelector("button");
      function draw() {
        const name = selected === a ? "reading" : "before";
        const state = {p: selected === a ? "A" : "B",before:18,reading:18,focus:wrote ? name : "p"};
        if (wrote) state[name] = 21;
        mark(selected);
        area.querySelectorAll("button").forEach(button => button.disabled = wrote);
        run.disabled = wrote;
        show(pointer(state), wrote ?
          `只改了 ${name}。打印 reading、before、*p 得到 ${state.reading} ${state.before} 21。` :
          `p 指向 ${name}。写入后，哪一格会变成 21？`);
      }
      draw();
    } else if (mode === "slice") {
      let start = 1, length = 2;
      const positions = [0,1,2,3,4];
      const selectStart = controls(area,"起点下标","起点", positions, value => {start=value;draw();});
      const selectLength = controls(area,"读取项数","长度", positions, value => {length=value;draw();});
      function draw() {
        selectStart(start);
        selectLength(length);
        const room = values.length - start;
        const valid = length <= room;
        const picked = valid ? values.slice(start,start+length) : [];
        const total = picked.reduce((a,b) => a+b, 0);
        const note = !valid ? `最多可读 ${room} 项。已拦截越界访问 values[4]。` :
          !length ? "长度为 0，不读任何元素。" :
          `读取 ${picked.join("、")}，和为 ${total}。原数组不变。`;
        show(arrayView({start,length,total,done:valid}),note);
      }
      draw();
    } else if (mode === "pack") {
      const cases = {原顺序:["boxes","loose"], 交换地址:["loose","boxes"], 同一地址:["boxes","boxes"]};
      let choice = "原顺序", step = 0;
      const mark = controls(area,"传入的两个地址","",Object.keys(cases),value => {
        choice = value;
        step = 0;
        draw();
      });
      controls(actions,"依次写入商和余数","",["写商","重置"],value => {
        step = value === "重置" ? 0 : step + 1;
        draw();
      });
      const next = actions.querySelector("button");
      function draw() {
        mark(choice);
        const targets = cases[choice];
        const [first, second] = targets;
        const state = {boxes:0, loose:0, live:true, targets, writing:["","full","rest"][step], focus:targets[step-1]};
        if (step >= 1) state[first] = 3;
        if (step === 2) state[second] = 2;
        const last = first === second ? "3 被覆盖，loose 仍为 0。" : "";
        const notes = [
          "先看 full 指向谁。哪一格会变成 3？",
          `*full 把 3 写入 ${first}。写余数时会覆盖它吗？`,
          `*rest 把 2 写入 ${second}。${last}输出为 ${state.boxes} ${state.loose}。`
        ];
        next.textContent = ["写商 · *full = 3;","写余数 · *rest = 2;","写入完成"][step];
        next.disabled = step === 2;
        show(argumentsView(state),notes[step]);
      }
      draw();
    } else if (mode === "memory") {
      const stages = {
        "刚申请": {phase:"allocate", block:"A", cells:[null,null,null]},
        "写好一项": {phase:"write", block:"A", cells:[1,null,null]},
        "全部写好": {phase:"write", block:"A", cells:[1,4,9]},
        "已释放": {phase:"free"},
        "申请失败": {phase:"fail", failed:true},
      };
      let stage = "写好一项", index = null;
      const mark = controls(area,"选择内存状态","",Object.keys(stages),value => {
        stage = value;
        index = null;
        draw();
      });
      const read = controls(actions,"尝试读取","读取下标",[0,1,2,3],value => {
        index = value;
        draw();
      });
      function draw() {
        mark(stage);
        read(index);
        const state = stages[stage];
        const expr = `squares[${index}]`;
        let note;
        if (index == null) note = "选择下标，检查这一格能否读取。";
        else if (state.failed) note = "申请失败。squares 为空指针，不能读取。";
        else if (!state.cells) note = "空间已释放，不能再通过 squares 读取。";
        else if (index >= state.cells.length) note = `${expr} 越界。有效下标只有 0、1、2。`;
        else if (state.cells[index] == null) note = `${expr} 在范围内，但未初始化。先写入再读取。`;
        else note = `可以读取。${expr} 的值为 ${state.cells[index]}。`;
        show(allocation({...state, stage, i:index},false),note);
      }
      draw();
    } else if (mode === "resize") {
      const options = ["原址成功","搬迁成功","申请失败"];
      let modeIndex = 0, step = 0;
      const mark = controls(area,"选择模拟结果","",options,value => {
        modeIndex = options.indexOf(value);
        step = 0;
        draw();
      });
      controls(actions,"继续模拟","",["下一步","重置"],value => {
        step = value === "重置" ? 0 : step + 1;
        draw();
      });
      const next = actions.querySelector("button");
      function draw() {
        mark(options[modeIndex]);
        const failed = modeIndex === 2;
        const block = modeIndex === 1 ? "B" : "A";
        const phases = failed ? ["result","free"] : ["result","adopt","write","free"];
        const phase = phases[step];
        const state = {phase,block,failed,cells:failed ? [8,13] : [8,13,step >= 2 ? 21 : null]};
        if (step === 2) state.i = 2;
        const notes = failed ? [
          "grown 为 NULL。data 仍指向旧空间，能读到 8 和 13。",
          "释放旧空间后返回 1，不写第三格。"
        ] : [
          (block === "A" ? "位置仍是 A，" : "数据已移到 B，") + "旧指针已失效。用 grown 更新 data。",
          "data 和 grown 指向同一块空间。第三格还不能读。",
          "写入 21，三个位置都可以读。打印后只释放一次。",
          "空间已释放。两个指针都已失效，不能重复释放。"
        ];
        next.textContent = (failed ? ["free(data);"] : ["data = grown;","data[2] = data[0] + data[1];","free(data);"])[step] ?? "已结束";
        next.disabled = step === phases.length - 1;
        show(allocation(state,true),notes[step]);
      }
      draw();
    }
  }

  document.querySelectorAll("[data-lab]").forEach(practice);
  return {views,recursion};
})();
