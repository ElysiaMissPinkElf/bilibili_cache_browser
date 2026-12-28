# bilibili_cache_browser
Bilibili缓存浏览器  

## Windows 构建  
- 需要：CMake、C++构建工具链  
- 在仓库目录执行：  
```bash
cmake -S ./ -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```  

## Linux 构建  
- 需要：CMake、C++构建工具链、GLFW  
- 在仓库目录执行，注意替换为GLFW的实际安装目录：  
```bash
cmake -S ./ -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="path/to/glfw"
cmake --build build --config Release
```  

## 使用方法
### 简介
- 程序的主要功能依赖ffmpeg和ffplay的可执行文件，程序内会调用他们创建子进程完成播放、合并的任务。
- 也可以作为缓存目录查看器，扫描到的项目会展示所在目录。
- 通过左上角按钮弹出的窗体都可以自由移动、拉伸。
![运行截图](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/screenshot/screenshot.png)
### 启动
- 程序启动时会从当前工作目录下查找、加载"font.ttf"字体文件（Windows下会前往C盘系统目录查找simsun.ttc）。也可以通过-f path/to/font设定。如果没有字体会导致汉字显示异常（一串问号）。
- 其它启动参数详情在左上角“关于”->“帮助”中详细列出。也可以使用--help获取。
### 使用
- 通过左上角“菜单”配置ffmpeg和ffplay可执行文件路径，分别用于“合并”和“播放”。如果已位于环境变量可省略。
- 浏览与播放时必须设定缓存目录
- 需要合并时必须这定输出目录。
### 注意事项
- 留意日志窗口的输出，操作反馈会呈现在那里。
- 缓存目录必须保持B站默认结构，程序依赖此结构。
- 所有路径都支持绝对路径和相对路径，建议使用绝对路径，更加直观。
- 如果使用相对路径，路径基准是“工作目录”而非“可执行文件所在目录”，使用时注意。
- 不要在磁盘根目录下直接扫描，单线程程序会卡住直到遍历整个磁盘。
- 经测试，Windows版的FFPLAY通常无法直接播放，只能合并。

## 说明
个人用小工具，代码水平一般，正在学习中，欢迎Issue/PR。

## 许可证
本项目采用[MIT License](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/LICENSE)。  
第三方声明见[THIRD_PARTY_LICENSE.txt](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/THIRD_PARTY_LICENSE.txt)
