#include "GameScene.h"
#include "../Controller/GameController.h"
#include "ui/CocosGUI.h" // 如果使用按钮组件

USING_NS_CC;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // 1. 设置背景 (对应设计分辨率 1080x2080)
    setupBackground();

    // 2. 初始化游戏布局 (摆放主牌区和底牌)
    initGameLayout();

    // 3. 设置 UI (回退按钮)
    setupUI();

    return true;
}

void GameScene::setupBackground() {
    //背景图
    auto background = Sprite::create("res/card_general.png");
    if (background) {
        background->setPosition(Vec2(540, 1040)); // 居中放置
        this->addChild(background, -1);
    }
}

void GameScene::initGameLayout() {
    // 摆放示例卡牌

    // --- 底牌区 ---
    // 初始底牌：梅花 8
    addCardToScene(8, CardSuit::CLUB, false, Vec2(540, 300));

    // 备用牌堆 (视觉上的那一叠牌，牌背图片不需要拼，直接用 Sprite 即可)
    auto reserveStack = Sprite::create("res/card_general.png");
    if (reserveStack) {
        reserveStack->setPosition(Vec2(300, 300));
        this->addChild(reserveStack);
    }

    addCardToScene(1, CardSuit::HEART, false, Vec2(300, 300));

    // --- 主牌区  ---
    // 示例牌：梅花 4
    addCardToScene(4, CardSuit::CLUB, true, Vec2(300, 1400));

    // 示例牌：红桃 3
    addCardToScene(2, CardSuit::HEART, true, Vec2(540, 1400));

    // 示例牌：方块 9
    addCardToScene(9, CardSuit::DIAMOND, true, Vec2(780, 1400));
}

void GameScene::addCardToScene(int value, CardSuit suit, bool isTable, Vec2 position) {
    // 构建数据
    CardData data(value, suit, isTable);

    // 调用我们改写后的拼图 create 方法
    auto card = CardNode::create(data);

    if (card) {
        card->setPosition(position);
        this->addChild(card);

        // 如果是第一张摆放的底牌，需要告诉控制器
        if (!isTable && value == 8) {
            GameController::getInstance()->setHandTopCard(card);
        }
    }
}

void GameScene::setupUI() {
    // 创建“回退”按钮 (使用 Label 模拟简单按钮)
    auto undoLabel = Label::createWithSystemFont("UNDO (回退)", "Arial", 60);
    auto undoItem = MenuItemLabel::create(undoLabel, [](Ref* sender) {
        CCLOG("Undo button clicked");
        GameController::getInstance()->undo();
        });

    undoItem->setPosition(Vec2(900, 100)); // 放在右下角

    auto menu = Menu::create(undoItem, NULL);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 10);
}