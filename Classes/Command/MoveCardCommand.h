#ifndef __MOVE_CARD_COMMAND_H__
#define __MOVE_CARD_COMMAND_H__

#include "ICommand.h"
#include "cocos2d.h"
#include "../View/CardNode.h"

class MoveCardCommand : public ICommand {
public:
    // 构造时记录：被移动的牌、移动前的位置、目标位置、以及之前的底牌
    MoveCardCommand(CardNode* card, cocos2d::Vec2 startPos, cocos2d::Vec2 targetPos, CardNode* prevTop);

    virtual void execute() override;
    virtual void undo() override;

private:
    CardNode* m_card;           // 当前操作的牌
    CardNode* m_prevTopCard;    // 操作前的旧底牌
    cocos2d::Vec2 m_startPos;   // 起点
    cocos2d::Vec2 m_targetPos;  // 终点
};

#endif