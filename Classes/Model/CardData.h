#ifndef __CARD_DATA_H__
#define __CARD_DATA_H__

//定义花色枚举
enum class CardSuit {
    SPADE = 1,  // 黑桃 (黑色)
    HEART = 2,  // 红桃 (红色)
    CLUB = 3,   // 梅花 (黑色)
    DIAMOND = 4 // 方块 (红色)
};

// 卡牌数据结构
struct CardData {
    int value;           // 卡牌点数,为数字
    CardSuit suit;       //花色
    bool isTableCard;    // 区域标识：true代表是主牌区(上方的牌)，false代表是底牌区(下方的牌)

    // 构造函数
    CardData(int val = 1, CardSuit s = CardSuit::SPADE,bool isTable = true) : value(val),suit(s), isTableCard(isTable) {}
};

#endif // __CARD_DATA_H__