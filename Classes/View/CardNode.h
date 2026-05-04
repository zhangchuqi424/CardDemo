#ifndef __CARD_NODE_H__
#define __CARD_NODE_H__

#include "cocos2d.h"
#include "../Model/CardData.h"

// 卡牌节点类，继承自 Sprite
class CardNode : public cocos2d::Sprite {
public:
    // 静态创建方法
    static CardNode* create(const CardData& data);

    // 初始化方法
    virtual bool init(const CardData& data);

    // 获取内部数据
    CardData getCardData() const { return m_data; }

private:
    CardData m_data; // 卡牌的数值和状态信息

    // 触摸事件回调
    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
};

#endif // __CARD_NODE_H__