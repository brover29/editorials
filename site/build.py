"""Собирает сайт из папок репозитория:  python3 site/build.py

Папка «<Олимпиада> <год>/День <n>/<Буква>. <Название>/» становится страницей site/<олимпиада>/<год>-<n>-<буква>.html.
Внутри могут лежать «1. Видеоразбор.mp4», «2. Текстовый разбор.md», «3. Код.cpp»; чего нет, то на странице не появится.
Новая олимпиада сама получает вкладку, новый год сам получает закладку. Порядок вкладок задаёт ORDER.
Главы видео лежат в site/videos.json, обложки в site/covers, субтитры в site/subs.
Нужны пакеты markdown-it-py и pygments.
"""
import hashlib, html, json, re, sys
from pathlib import Path
from urllib.parse import quote

from markdown_it import MarkdownIt
from pygments import lex
from pygments.lexers import CppLexer
from pygments.token import Token

ROOT = Path(sys.argv[1] if len(sys.argv) > 1 else Path(__file__).resolve().parents[1]).resolve()
SITE = ROOT / "site"
HOME = "https://brover29.github.io/editorials/"
ORDER = ["Жауты"]  # эти вкладки первыми, остальные по алфавиту
FILES = {"video": "1. Видеоразбор.mp4", "text": "2. Текстовый разбор.md", "code": "3. Код.cpp"}
VIDEOS = json.loads((SITE / "videos.json").read_text()) if (SITE / "videos.json").exists() else {}

esc = html.escape
stamp = lambda f: f"{f}?{hashlib.md5((SITE / f).read_bytes()).hexdigest()[:8]}"  # чтобы браузер не держал старую версию
link = lambda path: "/".join(map(quote, path.split("/")))
clock = lambda s: f"{int(s) // 60}:{int(s) % 60:02d}"
RU = dict(zip("абвгдеёжзийклмнопрстуфхцчшщъыьэюя", "a b v g d e e zh z i y k l m n o p r s t u f kh ts ch sh shch  y  e yu ya".split(" ")))


def slug(s):
    return re.sub(r"[^a-z0-9]+", "-", "".join(RU.get(c, c) for c in s.lower())).strip("-")


# ---------------------------------------------------------------- текст

UP = dict(zip("⁰¹²³⁴⁵⁶⁷⁸⁹ᵏⁿⁱ⁻⁺", "0123456789kni−+"))
DOWN = dict(zip("₀₁₂₃₄₅₆₇₈₉ᵢⱼₖₙ₋₊", "0123456789ijkn−+"))


def powers(s):
    """10⁵ и Rᵢ₋₁ настоящими индексами: в шрифтах есть не все такие знаки."""
    for table, tag in ((UP, "sup"), (DOWN, "sub")):
        s = re.sub("[" + "".join(table) + "]+", lambda m: f"<{tag}>{''.join(table[c] for c in m[0])}</{tag}>", s)
    return s


def tight(s):
    """Короткие формулы не рвутся на две строки: n ≤ 100, 1–3–2."""
    s = re.sub(r"(?<![^\s(«])([^\s<>]{1,7}) (≤|≥|≠|=|&lt;|&gt;|·|×|−|\+|⊕) (?=[^\s<>]{1,9}(?![^\s.,;:)»]))", "\\1\u00a0\\2\u00a0", s)
    return re.sub(r"(?<=\d)–(?=\d)", "–\u2060", s)


def article(source):
    """Текстовый разбор: (HTML без заголовка и строки ссылок, [(якорь, раздел)], первое предложение)."""
    source = re.sub(r"\A# .*\n+", "", source)
    source = re.sub(r"\A\[Видеоразбор\].*\n+", "", source)
    md = MarkdownIt("commonmark").enable("table")
    tokens, parts, used = md.parse(source), [], set()
    for i, t in enumerate(tokens):
        if t.type in ("heading_open", "heading_close"):
            t.tag = f"h{int(t.tag[1]) + 1}"
        if t.type == "heading_open":
            name = re.sub(r"[`*]", "", tokens[i + 1].content)
            anchor = slug(name) or "razdel"
            while anchor in used or anchor in ("video", "razbor", "kod"):
                anchor += "-2"
            used.add(anchor)
            t.attrSet("id", anchor)
            if t.tag == "h3":
                parts.append((anchor, name))
    out = md.renderer.render(tokens, md.options, {})
    out = out.replace("<table>", '<div class="wide"><table>').replace("</table>", "</table></div>")
    code, pieces = 0, []
    for x in re.split(r"(<[^>]+>)", out):
        if x.startswith("<"):
            code += (x == "<code>" or x.startswith("<code ")) - (x == "</code>")
            pieces.append(x)
        else:
            pieces.append(powers(x if code else tight(x)))
    out = "".join(pieces)
    lead = next((t.content for t in tokens if t.type == "inline"), "")
    return out, parts, re.sub(r"[`*]", "", lead)


# ---------------------------------------------------------------- код

KIND = ((Token.Comment.Preproc, "p"), (Token.Comment.PreprocFile, "s"), (Token.Comment, "c"), (Token.Keyword.Type, "t"), (Token.Keyword, "k"), (Token.Literal.String, "s"), (Token.Literal.Number, "n"), (Token.Name.Function, "f"))


def listing(source):
    """Код с подсветкой: каждая строка в своём span, номера рисует CSS и они не копируются."""
    lines = [""]
    for kind, value in lex(source.rstrip("\n") + "\n", CppLexer(stripnl=False)):
        css = next((c for t, c in KIND if kind in t), None)
        for n, piece in enumerate(value.split("\n")):
            if n:
                lines.append("")
            if piece:
                lines[-1] += f'<i class="{css}">{esc(piece)}</i>' if css and piece.strip() else esc(piece)
    while lines and not lines[-1]:
        lines.pop()
    return "\n".join(f"<span>{x}</span>" for x in lines)


# ---------------------------------------------------------------- папки

def collect():
    tasks = []
    for d in ROOT.glob("*/День */*/"):
        folder, day, name = re.fullmatch(r"(.+) (\d{4})", d.parts[-3]), re.fullmatch(r"День (\d+)", d.parts[-2]), re.fullmatch(r"([A-ZА-Я]\d*)\. (.+)", d.name)
        if not (folder and day and name):
            continue
        t = dict(olymp=folder[1], year=int(folder[2]), day=int(day[1]), letter=name[1], title=name[2], dir=str(d.relative_to(ROOT)))
        t["slug"] = slug(t["olymp"])
        t["id"] = f"{t['year']}-{t['day']}-{slug(t['letter'])}"
        t["key"] = f"{t['slug']}-{t['id']}"
        t["page"] = f"site/{t['slug']}/{t['id']}.html"
        t["has"] = {k: (d / f).exists() for k, f in FILES.items()}
        if any(t["has"].values()):
            t["video"] = VIDEOS.get(t["key"], {})
            t["cover"] = f"site/covers/{t['key']}.jpg" if (SITE / "covers" / f"{t['key']}.jpg").exists() else None
            tasks.append(t)
    place = lambda o: (ORDER.index(o) if o in ORDER else len(ORDER), o)
    return sorted(tasks, key=lambda t: (place(t["olymp"]), -t["year"], t["day"], t["letter"]))


# ---------------------------------------------------------------- страницы

ICON = "data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Cpath fill='%2382B796' d='M3 6h26v23H3z'/%3E%3Cpath fill='%23fff' d='M3 11h26v18H3zM6 3h10v9H6z'/%3E%3Cpath fill='%23E0505C' d='M10 11h2v18h-2z'/%3E%3C/svg%3E"


def shell(title, about, url, cover, up, body, kind):
    image = f'\n<meta property="og:image" content="{HOME}{cover}">\n<meta name="twitter:card" content="summary_large_image">' if cover else ""
    return f"""<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{esc(title)}</title>
<meta name="description" content="{esc(about)}">
<meta property="og:title" content="{esc(title)}">
<meta property="og:description" content="{esc(about)}">
<meta property="og:url" content="{HOME}{url}">{image}
<meta name="theme-color" content="#A9CFB6">
<link rel="icon" href="{ICON}">
<link rel="preload" href="{up}site/fonts/shantell-cyrillic.woff2" as="font" type="font/woff2" crossorigin>
<link rel="stylesheet" href="{up}site/{stamp('style.css')}">
<script>document.documentElement.className = 'js'</script>
<script src="{up}site/{stamp('site.js')}" defer></script>
</head>
<body class="{kind}">
{body}
</body>
</html>
"""


def dividers(olymps, current, up, tabs):
    """Разделители тетради: на главной это вкладки, на странице задачи ссылки на главную."""
    out = []
    for name in olymps:
        s, on = slug(name), name == current
        if tabs:
            out.append(f'<a role="tab" id="tab-{s}" href="#{s}" aria-controls="{s}" aria-selected="{str(on).lower()}">{esc(name)}</a>')
        else:
            out.append(f'<a href="{up}#{s}"{" aria-current=true" if on else ""}>{esc(name)}</a>')
    role = ' role="tablist"' if tabs else ""
    return f'<nav class="dividers"{role} aria-label="Олимпиады">' + "".join(out) + "</nav>"


def home(tasks, olymps):
    sheets = []
    for o in olymps:
        s, mine = slug(o), [t for t in tasks if t["olymp"] == o]
        years = sorted({t["year"] for t in mine}, reverse=True)
        flags = "".join(f'<a role="tab" id="tab-{s}-{y}" href="#{s}-{y}" aria-controls="{s}-{y}" aria-selected="{str(y == years[0]).lower()}">{y}</a>' for y in years)
        body = ""
        for y in years:
            days = ""
            for d in sorted({t["day"] for t in mine if t["year"] == y}):
                cards = "".join(card(t) for t in mine if t["year"] == y and t["day"] == d)
                n = sum(t["year"] == y and t["day"] == d for t in mine)
                days += f'<div class="row"><h3 class="label">День {d}</h3><ul class="tasks{" four" * (n in (4, 7, 8))}">{cards}</ul></div>\n'
            body += f'<section class="year{" on" * (y == years[0])}" role="tabpanel" id="{s}-{y}" aria-labelledby="tab-{s}-{y}">\n<h2 class="row"><span></span>{esc(o)} {y}</h2>\n{days}</section>\n'
        sheets.append(f'<div class="sheet{" on" * (o == olymps[0])}" role="tabpanel" id="{s}" aria-labelledby="tab-{s}">\n<nav class="flags" role="tablist" aria-label="Годы"><div role="presentation">{flags}</div></nav>\n{body}</div>')
    n = len(tasks)
    body = f"""<header class="cover">
<h1><span>Тетрадь для</span> разборов олимпиадных задач</h1>
<p>У каждой задачи есть видео, текст и код.</p>
</header>
{dividers(olymps, olymps[0], "", True)}
<main>
{chr(10).join(sheets)}
</main>
<footer>Все файлы лежат ещё и <a href="https://github.com/brover29/editorials">на GitHub</a>.</footer>"""
    names = ", ".join(olymps)
    return shell("Разборы олимпиадных задач", f"{names}: видео, текст и код к каждой задаче.", "", next((t["cover"] for t in tasks if t["cover"]), None), "", body, "home")


def card(t):
    pic = f'<img src="{t["cover"]}" alt="" loading="lazy" width="960" height="540">' if t["cover"] else f'<i aria-hidden="true">{esc(t["title"])}</i>'
    time = f'<time>{clock(t["video"]["dur"])}</time>' if t["video"].get("dur") else ""
    return f'<li><a href="{t["page"]}"><span class="pic{" blank" * (not t["cover"])}">{pic}{time}</span><b>{esc(t["letter"])}.\u00a0{esc(t["title"])}</b></a></li>'


def page(t, tasks, olymps):
    up, near = "../../", [x for x in tasks if x["olymp"] == t["olymp"]]
    i = near.index(t)
    name, where = f"{t['letter']}. {t['title']}", f"{t['olymp']} {t['year']}"
    sections, flags, about = "", [], ""
    if t["has"]["video"]:
        v, src = t["video"], up + link(f"{t['dir']}/{FILES['video']}")
        chapters = "".join(f'<li><button type="button" data-at="{a}"><time>{clock(a)}</time> {esc(s)}</button></li>' for a, s in v.get("ch", []))
        subs = f'<track kind="subtitles" srclang="ru" label="Русские" src="{up}site/subs/{t["key"]}.vtt">' if (SITE / "subs" / f"{t['key']}.vtt").exists() else ""
        poster = f' poster="{up}{t["cover"]}"' if t["cover"] else ""
        flags.append(("video", "Видео"))
        side = f'<div class="side chapters"><h2>Главы</h2><ol>{chapters}</ol></div>' if chapters else ""
        sections += f"""<section class="row" id="video" aria-label="Видео">
<span></span>
<div class="split">
<div>
<video controls playsinline preload="metadata" src="{src}"{poster}>{subs}</video>
<p class="fail" hidden>Видео не загрузилось. <a href="{src}">Открой файл напрямую</a>.</p>
<div class="speed" role="group" aria-label="Скорость">Скорость {"".join(f'<button type="button" data-speed="{s}">{str(s).replace(".", ",")}×</button>' for s in (1, 1.25, 1.5, 2))}</div>
</div>
{side}
</div>
</section>
"""
    if t["has"]["text"]:
        text, parts, about = article((ROOT / t["dir"] / FILES["text"]).read_text())
        flags.append(("razbor", "Разбор"))
        side = '<nav class="side parts" aria-label="Разделы разбора"><h2>В разборе</h2><ol>' + "".join(f'<li><a href="#{a}">{powers(esc(s))}</a></li>' for a, s in parts) + "</ol></nav>" if len(parts) > 2 else ""
        sections += f"""<section class="row" id="razbor">
<h2 class="label">Разбор</h2>
<div class="split">
<article class="glued">
{text}</article>
{side}
</div>
</section>
"""
    if t["has"]["code"]:
        flags.append(("kod", "Код"))
        sections += f"""<section class="row" id="kod">
<h2 class="label">Код</h2>
<div class="glued code">
<button type="button" class="copy">Скопировать</button>
<pre tabindex="0" aria-label="Код на C++"><code>{listing((ROOT / t["dir"] / FILES["code"]).read_text())}</code></pre>
</div>
</section>
"""
    turn = ""
    for x, word, css in ((near[i - 1] if i else None, "Предыдущая", "prev"), (near[i + 1] if i + 1 < len(near) else None, "Следующая", "next")):
        if x:
            place = "" if (x["year"], x["day"]) == (t["year"], t["day"]) else f"{x['olymp']} {x['year']}, день {x['day']}"
            turn += f'<a class="{css}" href="{up}{x["page"]}"><span>{word}{": " + esc(place) if place else ""}</span><b>{esc(x["letter"])}. {esc(x["title"])}</b></a>'
    body = f"""<header class="cover"><a href="{up}">Разборы олимпиадных задач</a></header>
{dividers(olymps, t["olymp"], up, False)}
<main class="sheet">
<nav class="flags" aria-label="На этой странице"><div>{"".join(f'<a href="#{a}">{s}</a>' for a, s in flags)}</div></nav>
<header class="row title"><span class="letter" aria-hidden="true">{esc(t["letter"])}</span><div>
<h1><span class="sr">{esc(t["letter"])}. </span>{esc(t["title"])}</h1>
<p><a href="{up}#{t["slug"]}-{t["year"]}">{esc(where)}</a>, день {t["day"]}</p>
</div></header>
{sections}<nav class="row turn" aria-label="Соседние задачи"><span></span><div>{turn}</div></nav>
</main>"""
    about = about if len(about) < 200 else about[:197].rsplit(" ", 1)[0] + "…"
    return shell(f"{name} — {where}, разбор", about or "Видео, текст и код.", t["page"], t["cover"], up, body, "task")


tasks = collect()
olymps = list(dict.fromkeys(t["olymp"] for t in tasks))
fresh = {ROOT / t["page"] for t in tasks}
for old in SITE.glob("*/*.html"):  # задачу переименовали или убрали
    if old not in fresh:
        old.unlink()
for t in tasks:
    (ROOT / t["page"]).parent.mkdir(parents=True, exist_ok=True)
    (ROOT / t["page"]).write_text(page(t, tasks, olymps))
(ROOT / "index.html").write_text(home(tasks, olymps))
(ROOT / ".nojekyll").touch()
print("вкладки:", ", ".join(f"{o} ({sum(t['olymp'] == o for t in tasks)})" for o in olymps))
