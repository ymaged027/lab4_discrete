from pathlib import Path
from PIL import Image
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.units import mm
from reportlab.platypus import Image as RLImage, PageBreak, Preformatted, SimpleDocTemplate

BASE = Path(r"C:\Users\youssef\Desktop\lab4_discrete")
SRC_PATH = BASE / "lab4.c"
IMG_PATH = BASE / "console_output.png"
PDF_PATH = BASE / "2504455_2504453_2504322_Lab4.pdf"

doc = SimpleDocTemplate(
    str(PDF_PATH),
    pagesize=A4,
    leftMargin=12 * mm,
    rightMargin=12 * mm,
    topMargin=12 * mm,
    bottomMargin=12 * mm,
)
usable_w = A4[0] - doc.leftMargin - doc.rightMargin
code_style = ParagraphStyle("code", fontName="Courier", fontSize=7.4, leading=9.2)

src_code = SRC_PATH.read_text(encoding="utf-8")
story = [Preformatted(src_code, code_style), PageBreak()]

with Image.open(IMG_PATH) as im:
    iw, ih = im.size
story.append(RLImage(str(IMG_PATH), width=usable_w, height=usable_w * (ih / iw)))

doc.build(story)
print(f"generated: {PDF_PATH}")
