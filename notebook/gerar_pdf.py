#!/usr/bin/env python3
"""
Gera o notebook da gpnlib em PDF para impressão (A4, duas colunas, fonte pequena, índice com páginas).

Uso:  python3 notebook/gerar_pdf.py [saida.pdf]
Precisa de: Google Chrome/Chromium (para imprimir o HTML), pygments e pdfplumber
  (pip install pygments pdfplumber).
O cabeçalho repetido do Template (#include, using, #define endl/ll, I/O rápido) é omitido
nos outros arquivos para economizar papel; ele aparece uma vez em 00-Template/Template.cpp.
"""
import html, os, re, shutil, subprocess, sys, tempfile
from pygments import highlight
from pygments.lexers import CppLexer
from pygments.formatters import HtmlFormatter

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SAIDA = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(RAIZ, "notebook", "gpnlib.pdf")

BOILERPLATE = re.compile(
    r"^\s*(#include\s*<bits/stdc\+\+\.h>|using namespace std;|#define endl '\\n'|#define ll long long"
    r"|#define ull unsigned long long|ios_base::sync_with_stdio\(false\);|ios::sync_with_stdio\(false\);"
    r"|cin\.tie\((0|NULL)\);)\s*$")

def arquivos():
    pastas = sorted(d for d in os.listdir(RAIZ) if re.match(r"\d\d-", d))
    for p in pastas:
        for f in sorted(os.listdir(os.path.join(RAIZ, p))):
            if f.endswith(".cpp"):
                yield p, f

def limpa(codigo, template):
    linhas = codigo.rstrip().split("\n")
    if not template:
        linhas = [l for l in linhas if not BOILERPLATE.match(l)]
    out = []
    for l in linhas:  # no máximo uma linha em branco seguida
        if l.strip() == "" and out and out[-1].strip() == "":
            continue
        out.append(l)
    return "\n".join(out)

def monta_html(paginas):
    fmt = HtmlFormatter(style="bw", nowrap=True)
    css_codigo = fmt.get_style_defs(".code")
    itens = list(arquivos())
    toc, corpo, pasta_atual = [], [], None
    for pasta, f in itens:
        chave = f"{pasta}/{f}"
        if pasta != pasta_atual:
            toc.append(f'<div class="tp">{html.escape(pasta)}</div>')
            corpo.append(f'<h2>{html.escape(pasta)}</h2>')
            pasta_atual = pasta
        pg = paginas.get(chave, "")
        toc.append(f'<div class="ti"><span>{html.escape(f[:-4])}</span><span class="dots"></span><span>{pg}</span></div>')
        codigo = open(os.path.join(RAIZ, pasta, f), encoding="utf-8").read()
        codigo = limpa(codigo, pasta.startswith("00"))
        corpo.append(f'<div class="file"><div class="fh">§ {html.escape(chave)}</div>'
                     f'<pre class="code">{highlight(codigo, CppLexer(), fmt)}</pre></div>')
    return f"""<!DOCTYPE html><html lang="pt-BR"><head><meta charset="utf-8"><style>
@page {{ size: A4; margin: 9mm 7mm 11mm 7mm;
  @bottom-center {{ content: "gpnlib  ·  " counter(page); font: 7pt 'DejaVu Sans', sans-serif; }} }}
body {{ font-family: 'DejaVu Sans', sans-serif; margin: 0; }}
.capa h1 {{ font-size: 16pt; margin: 0 0 2mm 0; }}
.capa p {{ font-size: 7.5pt; margin: 0 0 3mm 0; }}
.toc {{ columns: 3; column-gap: 6mm; font-size: 7.5pt; }}
.tp {{ font-weight: bold; margin-top: 1.5mm; break-after: avoid; }}
.ti {{ display: flex; }} .ti .dots {{ flex: 1; border-bottom: 1px dotted #888; margin: 0 1mm 2px 1mm; }}
.lib {{ columns: 2; column-gap: 5mm; column-rule: 0.4pt solid #999; break-before: page; }}
h2 {{ font-size: 9pt; margin: 1mm 0; padding: 0.5mm 1mm; background: #000; color: #fff; break-after: avoid; }}
.fh {{ font: bold 7.5pt 'DejaVu Sans Mono', monospace; border-bottom: 0.6pt solid #000; margin-top: 1.5mm; break-after: avoid; }}
pre.code {{ font: 6.6pt/1.17 'DejaVu Sans Mono', monospace; margin: 0.5mm 0 0 0; white-space: pre-wrap; overflow-wrap: anywhere; }}
{css_codigo}
</style></head><body>
<div class="capa"><h1>gpnlib — Notebook C++</h1>
<p>Um arquivo por algoritmo. O cabeçalho do Template (#include, using namespace std, #define endl/ll e I/O rápido)
aparece só em 00-Template e foi omitido nos outros para economizar papel.</p>
<div class="toc">{''.join(toc)}</div></div>
<div class="lib">{''.join(corpo)}</div>
</body></html>"""

def chrome():
    for c in ("google-chrome", "chromium", "chromium-browser", "chrome"):
        if shutil.which(c):
            return shutil.which(c)
    sys.exit("Chrome/Chromium não encontrado")

def imprime(html_txt, destino):
    with tempfile.TemporaryDirectory() as tmp:
        arq = os.path.join(tmp, "nb.html")
        open(arq, "w", encoding="utf-8").write(html_txt)
        subprocess.run([chrome(), "--headless", "--no-sandbox", "--disable-gpu", "--no-pdf-header-footer",
                        f"--print-to-pdf={destino}", "file://" + arq],
                       check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

def acha_paginas(pdf):
    import pdfplumber
    alvo = {f"{p}/{f}" for p, f in arquivos()}
    achadas = {}
    with pdfplumber.open(pdf) as doc:
        for i, page in enumerate(doc.pages):
            txt = (page.extract_text() or "").replace(" ", "")
            for k in alvo:  # o "§" só aparece no título de cada arquivo (não nos comentários)
                if k not in achadas and ("§" + k).replace(" ", "") in txt and i > 0:
                    achadas[k] = i + 1
    return achadas

if __name__ == "__main__":
    imprime(monta_html({}), SAIDA)               # 1ª passada: descobre as páginas
    paginas = acha_paginas(SAIDA)
    imprime(monta_html(paginas), SAIDA)          # 2ª passada: índice com páginas
    faltando = [k for k in (f"{p}/{f}" for p, f in arquivos()) if k not in paginas]
    print(f"PDF gerado em {SAIDA}" + (f" (sem página no índice: {faltando})" if faltando else ""))
