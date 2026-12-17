"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.Exec = exports.Init = void 0;
var xml = require("../Xml/XmlBase");
function DumpSceneInfoItem(item) {
    var sWriteData = "";
    sWriteData += "\r\n    <SceneInfo ";
    for (var key in item) {
        if (!(item[key] instanceof Array)) {
            sWriteData += key + "=\"" + item[key] + "\" ";
        }
    }
    sWriteData += ">";
    for (var key in item) {
        if ((item[key] instanceof Array)) {
            sWriteData += "\r\n        <" + key + ">";
            var tmp = item[key];
            for (var i = 0; i < tmp.length; i++) {
                var childitem = tmp[i];
                sWriteData += "\r\n            <Item ";
                for (var childkey in childitem) {
                    sWriteData += childkey + "=\"" + childitem[childkey] + "\" ";
                }
                sWriteData += "/>";
            }
            sWriteData += "\r\n        </" + key + ">";
        }
    }
    sWriteData += "\r\n    </SceneInfo>";
    return sWriteData;
}
function DumpSceneInfo() {
    var sData = "";
    var majormapcfg = global.cfg.场景配置.地图配置.基础大陆通用配置;
    var minormapcfg = global.cfg.场景配置.地图配置.野外通用配置;
    //生成主城
    global.func.EnumMajors((major) => {
        var mapcfg = global.func.ObjectClone(majormapcfg);
        mapcfg.id = global.func.MajorMapId(major);
        mapcfg.name = global.func.MajorMapName(major);
        sData += DumpSceneInfoItem(mapcfg);
    });
    //生成野外
    global.func.EnumMajorMinors((major, minor) => {
        global.func.EnumMapCells((cellname, cell) => {
            var mapcfg = global.func.ObjectClone(minormapcfg);
            mapcfg.id = global.func.MinorMapId(major, minor, cell);
            mapcfg.name = global.func.MinorMapName(major, minor, cellname);
            sData += DumpSceneInfoItem(mapcfg);
        });
    });
    return sData;
}
function DumpSceneMonGenItem(item) {
    var sWriteData = "";
    sWriteData += "\r\n    <Map ";
    for (var key in item) {
        if (!(item[key] instanceof Array)) {
            sWriteData += key + "=\"" + item[key] + "\" ";
        }
    }
    sWriteData += ">";
    for (var key in item) {
        if ((item[key] instanceof Array)) {
            var tmp = item[key];
            for (var i = 0; i < tmp.length; i++) {
                var childitem = tmp[i];
                sWriteData += "\r\n        <Item ";
                for (var childkey in childitem) {
                    sWriteData += childkey + "=\"" + childitem[childkey] + "\" ";
                }
                sWriteData += "/>";
            }
        }
    }
    sWriteData += "\r\n    </Map>";
    return sWriteData;
}
function DumpSceneMonGenRule() {
    var sData = "";
    var minormapmongen = global.cfg.场景配置.刷新配置.野外刷怪配置;
    //枚举野外地图
    global.func.EnumMajorMinors((major, minor) => {
        global.func.EnumMapCells((cellname, cell) => {
            //枚举刷怪配置
            //获取指定地图刷怪配置
            //生成刷怪信息
            var item = minormapmongen[cellname];
            var gencfg = {};
            gencfg.mapid = global.func.MinorMapId(major, minor, cell);
            gencfg.items = [];
            for (var i = 0; i < item.length; i++) {
                var monids = [];
                global.func.EnumMonsterKindFormats((format, index) => {
                    monids.push(global.func.MonsterId(major, minor, item[i].mon, index));
                }, item[i].mon);
                var cfg = {};
                cfg.mondbid = 0;
                cfg.name = "";
                cfg.x = item[i].pos.x;
                cfg.y = item[i].pos.y;
                cfg.range = item[i].pos.r;
                cfg.count = item[i].count;
                cfg.refreshongen = item[i].refreshongen || 0;
                cfg.refreshinterval = item[i].refreshinterval;
                cfg.refreshtimes = item[i].refreshtimes || 0;
                if (item[i].count == 1 || (item[i].count > 1 && monids.length == 1)) {
                    cfg.mondbid = monids[0];
                    gencfg.items.push(cfg);
                }
                else {
                    var tempindex = 0;
                    for (var j = 0; j < item[i].count; j++) {
                        var tempcfg = global.func.ObjectClone(cfg);
                        tempcfg.mondbid = monids[tempindex % monids.length];
                        tempcfg.count = 1;
                        tempindex++;
                        gencfg.items.push(tempcfg);
                    }
                }
            }
            sData += DumpSceneMonGenItem(gencfg);
        });
    });
    return sData;
}
function DumpMapRes() {
    /*
    
    #define GameMapWidthMax						(2048)
    #define GameMapHeightMax					(2048)

    typedef struct GameMapHead
    {
        int								nWidth;
        int								nHeight;
        int								nExValues[20];
    }*PGameMapHead;

    typedef struct GameMapBlockInfo
    {
        uint							uTileTextureIndex;						//地砖纹理索引，
        uint							uDecorationModIndex;					//地面装饰物模型索引，模型放置坐标为坐标点中心坐标
        uint							uBuildModIndex;							//地面建筑模型索引，模型放置坐标为坐标点中心坐标
        byte							cbMoveAble;
    }*PGameMapBlockInfo;

    */
    var sSavePath = "Maps/";
    var maprescfgs = global.cfg.场景配置.地图资源列表;
    var pfnBufferWriteInt32 = (buffer, value) => {
        buffer.writeInt32LE(value, buffer.xxxxxoffset);
        buffer.xxxxxoffset += 4;
    };
    var pfnBufferWriteInt8 = (buffer, value) => {
        buffer.writeInt8(value, buffer.xxxxxoffset);
        buffer.xxxxxoffset += 1;
    };
    var pfnWriteHead = (buffer, width, height) => {
        buffer.xxxxxoffset = 0;
        pfnBufferWriteInt32(buffer, width);
        pfnBufferWriteInt32(buffer, height);
        for (var i = 0; i < 20; i++) {
            pfnBufferWriteInt32(buffer, 0);
        }
    };
    var pfnWriteBlock = (buffer, width, height) => {
        for (var i = 0; i < width; i++) {
            for (var j = 0; j < height; j++) {
                pfnBufferWriteInt32(buffer, 0);
                pfnBufferWriteInt32(buffer, 0);
                pfnBufferWriteInt32(buffer, 0);
                pfnBufferWriteInt8(buffer, 0);
            }
        }
    };
    for (var i = 0; i < maprescfgs.length; i++) {
        var item = maprescfgs[i];
        var mapheadsize = item.width * item.height * 4 + 20 * 4;
        var mapblocksize = item.width * item.height * (4 + 4 + 4 + 1);
        var buffer = Buffer.alloc(mapheadsize + mapblocksize);
        //写入地图头
        pfnWriteHead(buffer, item.width, item.height);
        pfnWriteBlock(buffer, item.width, item.height);
        var mapfile = sSavePath + item.id + ".map";
        xml.WriteBinary(mapfile, buffer);
    }
}
function Init() {
}
exports.Init = Init;
function Exec() {
    var sSceneInfo = DumpSceneInfo();
    xml.Write("Scene/SceneInfo.xml", sSceneInfo);
    var sSceneMonGen = DumpSceneMonGenRule();
    xml.Write("Scene/SceneMonGenRule.xml", sSceneMonGen);
    DumpMapRes();
}
exports.Exec = Exec;
//# sourceMappingURL=Scene.js.map