#include "BlockWindow.h"
#include <QPainter>
#include <QKeyEvent>
#include <QDebug>

BlockWindow::BlockWindow(QWidget *parent)
    : QWidget(parent)
{
    // 窗口设置（1024×1024）
    setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    setWindowTitle("2D Platformer (32×32地图/32×64人物)");
    setFocusPolicy(Qt::StrongFocus);

    // 初始化地图
    initMap();

    // 初始化玩家
    m_player = new Player(this, this);

    // 初始化敌人
    initEnemies();

    // 游戏定时器（60FPS）
    m_gameTimer = new QTimer(this);
    connect(m_gameTimer, &QTimer::timeout, this, &BlockWindow::updateGame);
    m_gameTimer->start(16);
    QRectF rect(0,0,m_map.width()*32,32*m_map.height());
    View=new GameView(this);
    auto *lay = new QVBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);
    lay->setSpacing(0);
    lay->addWidget(View);
    setLayout(lay);
    Scene=new QGraphicsScene(rect,this);
    //View->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //View->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    for(int i=0;i<m_map.MapLayer.size();i++){
        QPixmap AllTile(32*m_map.width(),32*m_map.height());
        AllTile.fill(Qt::transparent);
        QPainter Painter(&AllTile);
        int PointX=0,PointY=0;
        for(auto &cow:m_map.MapLayer[i]){
            for(auto &_Id:cow){
                if(_Id==0){PointX+=32;continue;}
                tile tmp=m_map.getTile(_Id-m_map.Firstgid());
                //qDebug() << "tile img isNull? " << tmp.Img().isNull() << " w/h:" << tmp.Width() << tmp.Height();
                /*Join->setPos(PointX,PointY);
                Scene->addItem(Join);*/
                Painter.drawPixmap(PointX,PointY,tmp.Width(),tmp.Height(),tmp.Img());
                PointX+=32;
            }PointY+=32;
            qDebug()<<PointY;
            PointX=0;
        }Painter.end();
        QGraphicsPixmapItem *Tilemap=Scene->addPixmap(AllTile);
        Tilemap->setZValue(i);
    }
    View->setScene(Scene);
    View->show();
    View->centerOn(512,372);
}

BlockWindow::~BlockWindow()
{
    // 释放内存
    delete m_player;
    for (Enemy* enemy : m_enemies) delete enemy;
    for (Bullet* bullet : m_bullets) delete bullet;
    delete m_gameTimer;
}

void BlockWindow::initMap()
{
    m_mapData=m_map.RealMap;
    // 初始化32×32地图数据（0=空气，1=有形的空气，2=方块，3=地刺，4=治疗方块）
    //m_mapData.resize(m_mapHeight);

    /*for (int i = 0; i < m_mapHeight; ++i) {
        m_mapData[i].resize(m_mapWidth);
        for (int j = 0; j < m_mapWidth; ++j) {
            // 最底层（第31行）全实心
            m_mapData[i][j] = (i == m_mapHeight - 1) ? 2 : 0;
        }
    }

    for(int i=12;i<=20;i++) m_mapData[23][i] = 0;
    m_mapData[23][8] =4;
    m_mapData[23][9] =4;
    m_mapData[23][16] =3;
    m_mapData[23][17] =3;

    m_mapData[18][8] = 5;
    m_mapData[18][9] = 5;
    for(int i=12;i<=20;i++) m_mapData[18][i] = 1;
*/
    // 自定义障碍物（示例）
    // 平台1：第25行，5-15列
    //for (int j = 5; j < 15; ++j) m_mapData[25][j] = 1;
    // 平台2：第20行，20-30列
    //for (int j = 20; j < 30; ++j) m_mapData[20][j] = 1;
    // 柱子：第15行，10-12列
    //for (int i = 10; i < 16; ++i) m_mapData[i][10] = 1;
    //for (int i = 10; i < 16; ++i) m_mapData[i][11] = 1;
    //for (int i = 10; i < 16; ++i) m_mapData[i][12] = 1;
    // 零散方块
    // m_mapData[18][8] = 1;
    // m_mapData[18][9] = 1;
    // m_mapData[17][15] = 1;
    // m_mapData[26][4] = 1;
    // m_mapData[27][3] = 1;
    // m_mapData[28][2] = 1;
    // m_mapData[29][1] = 1;
    // m_mapData[31][12] = 0;
    // m_mapData[30][11] = 1;
    // m_mapData[30][13] = 1;
}

void BlockWindow::initEnemies()
{
    m_enemies.append(new Enemy(this, QPointF(900, 512), 700, 950));
    m_enemies.append(new Enemy(this, QPointF(950, 300), 700, 950));
    m_enemies.append(new Enemy(this, QPointF(700, 300), 700, 950));
}

bool BlockWindow::isTileSolid(int tileX, int tileY) const
{
    // 边界规则：超出地图视为实心墙
    qDebug()<<"!"<<tileY<<tileX<<m_mapData[tileY][tileX];
    if (tileX < 0 || tileY < 0 || tileX >= m_mapWidth || tileY >= m_mapHeight) {
        return true;
    }
    return m_mapData[tileY][tileX] >= 2;
}

int BlockWindow::typeOfTile(int tileX, int tileY) const
{
    if (tileX < 0 || tileY < 0 || tileX >= m_mapWidth || tileY >= m_mapHeight)
    {
        return 2;
    }
    qDebug()<<"?"<<tileY<<tileX;
    switch (m_mapData[tileY][tileX])//返回值越大，优先级越高（覆盖）
    {
        case 0://空气
            return 0;
            break;
        case 1://空气墙
            return 0;
        case 2://方块
            return 1;
        case 13://地刺
            return 2;
        case 14://治疗方块
            return 3;
        case 15://弹簧方块
            return 4;
        case 16://传送门（待实现）
            return 5;
        default:
            return 0;
            break;
    }
}

int BlockWindow::imgOfTile(int tileX, int tileY) const
{
    if (tileX < 0 || tileY < 0 || tileX >= m_mapWidth || tileY >= m_mapHeight)
    {
        return 2;
    }
    qDebug()<<"!"<<tileY<<tileX;
    switch (m_mapData[tileY][tileX])//返回值越大，优先级越高（覆盖）
    {
    case 0://空气
        return 0;
        break;
    case 1://空气墙
        return 0;
    case 2://方块
        return 1;
    case 13://地刺
        return 2;
    case 14://治疗方块
        return 3;
    case 15://弹簧方块
        return 4;
    case 16://传送门（待实现）
        return 5;
    default:
        return 0;
        break;
    }
}


bool BlockWindow::checkPlayerCollision(int x, int y, int width, int height) const
{


    int tileXMin = x / m_tileSize;
    int tileXMax = (x + width - 1) / m_tileSize;//细节-1注意
    int tileYMin = y / m_tileSize;
    int tileYMax = (y + height - 1) / m_tileSize;

    //防止数组越界
    tileXMin = std::max(tileXMin, 0);
    tileXMax = std::min(tileXMax, m_mapWidth - 1);
    tileYMin = std::max(tileYMin, 0);
    tileYMax = std::min(tileYMax, m_mapHeight - 1);

    //遍历所有被矩形覆盖的瓦片，防止中间被忽略了！！
    for (int tileY = tileYMin; tileY <= tileYMax; ++tileY)
    {
        for (int tileX = tileXMin; tileX <= tileXMax; ++tileX)
        {
            if (isTileSolid(tileX, tileY))
            {
                return true;
            }
        }
    }

    return false;


}

bool BlockWindow::isPlayerOnGround(int x, int y, int width, int height) const
{
    int footY = y + height;
    int startTileX = x / m_tileSize;
    int endTileX = (x + width - 1) / m_tileSize;
    int footTileY = footY / m_tileSize;

    for(int nowTileX = startTileX; nowTileX <= endTileX; nowTileX++)
    {
        if(isTileSolid(nowTileX, footTileY))
        {
            return true;
        }
    }

    return false;
}

int BlockWindow::playerOnGroundState(int x, int y, int width, int height) const
{
    int onGroundState = 0;

    int footY = y + height;
    int startTileX = x / m_tileSize;
    int endTileX = (x + width - 1) / m_tileSize;
    int footTileY = footY / m_tileSize;

    for(int nowTileX = startTileX; nowTileX <= endTileX; nowTileX++)
    {
        if(onGroundState < typeOfTile(nowTileX, footTileY))//返回值越大，优先级越高（覆盖）
        {
            onGroundState = typeOfTile(nowTileX, footTileY);
        }
    }

    if(!isPlayerOnGround(x, y, width, height)) onGroundState = -1;

    return onGroundState;
}

bool BlockWindow::checkTileCollision(float x, float y, int width, int height) const
{
    int pixelX = static_cast<int>(x);
    int pixelY = static_cast<int>(y);


    int tileXMin = pixelX / m_tileSize;
    int tileXMax = (pixelX + width - 1) / m_tileSize;//-1细节
    int tileYMin = pixelY / m_tileSize;
    int tileYMax = (pixelY + height - 1) / m_tileSize;

    //防止数组越界
    tileXMin = std::max(tileXMin, 0);
    tileXMax = std::min(tileXMax, m_mapWidth - 1);
    tileYMin = std::max(tileYMin, 0);
    tileYMax = std::min(tileYMax, m_mapHeight - 1);

    //扫描所有被矩形覆盖的瓦片
    for (int tileY = tileYMin; tileY <= tileYMax; ++tileY)
    {
        for (int tileX = tileXMin; tileX <= tileXMax; ++tileX)
        {
            // 只要有一个瓦片实心，就是碰撞了
            if (isTileSolid(tileX, tileY))
            {
                return true;
            }
        }
    }

    return false;
}

void BlockWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 1. 绘制背景
    painter.setBrush(Qt::lightGray);
    painter.drawRect(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // 2. 绘制地图
    /*for (int i = 0; i < m_mapHeight; ++i) {
        for (int j = 0; j < m_mapWidth; ++j) {
            if (imgOfTile(j, i) == 1) {
                painter.setBrush(Qt::darkGray);
                painter.setPen(Qt::black);
                painter.drawRect(j * m_tileSize, i * m_tileSize, m_tileSize, m_tileSize);
            }
            else if (imgOfTile(j, i) == 2) {
                painter.setBrush(Qt::red);
                painter.setPen(Qt::black);
                painter.drawRect(j * m_tileSize, i * m_tileSize, m_tileSize, m_tileSize);
            }
            else if (imgOfTile(j, i) == 3) {
                painter.setBrush(Qt::green);
                painter.setPen(Qt::black);
                painter.drawRect(j * m_tileSize, i * m_tileSize, m_tileSize, m_tileSize);
            }
            else if (imgOfTile(j, i) == 4) {
                painter.setBrush(Qt::blue);
                painter.setPen(Qt::black);
                painter.drawRect(j * m_tileSize, i * m_tileSize, m_tileSize, m_tileSize);
            }
        }
    }*/


    qDebug()<<1;
    // 3. 绘制玩家
    m_player->draw(painter);
    // 4. 绘制敌人
    for (Enemy* enemy : m_enemies) {
        enemy->draw(painter);
    }
    // 5. 绘制子弹
    for (Bullet* bullet : m_bullets) {
        bullet->draw(painter);
    }

    //for debug
    painter.setPen(Qt::green); // 字体颜色（绿色醒目）
    painter.setFont(QFont("Arial", 24, QFont::Bold)); // 字体：24号加粗
    QString hpText1 = QString("Debug1: %1").arg(m_player->debug1());
    painter.drawText(10, 35, hpText1); // 位置：左上角(10,35)，避免贴边
    painter.setPen(Qt::green); // 字体颜色（绿色醒目）
    painter.setFont(QFont("Arial", 24, QFont::Bold)); // 字体：24号加粗
    QString hpText2 = QString("Debug2: %1").arg(m_player->debug2()?"true":"false");
    painter.drawText(10, 75, hpText2); // 位置：左上角(10,35)，避免贴边
    painter.setPen(Qt::green); // 字体颜色（绿色醒目）
    painter.setFont(QFont("Arial", 24, QFont::Bold)); // 字体：24号加粗
    QString hpText3 = QString("Debug3: %1").arg(m_player->debug3()?"true":"false");
    painter.drawText(10, 105, hpText3); // 位置：左上角(10,35)，避免贴边
}

void BlockWindow::keyPressEvent(QKeyEvent *event)
{
    m_player->handleKeyPress(event);
    if (event->key() == Qt::Key_Escape) {
        close();
    }
}

void BlockWindow::keyReleaseEvent(QKeyEvent *event)
{
    m_player->handleKeyRelease(event);
}

void BlockWindow::updateGame()
{
    // 1. 更新玩家
    m_player->update(16.0f / 1000.0f);

    // 2. 更新敌人
    for (Enemy* enemy : m_enemies) {
        enemy->update();
    }

    // 3. 更新子弹
    for (Bullet* bullet : m_bullets) {
        bullet->update();
    }

    // 4. 清理死亡对象（避免内存泄漏）
    cleanupDeadObjects();

    // 5. 刷新界面
    update();
}

void BlockWindow::cleanupDeadObjects()
{
    // 清理死亡敌人
    try{
    for (int i = m_enemies.size() - 1; i >= 0; --i) {
        if (!m_enemies[i]->isAlive()) {
            delete m_enemies.takeAt(i);
        }
    }

    // 清理死亡子弹
    for (int i = m_bullets.size() - 1; i >= 0; --i) {
        if (!m_bullets[i]->isAlive()) {
            delete m_bullets.takeAt(i);
        }
    }
    }catch(...){
        qDebug()<<"#!@#E@";}
}
