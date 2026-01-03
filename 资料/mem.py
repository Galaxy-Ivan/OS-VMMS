# 该文件用于将 SDE 日志翻译为项目可读的形式

import re

input_path = r'D:\mem\mem_log.txt'
output_path = r'D:\mem\operator.log'

# 32MB 掩码
ADDR_MASK = 0x01FFFFFF

# 保持原来的正则表达式
pattern = re.compile(r'(Read|Write).*?\(UINT(\d+)\*\)(0x[0-9a-fA-F]+)', re.IGNORECASE)

print(f"开始解析: {input_path}")

match_count = 0
with open(input_path, 'r', encoding='utf-8', errors='ignore') as f, \
     open(output_path, 'w', encoding='utf-8') as out:
    
    for line in f:
        match = pattern.search(line)
        if match:
            match_count += 1
            # 1. 转换动词为 R 或 W
            # 取第一个字母即可：'Read' -> 'R', 'Write' -> 'W'
            op_char = match.group(1)[0].upper() 
            
            bit_size = int(match.group(2))
            addr_str = match.group(3)
            
            # 2. 地址转换
            addr_int = int(addr_str, 16)
            mapped_addr = addr_int & ADDR_MASK
            byte_len = bit_size // 8
            
            # 3. 修改输出格式为: W/R 0x010ff968 4
            # 使用 f-string，:08x 保证地址是 8 位十六进制
            out.write(f"{op_char} 0x{mapped_addr:08x} {byte_len}\n")

print(f"解析完成！共捕获 {match_count} 条记录。")