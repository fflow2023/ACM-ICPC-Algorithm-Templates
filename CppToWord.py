"""
CppToWord.py - 将当前目录下的算法模板 .cpp 文件汇总生成 Word 文档

用法:
    python CppToWord.py                  # 默认扫描脚本所在目录，输出 算法模板合集.docx
    python CppToWord.py -o output.docx  # 自定义输出路径
    python CppToWord.py -d /path/to/dir # 指定根目录

依赖: pip install python-docx chardet
生成 Word 后可用 Word 程序另存为 PDF，或用 LibreOffice 命令行转换。
"""

import os
import sys
import argparse
import chardet
from docx import Document
from docx.shared import Pt, Inches, RGBColor
from docx.oxml.ns import qn
from docx.enum.text import WD_ALIGN_PARAGRAPH

# ── 章节优先顺序（不在列表里的目录会自动追加到末尾）
CHAPTER_ORDER = [
    "基础算法",
    "数据结构",
    "图论",
    "树算法",
    "网络流",
    "匹配算法",
    "计算几何",
    "动态规划",
    "数学算法",
    "字符串",
    "高精度",
    "其他",
]


def detect_encoding(file_path: str) -> str:
    """探测文件编码，失败时默认返回 utf-8"""
    try:
        with open(file_path, "rb") as f:
            raw = f.read(8192)
        result = chardet.detect(raw)
        return result.get("encoding") or "utf-8"
    except Exception:
        return "utf-8"


def read_file(file_path: str) -> str:
    """按探测到的编码读取文件，自动降级处理"""
    encoding = detect_encoding(file_path)
    for enc in [encoding, "utf-8", "gbk", "utf-16", "latin-1"]:
        if not enc:
            continue
        try:
            with open(file_path, "r", encoding=enc) as f:
                return f.read()
        except (UnicodeDecodeError, LookupError):
            continue
    # 最后兜底
    with open(file_path, "rb") as f:
        return f.read().decode("utf-8", errors="replace")


def set_font(run, font_name: str = "Consolas", size_pt: float = 9.0):
    """设置代码字体（中文用宋体，英文用 Consolas）"""
    run.font.name = font_name
    run.font.size = Pt(size_pt)
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.get_or_add_rFonts()
    rfonts.set(qn("w:eastAsia"), "宋体")
    rfonts.set(qn("w:ascii"), font_name)
    rfonts.set(qn("w:hAnsi"), font_name)


def sorted_chapters(dirs: list) -> list:
    """按 CHAPTER_ORDER 排序，不在列表中的追加到末尾（字母序）"""
    order_map = {name: i for i, name in enumerate(CHAPTER_ORDER)}
    in_order = [d for d in CHAPTER_ORDER if d in dirs]
    extras = sorted(d for d in dirs if d not in order_map)
    return in_order + extras


def generate(root_dir: str, output_path: str):
    root_dir = os.path.abspath(root_dir)
    if not os.path.isdir(root_dir):
        print(f"[错误] 目录不存在: {root_dir}", file=sys.stderr)
        sys.exit(1)

    # 收集所有子目录
    subdirs = [
        d for d in os.listdir(root_dir)
        if os.path.isdir(os.path.join(root_dir, d)) and not d.startswith(".")
    ]
    chapters = sorted_chapters(subdirs)

    doc = Document()

    # ── 封面标题
    title = doc.add_heading("算法模板合集", level=0)
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER

    # 目录占位提示（Word 内按 Ctrl+A → F9 更新）
    toc_para = doc.add_paragraph("【目录】生成后请在 Word 中按 Ctrl+A 全选，再按 F9 键更新目录。")
    toc_para.alignment = WD_ALIGN_PARAGRAPH.CENTER

    doc.add_page_break()

    total_files = 0

    for chapter in chapters:
        chapter_path = os.path.join(root_dir, chapter)
        cpp_files = sorted(
            f for f in os.listdir(chapter_path) if f.endswith(".cpp")
        )
        if not cpp_files:
            continue

        doc.add_heading(chapter, level=1)

        for fname in cpp_files:
            fpath = os.path.join(chapter_path, fname)
            title_name = os.path.splitext(fname)[0]
            doc.add_heading(title_name, level=2)

            try:
                code = read_file(fpath)
            except Exception as e:
                code = f"// [读取失败: {e}]"

            # 去掉末尾多余空行
            code = code.rstrip()

            p = doc.add_paragraph()
            run = p.add_run(code)
            set_font(run)

            # 段落间距
            p.paragraph_format.space_after = Pt(4)

            total_files += 1

        doc.add_page_break()

    doc.save(output_path)
    print(f"✓ 已生成: {output_path}")
    print(f"  共收录 {total_files} 个模板，覆盖 {len(chapters)} 个专题")
    print("  用 Microsoft Word 打开后，按 Ctrl+A → F9 更新目录；另存为 PDF 即可导出。")


def parse_args():
    parser = argparse.ArgumentParser(
        description="将算法模板 .cpp 文件汇总生成 Word 文档"
    )
    parser.add_argument(
        "-d", "--dir",
        default=os.path.dirname(os.path.abspath(__file__)),
        help="模板根目录（默认：脚本所在目录）",
    )
    parser.add_argument(
        "-o", "--output",
        default="算法模板合集.docx",
        help="输出文件路径（默认：算法模板合集.docx）",
    )
    return parser.parse_args()


if __name__ == "__main__":
    args = parse_args()
    generate(args.dir, args.output)