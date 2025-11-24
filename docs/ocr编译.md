# 编译说明
一．### 依赖的第三方库下载
1. 下载opencv，[下载地址](https://github.com/RapidAI/OpenCVBuilder/releases)

* OpenCV静态库：opencv-(版本号)-平台.7z，
* 把压缩包解压到项目根目录，windows平台需要注意目录层次，解压后目录结构如下
* windows平台请选择vs2017版本(也可以用于vs2019编译)
* 程序版本v1.6.0需要opencv 4.5.4
```
OcrLiteNcnn/opencv-static
├── OpenCVWrapperConfig.cmake
├── linux
├── macos
├── windows-x64
└── windows-x86
```

2. 下载ncnn，[下载地址](https://github.com/benjaminwan/NcnnBuilder/releases)

* ncnn静态库含vulkan：ncnn-(版本号)-vulkan-平台.7z
* ncnn静态库：ncnn-(版本号)-平台.7z
* 注意：本demo从v1.5.1开始，去除crnn的lstm外循环改用框架的实现，需要配合ncnn>=20210124，请注意选择ncnn版本。
* 程序版本v1.6.0需要ncnn 20210720
* 把压缩包解压到项目根目录，windows平台需要注意目录层次，解压后目录结构如下

```
OcrLiteNcnn/ncnn-static
├── NcnnWrapperConfig.cmake
├── linux
├── macos
├── windows-x64
└── windows-x86

OcrLiteNcnn/ncnn-vulkan-static
├── NcnnWrapperConfig.cmake
├── linux
├── macos
├── windows-x64
└── windows-x86
```

3. Vulkan SDK，[下载地址](https://vulkan.lunarg.com/sdk/home)

* 如果想编译ncnn带vulkan支持的版本，则必须先安装Vulkan SDK。
* 一般下载最新版即可，当前最新版1.2.162.0
* Windows：直接双击安装。
* macOS：加载dmg后，终端执行```./install_vulkan.py```
* Linux: 解压tar.gz文件后，把scripts文件夹里的install-vulkan-linux.sh复制到解压后的文件夹，并打开终端执行

4.模型下载

[模型下载地址](https://github.com/ouyanghuiyu/chineseocr_lite/tree/onnx/models_ncnn)
下载后解压到项目根目录

```
OcrLiteNcnn/models
    ├── angle_op.bin
    ├── angle_op.param
    ├── crnn_lite_op.bin
    ├── crnn_lite_op.param
    ├── dbnet_op.bin
    ├── dbnet_op.param
    └── keys.txt
```

#### Windows Visual Studio编译说明

1. VS2017/VS2019，cmake……等安装配置参考上述步骤。
2. 运行generate-vs-project.bat，输入数字选择要生成的visual studio项目解决方案版本。
3. 根据你的编译环境，进入build-xxxx-x86或x64文件夹，打开OcrLiteNcnn.sln。
4. 在顶部工具栏选择Release，在右边的"解决方案"窗口，右键选中"ALL_BUILD"->生成。要选择Debug，则您必须自行编译Debug版的opencv或ncnn。

#### Windows部署说明

1. 编译选项选择第三方库为动态库时，部署的时候记得把dll复制到可执行文件目录。
2. 部署时如果提示缺少"VCRUNTIME140_1.dll"，下载安装适用于 Visual Studio 2015、2017 和 2019 的 Microsoft Visual C++ 可再发行软件包，
   [下载地址](https://support.microsoft.com/zh-cn/help/2977003/the-latest-supported-visual-c-downloads)

### Mac编译说明

1. macOS Catalina 10.15.x，安装Xcode 12.1，并安装Xcode Command Line Tools, 终端运行```xcode-select –install```
2. 自行下载安装HomeBrew，cmake >=3.17[下载地址](https://cmake.org/download/)
3. libomp: ```brew install libomp```
4. 终端打开项目根目录，```./build.sh```并按照提示输入选项，最后选择'编译成可执行文件'
5. 测试：```./run-test.sh```(注意修改脚本内的目标图片路径)
6. 编译JNI动态运行库(可选，可用于java调用)

* 下载jdk-8u221-macosx-x64.dmg，安装。
* 编辑用户目录下的隐藏文件```.zshrc``` ，添加```export JAVA_HOME=$(/usr/libexec/java_home)```
* 运行```build.sh```并按照提示输入选项，最后选择'编译成JNI动态库'

#### macOS部署说明

opencv或onnxruntime使用动态库时，参考下列方法：

* 把动态库所在路径加入DYLD_LIBRARY_PATH搜索路径
* 把动态库复制或链接到到/usr/lib


二. opencv编译
# OpenCVBuilder

OpenCV Custom Builder

### 介绍

OpenCV在OCR中只是做图像的读取保存、编解码、缩放等，可以去除大部分功能模块，保留几个核心功能模块即可。

在[opencv-mobile](https://github.com/nihui/opencv-mobile) 的基础上进行修改，并保留imgcodecs模块。

[模块定制说明](https://docs.opencv.org/4.5.0/db/d05/tutorial_config_reference.html)

最后利用Github Actions进行编译。

### 关于Windows静态链接CRT
编译选项添加BUILD_WITH_STATIC_CRT=ON

### 手动编译说明

如果您的系统太新或太旧无法直接使用本仓库编译的包，请尝试手动编译。

#### Linux编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| Ubuntu18.04 | [基本软件包](https://github.com/actions/virtual-environments/blob/main/images/linux/Ubuntu1804-README.md) |

安装build-essential和cmake

```shell
sudo apt-get install build-essential cmake
```

2. 同步[OpenCV源代码](https://github.com/opencv/opencv) 到opencv文件夹

3. 复制[编译脚本](build-opencv4.sh)和[cmake选项](opencv4_cmake_options.txt)
   到opencv文件夹，并执行```chmod a+x build-opencv4.sh &&./build-opencv4.sh```
   编译结果在：opencv/build-Release/install

#### macOS编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| macos10.15 | [基本软件包](https://github.com/actions/virtual-environments/blob/macOS-10.15/20210327.1/images/macos/macos-10.15-Readme.md) |

安装[Xcode](https://developer.apple.com/download/more) > 12

安装[HomeBrew](https://brew.sh/)

安装libomp
```brew install cmake libomp```

安装CommandLineTools

```shell
brew doctor
sudo rm -rf /Library/Developer/CommandLineTools
sudo xcode-select --install
```

2. 同步[OpenCV源代码](https://github.com/opencv/opencv) 到opencv文件夹

3. 复制[编译脚本](build-opencv4.sh)和[cmake选项](opencv4_cmake_options.txt)
   到opencv文件夹，并执行```chmod a+x build-opencv4.sh &&./build-opencv4.sh```
   编译结果在：opencv/build-Release/install

#### windows编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| Windows-vs2017 | [基本软件包](https://github.com/actions/virtual-environments/blob/win16/20210329.1/images/win/Windows2016-Readme.md) |
| Windows-vs2019 | [基本软件包](https://github.com/actions/virtual-environments/blob/win19/20210316.1/images/win/Windows2019-Readme.md) |

安装vs2017或者vs2019，并选中"C++桌面开发"

安装[cmake](https://cmake.org/download/)

2. 同步[OpenCV源代码](https://github.com/opencv/opencv) 到opencv文件夹

3. 复制编译脚本和cmake选项

vs2017环境，复制[编译脚本vs2017](build-opencv4-vs2017.bat)和[cmake选项](opencv4_cmake_options.txt)到opencv文件夹

vs2019环境，复制[编译脚本vs2019](build-opencv4-vs2019.bat)和[cmake选项](opencv4_cmake_options.txt)到opencv文件夹

4. 开始菜单打开"x64 Native Tools Command Prompt for VS 2019"或"适用于 VS2017 的 x64 本机工具"，
   运行对应的编译脚本，编译结果在：opencv/build-xxx-xxx-xx/install，后缀md代表链接动态CRT，后缀mt代表链接静态CRT

### 20220524 update
opencv 4.5.5 不使用任何并行库

### 20220614 update
opencv 4.6.0

### 20221013 update
- 默认编译环境改为vs2019
- windows平台，更早版本的包均为md版，从此版增加链接静态CRT版本(mt)
- 后缀md: BUILD_WITH_STATIC_CRT=OFF
- 后缀mt: BUILD_WITH_STATIC_CRT=ON

### 20221123 update
- BUILD_JAVA=ON, BUILD_opencv_java=ON, BUILD_opencv_flann=ON
- 输出java binding，位置在Release/install/share/java

![图片1.pn](./图片1.png)


三．Ncnn编译
# NcnnBuilder

利用Github Actions编译ncnn Libs。

### 手动编译说明

如果您的系统太新或太旧无法直接使用本仓库编译的包，请尝试手动编译。

#### Linux编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| Ubuntu18.04 | [基本软件包](https://github.com/actions/virtual-environments/blob/main/images/linux/Ubuntu1804-README.md) |

安装build-essential和cmake

```shell
sudo apt-get install build-essential cmake
```

2. 同步[ncnn源代码](https://github.com/Tencent/ncnn) 到ncnn文件夹

3. 复制[编译脚本cpu](build-ncnn-cpu.sh)、[编译脚本gpu](build-ncnn-gpu.sh)、[cmake选项](ncnn_cmake_options.txt) 到ncnn文件夹

执行```chmod a+x build-ncnn-cpu.sh &&./build-ncnn-cpu.sh```

执行```chmod a+x build-ncnn-gpu.sh &&./build-ncnn-gpu.sh```

编译结果在：ncnn/build-Release-CPU/install，以及ncnn/build-Release-GPU/install

#### macOS编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| macos10.15 | [基本软件包](https://github.com/actions/virtual-environments/blob/macOS-10.15/20210327.1/images/macos/macos-10.15-Readme.md) |

安装[Xcode](https://developer.apple.com/download/more) > 12

安装[HomeBrew](https://brew.sh/)

安装libomp
```brew install cmake libomp```

安装CommandLineTools

```shell
brew doctor
sudo rm -rf /Library/Developer/CommandLineTools
sudo xcode-select --install
```

2. 同步[ncnn源代码](https://github.com/Tencent/ncnn) 到ncnn文件夹

3. 复制[编译脚本cpu](build-ncnn-cpu.sh)、[编译脚本gpu](build-ncnn-gpu.sh)、[cmake选项](ncnn_cmake_options.txt) 到ncnn文件夹

执行```chmod a+x build-ncnn-cpu.sh &&./build-ncnn-cpu.sh```

执行```chmod a+x build-ncnn-gpu.sh &&./build-ncnn-gpu.sh```

编译结果在：ncnn/build-Release-CPU/install，以及ncnn/build-Release-GPU/install

#### windows编译说明

1. 编译环境:

| 操作系统 | 基本软件包 |
| ------- | ------- |
| Windows-vs2017 | [基本软件包](https://github.com/actions/virtual-environments/blob/win16/20210329.1/images/win/Windows2016-Readme.md) |
| Windows-vs2019 | [基本软件包](https://github.com/actions/virtual-environments/blob/win19/20210316.1/images/win/Windows2019-Readme.md) |

安装vs2017或者vs2019，并选中"C++桌面开发"

安装[cmake](https://cmake.org/download/)

2. 同步[ncnn源代码](https://github.com/Tencent/ncnn) 到ncnn文件夹

3. 复制编译脚本和cmake选项

vs2017环境，复制[编译脚本vs2017](build-ncnn-cpu-vs2017.bat)和[cmake选项](ncnn_cmake_options.txt)到ncnn文件夹

vs2019环境，复制[编译脚本vs2019](build-ncnn-cpu-vs2019.bat)和[cmake选项](ncnn_cmake_options.txt)到ncnn文件夹

4. 开始菜单打开"x64 Native Tools Command Prompt for VS 2019"或"适用于 VS2017 的 x64 本机工具"，
   运行对应的编译脚本，编译结果在：ncnn/build-xxx-xxx/install

![图片1.pn](./图片2.png)