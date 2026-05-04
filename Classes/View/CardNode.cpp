#include "CardNode.h"
#include "../Controller/GameController.h" 

USING_NS_CC;

// 创建卡牌的静态方法实现
CardNode* CardNode::create(const CardData& data) {
    CardNode* sprite = new (std::nothrow) CardNode();
    if (sprite && sprite->init(data)) {
        sprite->autorelease(); // 交给引擎的内存池管理
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

// 初始化实现
bool CardNode::init(const CardData& data) {
    // 加载空白底图
    if (!Sprite::initWithFile("res/card_general.png")) {
        return false;
    }

    // 绑定数据
    m_data = data;
    //获取底图尺寸，方便排版
    auto cardSize = this->getContentSize();

    //判断颜色
    std::string colorStr = (data.suit == CardSuit::SPADE || data.suit == CardSuit::CLUB) ? "black" : "red";

    //处理卡牌字符
    std::string valueStr;
    switch (data.value) {
    case 1:  valueStr = "A"; break;
    case 11: valueStr = "J"; break;
    case 12: valueStr = "Q"; break;
    case 13: valueStr = "K"; break;
    default: valueStr = StringUtils::format("%d", data.value); break;
    }
    //拼装大数字
    std::string bigNumFile = StringUtils::format("res/number/big_%s_%s.png", colorStr.c_str(), valueStr.c_str());
    auto bigNumSprite = Sprite::create(bigNumFile);
    if (bigNumSprite) {
        bigNumSprite->setPosition(Vec2(cardSize.width / 2, cardSize.height / 2)); // 放在底板正中心
        this->addChild(bigNumSprite);
    }

    //拼装小数字
    std::string smallNumFile = StringUtils::format("res/number/small_%s_%s.png", colorStr.c_str(), valueStr.c_str());
    auto smallNumSprite = Sprite::create(smallNumFile);
    if (smallNumSprite) {
        smallNumSprite->setPosition(Vec2(cardSize.width * 0.2f, cardSize.height * 0.8f));
        this->addChild(smallNumSprite);
    }
    //拼装花色
    std::string suitFile = "res/suits/spade.png";
    if (data.suit == CardSuit::HEART) suitFile = "res/suits/heart.png";
    else if (data.suit == CardSuit::CLUB) suitFile = "res/suits/club.png";
    else if (data.suit == CardSuit::DIAMOND) suitFile = "res/suits/diamond.png";

    auto suitSprite = Sprite::create(suitFile);
    if (suitSprite) {
        // 放在左上角小数字的下方
        suitSprite->setPosition(Vec2(cardSize.width * 0.8f, cardSize.height * 0.8f));
        this->addChild(suitSprite);
    }

    // 注册单点触摸事件 ,让卡牌能够被点击
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true); // 吞噬触摸，防止点击穿透到被压在下面的牌

    listener->onTouchBegan = CC_CALLBACK_2(CardNode::onTouchBegan, this);

    // 将监听器绑定到当前节点
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

// 触摸按下时的逻辑
bool CardNode::onTouchBegan(Touch* touch, Event* event) {
    // 获取手指点击在屏幕上的位置
    Vec2 touchLocation = touch->getLocation();

    // 判断手指是否点击在当前这张牌的矩形框内
    if (this->getBoundingBox().containsPoint(touchLocation)) {

        // 打印一条日志，测试点击是否成功 (按 F5 调试时会在控制台看到)
        CCLOG("Card Clicked! Value: %d, isTableCard: %d", m_data.value, m_data.isTableCard);

        // 通知 GameController 处理匹配和移动逻辑
         GameController::getInstance()->onCardClicked(this);

        return true;
    }
    return false; // 如果没点中这张牌，返回 false，引擎会继续去检查别的牌
}