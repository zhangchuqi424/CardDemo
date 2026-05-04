#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "../View/CardNode.h"
#include "../Command/ICommand.h"
#include <vector>

class GameController {
public:
    static GameController* getInstance();

    // 当卡牌被点击时
    void onCardClicked(CardNode* clickedCard);

    // 执行回退操作
    void undo();

    // 设置/获取当前手牌区的顶部牌
    void setHandTopCard(CardNode* card) { m_handTopCard = card; }
    CardNode* getHandTopCard() { return m_handTopCard; }

private:
    GameController() : m_handTopCard(nullptr) {}
    static GameController* _instance;

    CardNode* m_handTopCard;             // 当前底牌位上的牌
    std::vector<ICommand*> m_undoStack;  // 回退栈
};

#endif