#include "MoveCardCommand.h"
#include "../Controller/GameController.h"

USING_NS_CC;

MoveCardCommand::MoveCardCommand(CardNode* card, Vec2 startPos, Vec2 targetPos, CardNode* prevTop)
    : m_card(card), m_startPos(startPos), m_targetPos(targetPos), m_prevTopCard(prevTop) {
}

void MoveCardCommand::execute() {
    //把当前移动的牌提到最上层
    m_card->setLocalZOrder(100);

    // 需求：平滑移动 (MoveTo)
    auto move = MoveTo::create(0.3f, m_targetPos);
    m_card->runAction(move);

    // 通知控制器更新当前的底牌
    GameController::getInstance()->setHandTopCard(m_card);
}

void MoveCardCommand::undo() {
    // 需求3：反着平移回原位
    auto moveBack = MoveTo::create(0.3f, m_startPos);
    m_card->runAction(moveBack);

    // 恢复旧的底牌状态
    GameController::getInstance()->setHandTopCard(m_prevTopCard);
}