#ifndef BLOCKWINDOW_H
#define BLOCKWINDOW_H

#include <QWidget>
#include <QTimer>
#include <QVector>
#include <QPointF>
#include<QMainWindow>
#include <QVBoxLayout>
#include"gameview.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "GameDefs.h"
#include "mapdata.h"

class BlockWindow : public QWidget
{
    Q_OBJECT

public:
    explicit BlockWindow(QWidget *parent = nullptr);
    ~BlockWindow() override;

    // 对外接口
    bool isTileSolid(int tileX, int tileY) const;
    int typeOfTile(int tileX, int tileY) const;//瓦片类型（用于交互）
    bool checkPlayerCollision(int x, int y, int width, int height) const;
    bool isPlayerOnGround(int x, int y, int width, int height) const;
    bool checkTileCollision(float x, float y, int width, int height) const;
    int playerOnGroundState(int x, int y, int width, int height) const;
    int tileSize() const { return TILE_SIZE; }
    Player* player() const { return m_player; }
    QVector<Enemy*> enemies() const { return m_enemies; }
    void addBullet(Bullet* bullet) { m_bullets.append(bullet); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void updateGame();

private:
    // 地图相关
    int imgOfTile(int tileX, int tileY) const;//瓦片图形（用于呈现地图）
    const int m_tileSize = TILE_SIZE;
    const int m_mapWidth = MAP_WIDTH_TILES;
    const int m_mapHeight = MAP_HEIGHT_TILES;
    mapdata m_map;
    QVector<QVector<int>> m_mapData;
    QGraphicsScene* Scene;
    GameView* View;

    // 游戏对象
    Player* m_player = nullptr;
    QVector<Enemy*> m_enemies;
    QVector<Bullet*> m_bullets;
    QTimer* m_gameTimer = nullptr;

    // 初始化
    void initMap();
    void initEnemies(); // 初始化敌人

    // 清理死亡对象
    void cleanupDeadObjects();
};

#endif // BLOCKWINDOW_H
