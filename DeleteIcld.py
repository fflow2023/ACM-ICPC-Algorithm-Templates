import os
import re
import chardet

def detect_encoding(file_path):
    """检测文件编码"""
    with open(file_path, 'rb') as f:
        raw_data = f.read(4096)
        result = chardet.detect(raw_data)
        return result['encoding'] or 'utf-8'

def read_file(file_path):
    """读取文件内容，自动处理编码"""
    encoding = detect_encoding(file_path)
    try:
        with open(file_path, 'r', encoding=encoding) as f:
            return f.read()
    except UnicodeDecodeError:
        for enc in ['utf-8', 'utf-16', 'gbk', 'latin-1']:
            try:
                with open(file_path, 'r', encoding=enc) as f:
                    return f.read()
            except:
                continue
        with open(file_path, 'rb') as f:
            return f.read().decode('utf-8', errors='replace')

def replace_includes(file_path):
    """替换文件中的#include语句"""
    content = read_file(file_path)
    
    # 使用正则表达式匹配所有#include<xxx>格式的头文件
    pattern = re.compile(r'^\s*#\s*include\s*<[^>]+>', re.MULTILINE)
    
    # 替换所有匹配的头文件为#include <bits/stdc++.h>
    new_content = pattern.sub('#include <bits/stdc++.h>', content)
    
    # 只保留第一个#include <bits/stdc++.h>，删除重复的
    lines = new_content.split('\n')
    found = False
    result_lines = []
    for line in lines:
        if line.strip() == '#include <bits/stdc++.h>':
            if not found:
                result_lines.append(line)
                found = True
        else:
            result_lines.append(line)
    
    # 如果没有找到任何#include，则在文件开头添加
    if not found:
        result_lines.insert(0, '#include <bits/stdc++.h>')
    
    # 写入文件
    with open(file_path, 'w', encoding='utf-8') as f:
        f.write('\n'.join(result_lines))

def process_directory(directory):
    """处理目录中的所有.cpp文件"""
    if not os.path.exists(directory):
        print(f"错误：文件夹 '{directory}' 不存在！")
        return
    
    for root, _, files in os.walk(directory):
        for file in files:
            if file.endswith('.cpp'):
                file_path = os.path.join(root, file)
                try:
                    replace_includes(file_path)
                    print(f"已处理文件: {file_path}")
                except Exception as e:
                    print(f"处理文件 {file_path} 时出错: {str(e)}")

if __name__ == "__main__":
    # 指定要处理的目录
    directory = "算法"  # 修改为你的目录路径
    process_directory(directory)
    print("处理完成！")