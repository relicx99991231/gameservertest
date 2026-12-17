/*
 * 导出所有 
 */

interface GlobalConfig {
    全局配置: any,
    词缀规则: any,
    词缀配置: any,
    物品配置: any,
    装备配置: any,
    场景配置: any,
    怪物配置: any,
    爆率配置: any
};

interface GlobalCache {
    基础词缀: any,
    物品数据: any,
    物品描述: any,

    词缀数据: any
};

interface GlobalInterfaces {
    Format: Function,

    //等级
    LevelMax: Function,
    MajorMinorIndex: Function,

    //词缀
    AffixNameToId: Function,
    AffixNamesToIds: Function,
    BaseAffix: Function,
    AffixCalc: Function,


    //基础接口
    KeepTwoDigits: Function,

    ObjectToString: Function,
    ObjectClone: Function,
    ArrayObjectToSplitString: Function,

    //资源ID
    BaseId: Function,
    DiffAffixId: Function,

    //物品
    GetEquipKinds: Function,
    GoodsKindNameToKindId: Function,

    FindGoods: Function,

    GoodsId: Function,
    GoodsName: Function,
    GoodsLooks: Function,
    GoodsIcon: Function,
    GoodsDesc: Function,
    GoodsAffixId: Function,

    //地图相关
    MajorMapId: Function,
    MinorMapId: Function,

    MajorMapName: Function,
    MinorMapName: Function,

    //怪物相关
    MonsterId: Function,
    MonsterLevel: Function,
    MonsterModelId: Function,
    MonsterName: Function,
    MonsterAffixId: Function,

    MonsterDropId: Function,
    MonsterDropName: Function,

    MonsterEventId: Function,
    MonsterEventName: Function,

    //基础遍历
    EnumMajors: Function,
    EnumMinors: Function,
    EnumMajorMinors: Function,

    //地图
    EnumMapCells: Function,

    //怪物
    EnumMonsterKinds: Function,
    EnumMonsterKindFormats: Function,

    //装备
    EnumEquipKinds: Function
};

declare global {
    namespace NodeJS {
        interface Global {
            cfg: GlobalConfig,
            cache: GlobalCache,
            func: GlobalInterfaces
        }
    }
};

function CheckGlobalConfig() {
    var major = global.cfg.全局配置.大阶段等级间隔;
    var minor = global.cfg.全局配置.小阶段等级间隔;

    var count = major / minor;

    if (major % minor != 0) {
        throw new Error("无效等级配置");
    }

    if (global.cfg.全局配置.小阶段数量 != count) {
        throw new Error("野外地图列表与等级配置不匹配");
    }
}

export function InitGlobalDefines() {
    global.cfg.全局配置 = require("../Config/globalcfg.json");
    global.cfg.词缀规则 = require("../Config/affixrulecfg.json");
    global.cfg.词缀配置 = require("../Config/affixcfg.json");
    global.cfg.物品配置 = require("../Config/goodscfg.json");
    global.cfg.装备配置 = require("../Config/equipcfg.json");
    global.cfg.场景配置 = require("../Config/scenecfg.json");
    global.cfg.怪物配置 = require("../Config/moncfg.json");
    global.cfg.爆率配置 = require("../Config/dropcfg.json");

    CheckGlobalConfig();
}

global.cfg = {} as GlobalConfig;
global.cache = {} as GlobalCache;
global.func = {} as GlobalInterfaces;

//等级
global.func.LevelMax = (c) => {
    return global.cfg.全局配置.大阶段等级间隔 * global.cfg.全局配置.大阶段数量;
};

global.func.MajorMinorIndex = (major, minor) => {
    return major * global.cfg.全局配置.大阶段等级间隔 + minor * global.cfg.全局配置.小阶段等级间隔;
}

//词缀
global.func.AffixNameToId = (name: String) => {
    for (var i = 0; i < global.cfg.词缀规则.length; i++) {
        if (global.cfg.词缀规则[i].name == name) {
            return global.cfg.词缀规则[i].type
        }
    }

    throw "invalid affix name:" + name;
};

global.func.AffixNamesToIds = (names: String) => {

    var sData = "";

    for (var i = 0; i < names.length; i++) {
        sData += global.func.AffixNameToId(names[i]) + "|";
    }

    return sData;
};

global.func.BaseAffix = (level) => {
    return global.cache.基础词缀[level];
};

global.func.AffixCalc = (base, param, keepneed, keeptwodigits) => {
    var affix = {};
    for (var attr in base) {
        if (param.hasOwnProperty(attr)) {
            affix[attr] = BigInt(base[attr]) * BigInt(param[attr]) / BigInt(global.cfg.词缀配置.词缀参数倍率);

            if (keeptwodigits) {
                affix[attr] = global.func.KeepTwoDigits(affix[attr]);
            }
        }
        else {
            if (keepneed) {
                affix[attr] = BigInt(base[attr]);

                if (keeptwodigits) {
                    affix[attr] = global.func.KeepTwoDigits(affix[attr]);
                }
            }
        }
    }

    return affix;
};


global.func.KeepTwoDigits = (num: bigint) => {
    if (typeof num !== 'bigint') {
        throw new Error("请输入一个 BigInt 类型的数字");
    }

    // 如果数字小于 10，直接返回字符串形式的数字
    if (num < 10000n) {
        return num;
    }

    // 进行四舍五入
    const numString: string = num.toString();
    let truncatedNum: string = numString.slice(0, 5);
    const decimalPart: string = numString.slice(5);

    // 判断小数部分是否需要进位
    if (decimalPart >= '45') {
        truncatedNum = (BigInt(truncatedNum) + 1n).toString();
    }

    // 补零
    truncatedNum += "0".repeat(numString.length - 5);

    return BigInt(truncatedNum);
}

global.func.ObjectToString = (obj) => {
    return JSON.stringify(obj);
};


global.func.ObjectClone = (obj)=> {

    if (obj === null || typeof obj !== "object") return obj;

    let pRetObject: any;

    if (obj instanceof Date) {
        pRetObject = new Date();

        pRetObject.setTime(obj.getTime());

        return pRetObject;
    }

    if (obj instanceof Array) {
        pRetObject = [];

        const nLength = obj.length;

        for (let i = 0; i < nLength; ++i) {
            pRetObject[i] = global.func.ObjectClone(obj[i]);
        }

        return pRetObject;
    }

    if (obj instanceof Object) {
        pRetObject = {};

        for (let objAttr in obj) {
            if (obj.hasOwnProperty(objAttr)) {
                pRetObject[objAttr] = global.func.ObjectClone(obj[objAttr]);
            }
        }

        return pRetObject;
    }

    let sObjectString = global.func.ObjectToString(obj);

    throw new Error("不可拷贝的数据：" + sObjectString);
}


global.func.ArrayObjectToSplitString = (arr) => {

    if (arr === null) return "";

    if ((arr instanceof Array) == false) throw "err invalid object.";

    var sData = "";

    for (let i = 0; i < arr.length; ++i) {
        for (var key in arr[i]) {
            sData += global.func.ObjectToString(arr[i][key]) + "|";
        }
    }

    return sData;
};




global.func.BaseId = (kind, name) => {
    return global.cfg.全局配置.索引[kind][name];
};

global.func.DiffAffixId = (diff) => {
    return global.func.BaseId('词缀', '地图难度');
}





global.func.GetEquipKinds = () => {
    var kinds = [];

    for (var i = 0; i < global.cfg.物品配置.物品类型表.length; i++) {
        if (global.cfg.物品配置.物品类型表[i].isequip == true) {
            var t = {
                kind: global.cfg.物品配置.物品类型表[i].kind,
                name: global.cfg.物品配置.物品类型表[i].name
            };

            kinds.push(t);
        }
    }

    return kinds;
}

global.func.GoodsKindNameToKindId = (name) => {
    for (var i = 0; i < global.cfg.物品配置.物品类型表.length; i++) {
        if (global.cfg.物品配置.物品类型表[i].name == name) {
            return global.cfg.物品配置.物品类型表[i].kind;
        }
    }

    throw "can not found goods kind id " + name;
}

global.func.FindGoods = (name) => {
    var gds = global.cache.物品数据[name];

    if (gds == undefined) throw "can not found goods " + name;

    return gds;
};

global.func.GoodsId = (kind, major, minor) => {

    if (kind.name == "等级丹") {
        return global.func.BaseId("数据库", "等级丹") + major;
    }
    else if (kind.isequip) {
        return global.func.BaseId("数据库", "装备") + global.func.MajorMinorIndex(major, minor) * 10 + kind.kind;
    }

    throw "unknown goods kindname" + kind.name;
}

global.func.GoodsName = (kind, major, minor) => {

    if (kind.name == "等级丹") {
        var f = global.cfg.物品配置.升级物品配置.命名格式;
        var names = global.cfg.全局配置.装备物品命名.等级丹大阶段命名;

        return global.func.Format(f, names[major]);
    }
    else if (kind.isequip) {
        var f = global.cfg.物品配置.装备物品配置.命名格式;
        var majornames = global.cfg.全局配置.装备物品命名.大阶段命名;
        var minornames = global.cfg.全局配置.装备物品命名.小阶段命名;
        var kindnames = global.cfg.全局配置.装备物品命名.类型命名;

        return global.func.Format(global.cfg.物品配置.装备物品配置.命名格式,
            majornames[major],
            minornames[minor],
            kindnames[kind.name]);
    }

    throw "unknown goods kindname" + kind.name;
}


global.func.GoodsLooks = (kind, major, minor) => {

    if (kind.name == "等级丹") {
        return global.func.BaseId("外观", "等级丹") + major;
    }
    else if (kind.isequip) {
        return global.func.BaseId("外观", "装备") + global.func.MajorMinorIndex(major, minor) * 10 + kind.kind;
    }

    throw "unknown goods kindname" + kind.name;
}

global.func.GoodsIcon = (kind, major, minor) => {

    if (kind.name == "等级丹") {
        return global.func.BaseId("图标", "等级丹") + major;
    }
    else if (kind.isequip) {
        return global.func.BaseId("图标", "装备") + global.func.MajorMinorIndex(major, minor) * 10 + kind.kind;
    }

    throw "unknown goods kindname" + kind.name;
}

global.func.GoodsDesc = (kind, major, minor) => {

    if (kind.name == "等级丹") {
        var majorlevel = global.cfg.全局配置.大阶段等级间隔;

        var desc = global.func.Format(global.cfg.物品配置.升级物品配置.描述格式, (majorlevel * (major + 1)));

        return desc;
    }
    else if (kind.isequip) {
        var desc = global.func.Format(global.cfg.物品配置.装备物品配置.描述格式);

        return desc;
    }

    throw "unknown goods kindname" + kind.name;
}

global.func.GoodsAffixId = (kind, major, minor) => {
    if (kind.isequip) {
        return global.func.BaseId('词缀', '装备类型') + kind.kind;
    }

    return 0;
}


global.func.MajorMapId = (major) => {
    return global.func.BaseId("地图ID", "主城") + major + 1;
}

global.func.MinorMapId = (major, minor, cell) => {
    var baseid = global.func.MajorMinorIndex(major, minor);
    return global.func.BaseId("地图ID", "野外") + baseid*10 + cell;
}

global.func.MajorMapName = (major) => {
    var majornames = global.cfg.全局配置.地图命名.大阶段命名;

    return majornames[major] + global.cfg.场景配置.地图配置.基础大陆地图命名;
}

global.func.MinorMapName = (major, minor, cellname) => {
    var majornames = global.cfg.全局配置.地图命名.大阶段命名;
    var minornames = global.cfg.全局配置.地图命名.小阶段命名;

    return majornames[major] + minornames[minor] + cellname;
}



global.func.MonsterId = (major, minor, kindname, index) => {

    for (var i = 0; i < global.cfg.全局配置.怪物类型.length; i++) {
        if (global.cfg.全局配置.怪物类型[i] == kindname) {

            var id = (global.func.MajorMinorIndex(major, minor) + i) * 10 + index + 1;

            return id;
        }
    }

    throw new Error("无效怪物类型：" + kindname);
}

global.func.MonsterLevel = (major, minor, kindname) => {
    return global.func.MajorMinorIndex(major, minor) + 1;
}

global.func.MonsterModelId = (major, minor, kindname, index) => {
    var resid = global.func.BaseId("外观", "模型");

    for (var i = 0; i < global.cfg.全局配置.怪物类型.length; i++) {
        if (global.cfg.全局配置.怪物类型[i] == kindname) {

            var id = (global.func.MajorMinorIndex(major, minor) * 10 + i) * 10 + index;

            return resid + id;
        }
    }

    throw new Error("无效怪物类型：" + kindname);
}

global.func.MonsterName = (major, minor, format) => {
    var majornames = global.cfg.全局配置.怪物命名.大阶段命名;
    var minornames = global.cfg.全局配置.怪物命名.小阶段命名;

    return global.func.Format(format, majornames[major], minornames[minor]);
}

global.func.MonsterAffixId = (index) => {
    return global.func.BaseId('词缀', '怪物类型') + index;
};

global.func.MonsterDropId = (major, minor, kindname) => {

    var resid = global.func.BaseId('怪物表类', '爆率');

    for (var i = 0; i < global.cfg.全局配置.怪物类型.length; i++) {
        if (global.cfg.全局配置.怪物类型[i] == kindname) {
            var id = global.func.MajorMinorIndex(major, minor) + i + 1;

            return resid + id;
        }
    }

    throw new Error("无效怪物类型：" + kindname);
}

global.func.MonsterDropName = (major, minor, kindname) => {
    var monnamecfg = global.cfg.全局配置.怪物命名;
    var majornames = monnamecfg.大阶段命名;
    var minornames = monnamecfg.小阶段命名;

    var f = global.cfg.全局配置.爆率表命名.怪物命名格式;

    return global.func.Format(f, majornames[major], minornames[minor], kindname);
}

global.func.MonsterEventId = (major, minor, kindname) => {

    var resid = global.func.BaseId('怪物表类', '事件');

    for (var i = 0; i < global.cfg.全局配置.怪物类型.length; i++) {
        if (global.cfg.全局配置.怪物类型[i] == kindname) {
            var id = global.func.MajorMinorIndex(major, minor) + i;

            return resid + id;
        }
    }

    throw new Error("无效怪物类型：" + kindname);
}

global.func.MonsterEventName = (major, minor, kindname) => {
    var monnamecfg = global.cfg.全局配置.怪物命名;
    var majornames = monnamecfg.大阶段命名;
    var minornames = monnamecfg.小阶段命名;

    var f = global.cfg.全局配置.事件表命名.怪物命名格式;

    return global.func.Format(f, majornames[major], minornames[minor], kindname);
}






global.func.EnumMajors = (callback) => {
    var majorcount = global.cfg.全局配置.大阶段数量;

    for (var i = 0; i < majorcount; i++) {
        callback(i);
    }
}

global.func.EnumMinors = (callback) => {
    var minorcount = global.cfg.全局配置.小阶段数量;

    for (var i = 0; i < minorcount; i++) {
        callback(i);
    }
}

global.func.EnumMajorMinors = (callback) => {

    global.func.EnumMajors((major) => {
        global.func.EnumMinors((minor) => {
            callback(major, minor);
        });
    });
}

global.func.EnumMapCells = (callback) => {
    var minormapcells = global.cfg.场景配置.地图配置.野外地图层数;

    for (var cell = 0; cell < minormapcells.length; cell++) {
        callback(minormapcells[cell], cell);
    }
}

global.func.EnumMonsterKinds = (callback) => {
    var kindnames = global.cfg.全局配置.怪物类型;

    for (var i = 0; i < kindnames.length; i++) {
        callback(kindnames[i], i);
    }
}

global.func.EnumMonsterKindFormats = (callback, kindname) =>{
    var childformats = global.cfg.全局配置.怪物命名.怪物类型命名;

    var formats = childformats[kindname];

    for (var i = 0; i < formats.length; i++) {
        callback(formats[i], i);
    }
}

global.func.EnumEquipKinds = (callback) => {
    var kinds = global.func.GetEquipKinds();

    for (var i = 0; i < kinds.length; i++) {

        var kind = kinds[i];
        kind.isequip = true;

        callback(kind);
    }
}