#include "GameController.h"
#include "../Command/MoveCardCommand.h"

USING_NS_CC;

GameController* GameController::_instance = nullptr;

GameController* GameController::getInstance() {
    if (!_instance) _instance = new GameController();
    return _instance;
}

void GameController::onCardClicked(CardNode* clickedCard) {
    if (!m_handTopCard) return;

    if (clickedCard == m_handTopCard) return;

    bool canMove = false;

    // 需求2：桌面牌逻辑 - 判断点数差是否为1
    if (clickedCard->getCardData().isTableCard) {
        int diff = std::abs(clickedCard->getCardData().value - m_handTopCard->getCardData().value);
        if (diff == 1) {
            canMove = true;
        }
    }
    // 需求1：备用牌逻辑 - 直接替换
    else {
        canMove = true;
    }

    if (canMove) {
        // 创建移动命令（从当前位置飞向底牌位置）
        auto cmd = new MoveCardCommand(clickedCard, clickedCard->getPosition(), m_handTopCard->getPosition(), m_handTopCard);
        cmd->execute();

        // 压入栈，供回退使用
        m_undoStack.push_back(cmd);
    }
}

void GameController::undo() {
    // 需求3：连续多次点击回退
    if (!m_undoStack.empty()) {
        auto lastCmd = m_undoStack.back();
        lastCmd->undo();

        m_undoStack.pop_back();
        delete lastCmd; // 释放内存
    }
}