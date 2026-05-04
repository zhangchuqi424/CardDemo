#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "CardNode.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    virtual bool init() override;

    // 辅助方法：快速创建并添加一张牌到指定位置
    void addCardToScene(int value, CardSuit suit, bool isTable, cocos2d::Vec2 position);

    CREATE_FUNC(GameScene);

private:
    void setupBackground();
    void setupUI();
    void initGameLayout();
};

#endif // __GAME_SCENE_H__