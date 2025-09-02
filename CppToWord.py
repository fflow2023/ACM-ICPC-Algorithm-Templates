import os
import sys
from docx import Document
from docx.shared import Pt
from docx.oxml.ns import qn
import chardet  # 用于检测文件编码

def detect_encoding(file_path):
    """检测文件编码"""
    with open(file_path, 'rb') as f:
        raw_data = f.read(4096)  # 读取前4KB用于检测编码
        result = chardet.detect(raw_data)
        return result['encoding'] or 'utf-8'

def read_file(file_path):
    """读取文件内容，自动处理编码"""
    encoding = detect_encoding(file_path)
    try:
        with open(file_path, 'r', encoding=encoding) as f:
            return f.read()
    except UnicodeDecodeError:
        # 如果检测失败，尝试常见编码
        for enc in ['utf-8', 'utf-16', 'gbk', 'latin-1']:
            try:
                with open(file_path, 'r', encoding=enc) as f:
                    return f.read()
            except:
                continue
        # 所有尝试都失败，返回原始字节
        with open(file_path, 'rb') as f:
            return f.read().decode('utf-8', errors='replace')

def generate_word_doc(root_folder, output_file="算法模板合集.docx", custom_order=None):
    """生成包含文件夹结构的算法模板合集Word文档
    root_folder: 包含算法模板的根文件夹
    output_file: 输出的Word文档名称
    custom_order: 自定义的大章节顺序列表，如 ['数据结构', '图论', '动态规划']
    """
    if not os.path.exists(root_folder):
        print(f"错误：文件夹 '{root_folder}' 不存在！")
        return
    
    doc = Document()
    doc.add_heading('算法模板合集', level=0)
    doc.add_paragraph("目录将在此处自动生成（生成后按F9更新）")
    doc.add_page_break()
    
    # 获取所有文件夹并按照自定义顺序排序
    folders = [f for f in os.listdir(root_folder) if os.path.isdir(os.path.join(root_folder, f))]
    
    if custom_order:
        # 创建自定义排序映射
        order_map = {name: idx for idx, name in enumerate(custom_order)}
        
        # 排序函数：优先按自定义顺序，未指定的按字母顺序
        def sort_key(folder):
            return (order_map.get(folder, len(custom_order)), folder)
        
        folders.sort(key=sort_key)
    else:
        folders.sort()
    
    for folder_name in folders:
        folder_path = os.path.join(root_folder, folder_name)
        doc.add_heading(folder_name, level=1)
        
        for file_name in sorted(os.listdir(folder_path)):
            if file_name.endswith('.cpp'):
                file_path = os.path.join(folder_path, file_name)
                doc.add_heading(os.path.splitext(file_name)[0], level=2)
                
                try:
                    code = read_file(file_path)
                    p = doc.add_paragraph()
                    run = p.add_run(code)
                    run.font.name = 'Consolas'
                    run.font.size = Pt(9)
                    run._element.rPr.rFonts.set(qn('w:eastAsia'), '宋体')
                    doc.add_paragraph()
                except Exception as e:
                    print(f"处理文件 {file_path} 时出错: {str(e)}")
    
    doc.save(output_file)
    print(f"已成功生成文档: {output_file}")
    print("请打开Word文档，按Ctrl+A全选，然后按F9更新目录！")

if __name__ == "__main__":
    folder_path = "算法"
    output_file = "算法模板合集.docx"
    
    # 在这里设置自定义的大章节顺序
    custom_order = [
        '基础算法',
        '图论',
        '树算法',
        '网络流',
        '匹配算法',
        '计算几何',
        '动态规划',
        '数学算法',
        '数据结构',
        '莫队算法',
        '字符串算法',
        '高精度'
    ]
    
    generate_word_doc(folder_path, output_file, custom_order)