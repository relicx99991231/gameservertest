"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.Exec = exports.Init = void 0;
var xml = require("../Xml/XmlBase");
function DumpDropTableItem(item) {
    var sWriteData = "";
    sWriteData += "\r\n    <DropConfig ";
    var hasarrayitem = false;
    for (var key in item) {
        if (!(item[key] instanceof Array)) {
            sWriteData += key + "=\"" + item[key] + "\" ";
        }
        else {
            hasarrayitem = true;
        }
    }
    if (!hasarrayitem) {
        sWriteData += "/>";
    }
    else {
        sWriteData += ">";
        for (var key in item) {
            if ((item[key] instanceof Array)) {
                var tmp = item[key];
                for (var i = 0; i < tmp.length; i++) {
                    var childitem = tmp[i];
                    sWriteData += "\r\n        <Item ";
                    for (var childkey in childitem) {
                        if (childitem[childkey] instanceof Array) {
                            sWriteData += childkey + "=\"" + global.func.ArrayObjectToSplitString(childitem[childkey]) + "\" ";
                        }
                        else {
                            sWriteData += childkey + "=\"" + childitem[childkey] + "\" ";
                        }
                    }
                    sWriteData += "/>";
                }
            }
        }
        sWriteData += "\r\n    </DropConfig>";
    }
    return sWriteData;
}
function DumpMonsterDropTable() {
    var sWriteData = "";
    global.func.EnumMajorMinors((major, minor) => {
        for (var key in global.cfg.爆率配置.怪物爆率配置) {
            var item = global.cfg.爆率配置.怪物爆率配置[key];
            var dropcfg = {};
            dropcfg.id = global.func.MonsterDropId(major, minor, key);
            dropcfg.name = global.func.MonsterDropName(major, minor, key);
            dropcfg.items = [];
            for (var i = 0; i < item.length; i++) {
                var tmpitem = {};
                var name = item[i].name;
                tmpitem.rate = item[i].rate;
                tmpitem.times = item[i].times;
                tmpitem.countmin = item[i].countmin;
                tmpitem.countmax = item[i].countmax;
                tmpitem.goods = [];
                if (name == "装备") {
                    //生成装备权重
                    global.func.EnumEquipKinds((kind) => {
                        var gdsid = global.func.GoodsId(kind, major, minor);
                        var weight = global.cfg.爆率配置.物品爆率表配置.装备类型权重[kind.name];
                        tmpitem.goods.push({
                            id: gdsid,
                            weight: weight
                        });
                    });
                }
                else if (name == "等级丹") {
                    var kind = {
                        kind: global.func.BaseId("类型", "等级丹"),
                        name: "等级丹"
                    };
                    var gdsid = global.func.GoodsId(kind, major);
                    var weight = global.cfg.爆率配置.物品爆率表配置.等级丹权重;
                    tmpitem.goods.push({
                        id: gdsid,
                        weight: weight
                    });
                }
                dropcfg.items.push(tmpitem);
            }
            sWriteData += DumpDropTableItem(dropcfg);
        }
    });
    return sWriteData;
}
function DumpDropTable() {
    //生成基础爆率表
    //生成怪物类型爆率表
    var sData = "";
    sData += DumpMonsterDropTable();
    return sData;
}
function Init() {
}
exports.Init = Init;
function Exec() {
    var sXmlData = DumpDropTable();
    xml.Write("Drop/DropTable.xml", sXmlData);
}
exports.Exec = Exec;
//# sourceMappingURL=Drop.js.map