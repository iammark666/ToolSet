
# 功能
    使用c语言，读取文件的hex的内容，作为hash的输入，点击exe工程，输出SHA1的值到Dos窗口。
##  调试
    1-添加编码格式声明代码；  
        c语言：main函数内首行写为： system("chcp 65001");  // <--- 加这一行！
        bat脚本： @echo off后面添加：chcp 65001 >nul
    2-AI生成一个读取txt中文件内容并识别为hex的函数； 
## 测试结果
![image](./image.png)
    ![alt text](image-1.png)
    测试标准来源：
    ![RUNOOB 图标](https://static.jyshare.com/images/runoob-logo.png)