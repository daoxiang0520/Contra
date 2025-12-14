#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>
#include <QPainter>
#include <QKeyEvent>
#include <QPixmap>
#include <QPointF>
#include "GameDefs.h"
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>
#include <QFile>
#include <QDebug>
#include <QList>

// 前置声明
class BlockWindow;

class Player : public QObject
{
    Q_OBJECT
public:
    explicit Player(BlockWindow *window, QObject *parent = nullptr);

    // 核心方法
    void handleKeyPress(QKeyEvent *event);
    void handleKeyRelease(QKeyEvent *event);
    void update(float deltaTime);
    void draw(QPainter &painter);
    void takeDamage(int damage); // 扣血
    bool isAlive() const { return m_hp > 0; }
    QRectF rect() const;         // 碰撞盒
    QPointF pos() const { return QPointF(m_x, m_y); }
    int x() const { return m_x; }
    int y() const { return m_y; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    int debug1() {return m_currentSpikeCooldown;}
    int debug2() {return m_isOnGround;}
    int debug3() {return m_isOnSpring;}
    QJsonObject toJsonObject() const;

private:
    BlockWindow *m_window;       // 关联的窗口
    int m_x, m_y;                // 位置
    const int m_width = PLAYER_WIDTH;  // 宽度
    const int m_height = PLAYER_HEIGHT;// 高度
    int m_vx;                // 水平速度
    int m_vy;                    // 垂直速度

    // 扩展属性
    int m_hp = PLAYER_MAX_HP;    // 生命值
    int m_maxHP = PLAYER_MAX_HP;    // 允许的最大生命值
    Direction m_dir = Direction::Right; // 朝向
    int m_spikeCooldown = SPIKE_COOLDOWN; // 地刺受伤冷却
    int m_currentSpikeCooldown = 0;   // 当前地刺受伤冷却
    int m_healingCooldown = HEALING_COOLDOWN; // 治疗冷却
    int m_currentHealingCooldown = 0;   // 当前治疗冷却

    //子弹相关
    int m_fireCooldown = FIRE_COOLDOWN; // 发射冷却
    int m_currentFireCooldown = 0;   // 当前发射冷却
    int m_bulletDamage = PLAYER_BULLET_DAMAGE; //当前子弹伤害
    int m_fireBulletMode = 2; //子弹发射模式（0为默认，1为并排子弹，2为五向子弹）

    // 状态
    bool m_isLeftPressed = false;
    bool m_isRightPressed = false;
    bool m_isJumpPressed = false;
    bool m_isFirePressed = false; // 发射子弹按键
    bool m_isFireModeChangedTriggered = false; // 更换子弹模式按键（待维护）
    bool m_isJumping = false;
    bool m_isOnGround = false;
    bool m_isOnSpike = false;
    bool m_isOnHealing = false;
    bool m_isOnSpring = false;
    bool m_willSoonOnGround = false;
    int m_jumpBufferFrames = 0;  // 跳跃缓冲帧
    int m_walkingStateNumber = 0;//帧数字

    // 动画
    QPixmap m_imgRight;          // 朝右图片
    QPixmap m_imgLeft;           // 朝左图片
    int m_currentFrame = 0;
    int m_frameCounter = 0;

    // 辅助方法
    void resolveHorizontalCollision();
    void resolveVerticalCollision();
    void detectSpike();
    void detectHealing();
    void detectSpring();
    bool checkCollision(int x, int y);
    void updateAnimation();
    void fireBullet();           // 发射子弹
    void changeFireMode();      //改变发射方式
};

#endif // PLAYER_H
