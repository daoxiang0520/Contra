#ifndef ENEMY_H
#define ENEMY_H

#include <QObject>
#include <QPainter>
#include <QPixmap>
#include <QPointF>
#include "GameDefs.h"

// 前置声明
class BlockWindow;
class Bullet;

class Enemy : public QObject
{
    Q_OBJECT
public:
    explicit Enemy(BlockWindow* window, QPointF pos, float moveLeftBound,
                   float moveRightBound, QObject *parent = nullptr);

    // 核心方法
    void update();
    void draw(QPainter& painter);
    void takeDamage(int damage);  // 扣血
    bool isAlive() const { return m_hp > 0 && m_isAlive; }
    QRectF rect() const;          // 碰撞盒

private:
    BlockWindow* m_window;        // 游戏窗口
    QPointF m_pos;                // 位置
    const int m_width = ENEMY_WIDTH;  // 宽度
    const int m_height = ENEMY_HEIGHT;// 高度
    int m_hp = ENEMY_MAX_HP;      // 生命值
    float m_moveSpeed = ENEMY_SPEED; // 移动速度
    float m_leftBound;            // 左移动边界
    float m_rightBound;           // 右移动边界
    Direction m_dir = Direction::Right; // 移动朝向
    bool m_isAlive = true;        // 是否存活
    int m_deathFrame = 0;         // 死亡动画帧数（消失前显示）

    // 子弹发射相关
    int m_fireCooldown = FIRE_COOLDOWN; // 发射冷却
    int m_currentCooldown = 0;          // 当前冷却
    int m_bulletDamage = ENEMY_BULLET_DAMAGE;

    // 图片
    QPixmap m_imgNormal;          // 普通图片
    QPixmap m_imgDeath;           // 死亡图片

    // 辅助方法
    void move();                  // 往返移动
    void checkPlayerAndFire();    // 检测玩家并发射子弹
    void die();                   // 死亡处理
};

#endif // ENEMY_H
