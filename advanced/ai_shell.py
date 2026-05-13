import urllib.request
import urllib.parse
import json
import os

API_KEY = "9db4cb390d2e476ba28224b8be8ea3c6.DQA53vZDuB33p8iR"

def get_linux_command(text):
    # 使用智谱清言的 GLM-4-Flash，该模型完全免费
    url = "https://open.bigmodel.cn/api/paas/v4/chat/completions"
    headers = {
        "Content-Type": "application/json",
        "Authorization": f"Bearer {API_KEY}"
    }
    
    # 设定大模型的角色
    system_prompt = "你是一个Linux终端命令翻译引擎。将用户的自然语言意图转换为可执行的bash命令。只输出命令代码，不准输出任何markdown反引号，不准做任何文本解释。"
    
    data = {
        "model": "glm-4-flash",
        "messages": [
            {"role": "system", "content": system_prompt},
            {"role": "user", "content": text}
        ]
    }
    
    req = urllib.request.Request(url, data=json.dumps(data).encode('utf-8'), headers=headers)
    
    try:
        with urllib.request.urlopen(req) as response:
            result = json.loads(response.read().decode('utf-8'))
            command = result['choices'][0]['message']['content'].strip()
            # 双重保险，过滤可能违规输出的 markdown 符号
            command = command.replace("```bash", "").replace("```sh", "").replace("```", "").strip()
            return command
    except Exception as e:
        print(f"API请求失败，请检查网络或确认 API_KEY 是否正确配置。错误信息: {e}")
        return None

def main():
    print("================================================")
    print(" 操作系统课程设计进阶实践：大模型驱动智能 Shell 原型")
    print("================================================")
    print(" [使用说明]")
    print(" 1. 支持原生 Linux 命令 (如 ls, pwd 等直接回车执行)")
    print(" 2. 只要输入中文字符，将自动通过大模型翻译并执行！")
    print("    (例如输入：帮我创建一个名为hello的文件夹)")
    print(" 3. 输入 exit 退出系统")
    print("==================================================\n")
    
    while True:
        try:
            user_input = input("AI-OS-Shell $ ").strip()
            if not user_input:
                continue
            if user_input.lower() in ['exit', 'quit']:
                print("再见！")
                break
            
            # 检测输入是否包含中文，如果包含则进入 AI 解析模式，否则进入原生模式
            has_chinese = any('\u4e00' <= char <= '\u9fff' for char in user_input)
            
            if has_chinese:
                print(f"[\033[93m思考中\033[0m] 正在请求大模型解析意图...")
                cmd = get_linux_command(user_input)
                if not cmd:
                    continue
                
                print(f"[\033[92m解析成功\033[0m] 即将执行的命令: \033[96m{cmd}\033[0m")
                confirm = input("是否允许执行此命令? (y/n/回车默认y): ").strip().lower()
                if confirm == 'n':
                    print("已取消执行。\n")
                else:
                    os.system(cmd)
                    print()
            else:
                # 纯英文原生命令，直接作为普通 Shell 透传执行
                os.system(user_input)
        
        except KeyboardInterrupt:
            print("\n^C 捕获。输入 'exit' 退出程序。")
        except EOFError:
            break

if __name__ == "__main__":
    main()
