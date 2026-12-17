"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.Exec = exports.Init = void 0;
var xml = require("../Xml/XmlBase");
function DumpGoodsDBItem(item, desc) {
    var sWriteData = "";
    var gdsinfo = global.func.ObjectClone(item);
    var sWriteData = "";
    sWriteData += "\r\n    <Item ";
    for (var key in item) {
        sWriteData += key + "=\"" + item[key] + "\" ";
    }
    sWriteData += " />";
    global.cache.物品数据[item.name] = gdsinfo;
    global.cache.物品描述[item.id] = desc;
    return sWriteData;
}
function DumpLevelUpGoods() {
    var sWrite = "\r\n";
    var kind = {
        kind: global.func.BaseId("类型", "等级丹"),
        name: "等级丹"
    };
    global.func.EnumMajors((major) => {
        var cfg = {};
        cfg.id = global.func.GoodsId(kind, major);
        cfg.name = global.func.GoodsName(kind, major);
        cfg.looks = global.func.GoodsLooks(kind, major);
        cfg.icon = global.func.GoodsIcon(kind, major);
        cfg.desc = cfg.id;
        cfg.kind = kind.kind;
        //cfg.exp = 0;
        //cfg.cmd = 0;
        //cfg.affixid = 0;
        cfg.countmax = 0;
        var desc = global.func.GoodsDesc(kind, major);
        sWrite += DumpGoodsDBItem(cfg, desc);
    });
    return sWrite;
}
function DumpEquipGoods() {
    var sWrite = "\r\n";
    global.func.EnumMajorMinors((major, minor) => {
        global.func.EnumEquipKinds((kind) => {
            var cfg = {};
            cfg.id = global.func.GoodsId(kind, major, minor);
            cfg.name = global.func.GoodsName(kind, major, minor);
            cfg.looks = global.func.GoodsLooks(kind, major, minor);
            cfg.icon = global.func.GoodsIcon(kind, major, minor);
            cfg.desc = cfg.id;
            cfg.kind = kind.kind;
            cfg.affixid = global.func.GoodsAffixId(kind, major, minor);
            cfg.countmax = 1;
            var desc = global.func.GoodsDesc(kind, major, minor);
            sWrite += DumpGoodsDBItem(cfg, desc);
        });
    });
    return sWrite;
}
function DumpGoodsDB() {
    var sWriteData = "";
    //生成货币物品
    //生成等级丹物品
    sWriteData += DumpLevelUpGoods();
    //生成装备物品
    sWriteData += DumpEquipGoods();
    return sWriteData;
}
function DumpGoodsConfigureItem(kind, name, affixs) {
    var sWriteData = "";
    var affixsstr = global.func.AffixNamesToIds(affixs);
    sWriteData += "\r\n    <Item " +
        "kind=\"" + kind + "\" " +
        "name=\"" + name + "\" " +
        "affixs=\"" + affixsstr + "\" " +
        "/>";
    return sWriteData;
}
function DumpGoodsConfigure() {
    var sData = "";
    for (var i = 0; i < global.cfg.物品配置.物品类型表.length; i++) {
        var item = global.cfg.物品配置.物品类型表[i];
        sData += DumpGoodsConfigureItem(item.kind, item.name, item.affixs);
    }
    return sData;
}
function DumpGoodsGenRuleItem(quality, affixratiomin, affixratiomax, weight, affixcount) {
    var sData = "\r\n        <Quality" + quality + " " +
        "affixratiomin=\"" + affixratiomin + "\" " +
        "affixratiomax=\"" + affixratiomax + "\" " +
        "weight=\"" + weight + "\" " +
        "affixcount=\"" + affixcount + "\" " +
        "/>";
    return sData;
}
function DumpGoodsGenRule() {
    var sData = "\r\n    <EquipQualityConfig>";
    for (var i = 0; i < global.cfg.物品配置.物品创建规则.qualitymax; i++) {
        var item = global.cfg.物品配置.物品创建规则.qualityconfig;
        var quality = i;
        var affixratiomin = item.affixratiomin[i];
        var affixratiomax = item.affixratiomax[i];
        var weight = item.weight[i];
        var affixcount = item.affixcount[i];
        sData += DumpGoodsGenRuleItem(quality, affixratiomin, affixratiomax, weight, affixcount);
    }
    sData += "\r\n    </EquipQualityConfig>";
    return sData;
}
function Init() {
    global.cache.物品数据 = new Array();
    global.cache.物品描述 = new Array();
}
exports.Init = Init;
function Exec() {
    var sGoodsDBData = DumpGoodsDB();
    xml.Write("Goods/GoodsDB.xml", sGoodsDBData);
    var sGoodsConfigureData = DumpGoodsConfigure();
    xml.Write("Goods/GoodsConfigure.xml", sGoodsConfigureData);
    var sGoodsGenRuleData = DumpGoodsGenRule();
    xml.Write("Goods/GoodsGenRule.xml", sGoodsGenRuleData);
}
exports.Exec = Exec;
//# sourceMappingURL=Goods.js.map