#ifndef __I_COMMAND_H__
#define __I_COMMAND_H__

class ICommand {
public:
    virtual ~ICommand() {}
    virtual void execute() = 0; // 正向执行：卡牌飞到底牌位
    virtual void undo() = 0;    // 反向执行：卡牌飞回原位
};

#endif