"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.Exec = exports.Init = void 0;
var xml = require("../Xml/XmlBase");
function DumpDropTableItem(item) {
    var sWriteData = "";
    sWriteData += "\r\n    <Event ";
    for (var key in item) {
        if (!(item[key] instanceof Object)) {
            sWriteData += key + "=\"" + item[key] + "\" ";
        }
    }
    sWriteData += ">";
    for (var key in item) {
        if ((item[key] instanceof Object)) {
            var tmpitem = item[key];
            sWriteData += "\r\n        <" + key + " ";
            for (var childkey in tmpitem) {
                sWriteData += childkey + "=\"" + tmpitem[childkey] + "\" ";
            }
            sWriteData += "/>";
        }
    }
    sWriteData += "\r\n    </Event>";
    return sWriteData;
}
function DumpMonsterEventTable() {
    var sWriteData = "";
    global.func.EnumMajorMinors((major, minor) => {
        global.func.EnumMonsterKinds((kindname, index) => {
            var eventcfg = {};
            eventcfg.id = global.func.MonsterEventId(major, minor, kindname);
            eventcfg.name = global.func.MonsterEventName(major, minor, kindname);
            eventcfg.Death = {};
            eventcfg.Death.droptableid = global.func.MonsterDropId(major, minor, kindname);
            sWriteData += DumpDropTableItem(eventcfg);
        });
    });
    return sWriteData;
}
function DumpMonsterInfoItem(item) {
    var sWriteData = "";
    sWriteData += "\r\n    <Mon ";
    for (var key in item) {
        sWriteData += key + "=\"" + item[key] + "\" ";
    }
    sWriteData += " />";
    return sWriteData;
}
function DumpMonsterDB() {
    var sData = "";
    global.func.EnumMajorMinors((major, minor) => {
        global.func.EnumMonsterKinds((kindname, index) => {
            global.func.EnumMonsterKindFormats((format, i) => {
                var cfg = {};
                cfg.id = global.func.MonsterId(major, minor, kindname, i);
                cfg.name = global.func.MonsterName(major, minor, format);
                cfg.model = global.func.MonsterModelId(major, minor, kindname, i);
                cfg.sex = 0;
                cfg.event = global.func.MonsterEventId(major, minor, kindname);
                cfg.level = global.func.MonsterLevel(major, minor);
                cfg.levelaffix = global.func.MonsterAffixId(index);
                sData += DumpMonsterInfoItem(cfg);
            }, kindname);
        });
    });
    return sData;
}
function Init() {
}
exports.Init = Init;
function Exec() {
    var sEventTableData = DumpMonsterEventTable();
    xml.Write("Monster/MonEventTable.xml", sEventTableData);
    var sMonsterDBData = DumpMonsterDB();
    xml.Write("Monster/MonsterDB.xml", sMonsterDBData);
}
exports.Exec = Exec;
//# sourceMappingURL=Monster.js.map