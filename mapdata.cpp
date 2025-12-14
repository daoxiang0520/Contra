#include"mapdata.h"
#include<iostream>
mapdata::mapdata(QString JSONPATH):
    JsonFile(JSONPATH)
{
    QByteArray PriData;
    if(JsonFile.open(QIODevice::ReadOnly)) {
        PriData = JsonFile.readAll();
        JsonFile.close();
    }PriData=SQLOpen.JSONQuery(1).toUtf8();
    JsonMap=QJsonDocument::fromJson(PriData,&JsonErr);
    if (JsonErr.error != QJsonParseError::NoError){
        throw std::runtime_error(JsonErr.errorString().toStdString());;
    }if(JsonMap.isNull()){
        throw std::runtime_error("NullJson");;
    }
    QJsonObject Root=JsonMap.object();
    Width=Root.value("width").toInt();
    Height=Root.value("height").toInt();
    TileWidth=Root.value("tilewidth").toInt();
    TileHeight=Root.value("tileheight").toInt();

    QJsonArray TileSet=Root.value("tilesets").toArray();
    for(const auto& Tile_v:TileSet){
        if(Tile_v.isObject()){
            QJsonObject TileObj=Tile_v.toObject();
            if(TileObj.contains("tiles")){
                QJsonArray TileAttr=TileObj.value("tiles").toArray();
                for(const auto& Attr_v:TileAttr){
                    QJsonObject Attr=Attr_v.toObject();
                    Tile.emplace(Attr.value("id").toInt(),tile(
                                      Attr.value("id").toInt(),
                                      ":/"+Attr.value("image").toString(),//着重注意资源路径
                                      Attr.value("imagewidth").toInt(),
                                      Attr.value("imageheight").toInt(),
                                      Attr.value("type").toString()
                                        ));
                }
            }
            if(TileObj.contains("firstgid"))firstgid=TileObj.value("firstgid").toInt();
        }
    }

    QJsonArray Layer=Root.value("layers").toArray();
    for(const auto& LayerValue:Layer){
        if(LayerValue.isObject()){
            QJsonObject Layer_v=LayerValue.toObject();
            if(Layer_v.contains("data")){
                QJsonArray datas=Layer_v.value("data").toArray();
                int y=0;
                QVector<int> tmp;
                QVector<QVector<int>> TMP;
                for(const auto& DataTile:datas){
                    tmp.push_back(DataTile.toInt());
                    y++;
                    if(y>=Width)TMP.push_back(tmp),tmp.clear(),y=0;
                }MapLayer.push_back(TMP);
                if(Layer_v.contains("name"))if(Layer_v.value("name").toString()=="Map")RealMap=TMP;
                TMP.clear();
            }
        }
    }
}
