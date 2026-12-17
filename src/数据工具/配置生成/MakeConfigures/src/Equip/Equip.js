"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.Exec = exports.Init = void 0;
var xml = require("../Xml/XmlBase");
function DumpEquipTableItem(pos, name, kinds) {
    var sWriteData = "";
    var kindsstr = "";
    for (var i = 0; i < kinds.length; i++) {
        kindsstr += kinds[i] + "|";
    }
    sWriteData += "\r\n    <Item " +
        "pos=\"" + pos + "\" " +
        "name=\"" + name + "\" " +
        "kinds=\"" + kindsstr + "\" " +
        "/>";
    return sWriteData;
}
function DumpEquipTable() {
    var equiptable = global.cfg.装备配置.装备位置表;
    var sData = "";
    for (var i = 0; i < equiptable.length; i++) {
        var equip = equiptable[i];
        var sEquipItemData = DumpEquipTableItem(equip.pos, equip.name, equip.kinds);
        sData += sEquipItemData;
    }
    return sData;
}
function Init() {
}
exports.Init = Init;
function Exec() {
    var sEquipTableData = DumpEquipTable();
    xml.Write("Equip/EquipTable.xml", sEquipTableData);
}
exports.Exec = Exec;
//# sourceMappingURL=Equip.js.map