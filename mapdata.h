#ifndef MAPDATA_H
#define MAPDATA_H
#include<QJsonDocument>
#include<QJsonArray>
#include<QJsonParseError>
#include<QJsonObject>
#include<QFile>
#include<QString>
#include <QJsonObject>
#include<QVector>
#include"sqlhandle.h"
#include<unordered_map>
#include"tile.h"
class mapdata{
public:
    mapdata(QString JSONPATH=":/TiledImg.json");
    ~mapdata()=default;
    int width()const{return Width;};
    int height()const{return Height;};
    int tileWidth()const{return TileWidth;};
    int tileHeight()const{return TileHeight;};
    int Firstgid()const{return firstgid;};
    tile getTile(int Id){return Tile[Id];};
    QVector<QVector<int>> RealMap;
    QVector<QVector<QVector<int>>> MapLayer;
private:
    sqlhandle SQLOpen;
    int firstgid;
    int Width,Height;
    int TileWidth,TileHeight;
    std::unordered_map<int,tile> Tile;
    QFile JsonFile;
    QJsonDocument JsonMap;
    QJsonParseError JsonErr;
};

#endif // MAPDATA_H
