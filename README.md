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
cmake -S ./ -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=path/to/glfw
cmake --build build --config Release
```  

## 说明
个人用小工具，代码水平一般，正在学习中，欢迎Issue/PR。

## 许可证
本项目采用[MIT License](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/LICENSE)。第三方声明见[THIRD_PARTY_LICENSE.txt](https://github.com/ElysiaMissPinkElf/bilibili_cache_browser/blob/main/THIRD_PARTY_LICENSE.txt)
