from pathlib import Path
p=Path(__file__).resolve().parents[1]
html=(p/'panel.html').read_text(encoding='utf8')
assert ')KTHTML"' not in html
(p/'src/ui.h').write_text('static const char PAGE[] PROGMEM=R"KTHTML('+html+')KTHTML";\n',encoding='utf8')
