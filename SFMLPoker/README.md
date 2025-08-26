#以下是windows的使用方法
#前提是你的电脑上要配置了cmake！没有的话去官网下载

#在CMakeLists同目录下打开cmd，
#执行以下三行命令即可
mkdir build
cd build
cmake ..

#之后双击打开sln文件，视图侧右键TechDemo把它设置为启动项，然后先编译一次，第一次会失败，
#然后把binForDebugRelease目录下的dll文件和exe文件放在一起，即拖到Debug和Release目录下，即可正确运行

##额外的手册
cmake .. ：生成工程文件（Visual Studio solution 文件等）
cmake --build . ：用生成的工程文件编译项目
cmake --build . --config Release ：指定编译类型（Release 或 Debug）


#示例用法
启动游戏后：

显示扑克牌桌界面。

可以通过UI选择弃牌（Fold）、过牌（Check）、跟注（Call） 或 加注（Raise）。

与AI控制的对手进行多轮对战。AI采用蒙特卡洛算法模拟，后续还可以用继承+虚函数多态实现更复杂的AI:

如图所示，游戏会展示牌桌当前状态，包括公共牌和你的手牌。

用户控件和个人信息显示在屏幕底部。

公共牌和底池金额显示在牌桌中央。

当一轮游戏结束时，屏幕中央会显示获胜者，新的一轮将在5秒后自动开始。


