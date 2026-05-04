# 🃏 纸牌消除游戏-简单点击匹配以及回退功能

![Cocos2d-x](https://img.shields.io/badge/Cocos2d--x-3.17-blue)
![C++](https://img.shields.io/badge/C++-11-orange)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20macOS-lightgrey)

基于 Cocos2d-x 3.17 引擎开发的纸牌消除游戏原型。实现了经典的“差1消除”规则，并引入**命令模式 (Command Pattern)** 实现了无限制的完美回退功能。

## ✨ 核心特性 / Features

* **差 1 消除逻辑**：点击桌面牌，若与底牌点数差为 1，则平滑移动并覆盖成为新底牌。
* **备用手牌无视规则**：点击备用手牌（如♥A），无视点数差限制，直接替换当前底牌。
* **无限回退系统 (Undo)**：基于 Command 模式，记录每一步的操作状态，支持连续点击回退直到初始状态。
* **动态资源拼装**：摒弃整图加载，采用 `1张空白底板 + 花色 + 散字` 的方式动态渲染 52 张扑克牌，极致优化内存。

## 🏗️ 架构设计 / Architecture

项目采用 **MVC** 分层架构设计，确保界面展示与底层逻辑彻底解耦：

* **Model (模型层)**: `CardData` 结构体，维护卡牌的点数、花色、状态。
* **View (视图层)**: `CardNode` 负责动态拼图渲染与触摸拦截；`GameScene` 负责 `1080*2080` 分辨率下的自适应布局。
* **Controller (控制层)**: `GameController` 作为单例，充当游戏大脑，处理规则校验。
* **Command (命令层)**: `MoveCardCommand` 将每次位移封装为独立对象，内部实现 `execute()` (执行) 与 `undo()` (回退)。

## 📁 核心目录结构 / Structure

```text
Classes/
  ├── Model/
  │    └── CardData.h            # 卡牌数据结构
  ├── View/
  │    ├── GameScene.h/.cpp      # 游戏主场景与排版
  │    └── CardNode.h/.cpp       # 卡牌精灵与触摸事件
  ├── Controller/
  │    └── GameController.h/.cpp # 核心逻辑与回退栈管理
  └── Command/
       ├── ICommand.h            # 命令接口基类
       └── MoveCardCommand.h/.cpp# 移动指令与撤销实现