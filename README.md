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
- 也可以作为缓存目录查看器。
- 缓存目录必须保持B站默认结构，程序依赖此结构。
![运行截图](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/screenshot/runtime_screenshot.png)
### 启动
- 程序启动时会从当前工作目录下查找、加载"font.ttf"字体文件。也可以通过-f path/to/font设定。如果没有字体会导致汉字显示异常。
- 启动时指定-wid num和-hei num可以设定启动时的窗体尺寸。
### 使用
- 通过左上角“菜单”配置ffmpeg和ffplay可执行文件路径，分别用于“合并”和“播放”。如果已位于环境变量可省略。
- 设定缓存目录（必须）与合并的输出目录。
### 其他
- 写入日志的文件的按钮功能尚未实现。
- 注意不要在磁盘根目录下直接扫描，单线程程序会卡住直到遍历整个磁盘。
- 经测试，使用版本号为7.1.4的ffplay在Windows上无法播放。

## 说明
个人用小工具，代码水平一般，正在学习中，欢迎Issue/PR。

## 许可证
本项目采用[MIT License](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/LICENSE)。第三方声明见[THIRD_PARTY_LICENSE.txt](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/THIRD_PARTY_LICENSE.txt)
