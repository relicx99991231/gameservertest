
var xml = require("../Xml/XmlBase");

function DumpAffixRem() {
    return "\r\n    <!-- 1生命值 3攻击 5防御 7扫描范围 8攻击范围 9攻击速度 10移动速度 19命中 20闪避 -->";
}


function DumpAffix(kind: number, name: String, begin: number, end: number, affixcall: Function) {
    var sData = "\r\n    <Affix " +
        "kind=\"" + kind + "\" " +
        "name=\"" + name + "\" " +
        ">";

    for (var i: number = begin; i <= end; i++) {
        sData += "\r\n        <Item " +
            "index=\"" + i + "\" " +
            "affixs=\"" + affixcall(i) + "\" " +
            "/>";
    }

    sData += "\r\n    </Affix>";

    return sData;
}

function AffixToString(affix) {
    var ret = "";
    for (var attr in affix) {
        ret += global.func.AffixNameToId(attr) + "|" + affix[attr] + "|";
    }

    return ret;
}


function BuildAffix(id, name, args, begin, end) {
    var affixinfo: any = {};

    affixinfo.id = id;

    affixinfo.affix = [];

    var affixargs = args;

    var sAffixData = DumpAffix(id, name, begin, end, (index) => {

        var affix = global.func.BaseAffix(index);

        var retaffix = {};

        if (affixargs.词缀数据 == undefined) {
            retaffix = global.func.AffixCalc(affix, affixargs.词缀计算参数, affixargs.保留参数外词缀, false);

            if (affixargs.词缀固定属性 != undefined) {
                for (var def in affixargs.词缀固定属性) {
                    if (retaffix[def] != undefined) {
                        retaffix[def] += affixargs.词缀固定属性[def];
                    }
                    else {
                        retaffix[def] = affixargs.词缀固定属性[def];
                    }
                }
            }
        }
        else {
            retaffix = affixargs.词缀数据[index];
        }
        
        affixinfo.affix[index] = retaffix;

        return AffixToString(retaffix);
    });

    global.cache.词缀数据[name] = affixinfo;

    return sAffixData;
}

function ArrayArgsToArgs(args, index) {
    var argsTemp = global.func.ObjectClone(args);

    if (argsTemp.词缀计算参数 != undefined) {
        for (var def in argsTemp.词缀计算参数) {
            argsTemp.词缀计算参数[def] = argsTemp.词缀计算参数[def][index];
        }
    }

    if (argsTemp.词缀固定属性 != undefined) {
        for (var def in argsTemp.词缀固定属性) {
            argsTemp.词缀固定属性[def] = argsTemp.词缀固定属性[def][index];
        }
    }

    return argsTemp;
}

function DumpRoleAffix() {
    var id = global.func.BaseId("词缀", "角色等级");
    var args = global.cfg.词缀配置.导出词缀参数["角色等级"];

    var level = global.func.LevelMax();


    var sAffixData = BuildAffix(id, "角色等级", args, 1, level);

    return sAffixData;
}

function DumpMonAffix() {

    var sAffixData = "";

    global.func.EnumMonsterKinds((kindname, index) => {
        var id = global.func.MonsterAffixId(index);
        var args = global.cfg.词缀配置.导出词缀参数["怪物类型"];

        var level = global.func.LevelMax();

        var argsTemp = ArrayArgsToArgs(args, index);

        argsTemp.词缀固定属性.极品数值 = Math.floor(args.固定极品数值[index] * global.cfg.全局配置.品质配置.品质权重最大值 / 100);

        sAffixData += BuildAffix(id, kindname, argsTemp, 1, level);
    })
 
    return sAffixData;
}

function DumpDiffAffix() {

    var tempcall = (name, level) => {

        var f = {
            "生命倍率": function (level) {
                var v = [0, 1000, 2000];

                if (v[level] != undefined) {
                    return v[level];
                }

                for (var i = 2; i <= level; i++) {
                    var t = v[i - 1] + v[i - 2];
                    v.push(t);
                }

                return v[level];
            },
            "物攻倍率": function (level) {
                var v = [0, 1000, 1300, 1800];

                if (v[level] != undefined) {
                    return v[level];
                }

                for (var i = 3; i <= level; i++) {
                    var t = v[i - 1] + v[i - 1] - v[i - 2] + v[i - 2] - v[i - 3];
                    v.push(t);
                }

                return v[level];
            },
            "攻击命中": function (level) {
                var v = [0, 200, 400];

                if (v[level] != undefined) {
                    return v[level];
                }

                for (var i = 2; i <= level; i++) {
                    var t = v[i - 1] + v[i - 2];
                    v.push(t);
                }

                return v[level];
            },
            "攻击闪避": function (level) {
                var v = [0, 100, 200];

                if (v[level] != undefined) {
                    return v[level];
                }

                for (var i = 2; i <= level; i++) {
                    var t = v[i - 1] + v[i - 2];
                    v.push(t);
                }

                return v[level];
            },
            "极品数值": function (level) {
                var qualityweightmax = global.cfg.全局配置.品质配置.品质权重最大值;

                var ratiocall = (l) => {
                    var ratio = [0];

                    var base = 50;
                    var inc = 50;

                    for (var i = 1; i <= l; i++) {
                        ratio.push(base);
                        base += inc;
                        inc += 10;
                    }

                    return ratio[l];
                }

                var v = Math.floor(qualityweightmax * ratiocall(level) / 100);

                return v;
            }
        }

        return f[name](level);
    };

    var sAffixData = "";

    var diffs = global.cfg.全局配置.地图难度;

    var argscfg = global.cfg.词缀配置.导出词缀参数["地图难度"];

    var index = 0;

    var args: any = {};
    args["保留参数外词缀"] = false;
    args["词缀计算参数"] = {};
    args["词缀固定属性"] = {};
    args["词缀数据"] = [];

    var aa = 1 + 2 > 3 ? 1 : 2 + 5;

    for (var diff in diffs) {
        index++;

        args["词缀数据"][index] = {};

        for (var i = 0; i < argscfg.词缀数据.length; i++) {
            args["词缀数据"][index][argscfg.词缀数据[i]] = tempcall(argscfg.词缀数据[i], index - 1);
        }
    }

    var id = global.func.DiffAffixId(diff);
    
    sAffixData = BuildAffix(id, "地图难度", args, 1, index);

    return sAffixData;
}


function DumpEquipAffix() {

    var sAffixData = "";

    var level = global.func.LevelMax();

    global.func.EnumEquipKinds((kind) => {

        var id = global.func.GoodsAffixId(kind);
        var args = global.cfg.词缀配置.导出词缀参数["装备类型"][kind.name];

        sAffixData += BuildAffix(id, kind.name, args, 1, level);
    });

    return sAffixData;
}

function DumpAffixTable() {

    var sData = "";

    global.cache.词缀数据 = new Array();

    //输出角色词缀
    sData += DumpRoleAffix();

    //输出怪物词缀
    sData += DumpMonAffix();

    //输出难度词缀
    sData += DumpDiffAffix();

    //输出装备词缀
    sData += DumpEquipAffix();






    return sData;
}

function DumpAffixRule(rule) {

    if (rule.type == "rem") {
        return "\r\n\r\n    <!-- " + rule.text + " -->";
    }

    var sData = "\r\n    <Affix ";

    for (var item in rule) {
        if (rule[item] instanceof Array) {
            sData += "" + item + "=\"";

            for (var i = 0; i < rule[item].length; i++) {
                sData += rule[item][i] + "|";
            }

            sData += "\" ";
        }
        else {
            sData += "" + item + "=\"" + rule[item] + "\" ";
        }
    }

    sData += " />";

    return sData;
}

function DumpAffixRules() {

    var sData = "";

    for (var i = 0; i < global.cfg.词缀规则.length; i++) {
        sData += DumpAffixRule(global.cfg.词缀规则[i]);
    }

    return sData;
}

export function Init() {

    global.cache.基础词缀 = new Array();

    global.cache.基础词缀[0] = global.func.ObjectClone(global.cfg.词缀配置.基础词缀规则.基础词缀);

    var paramA = {};
    var paramB = {};

    for (var i = 0; i < global.cfg.词缀配置.基础词缀规则.词缀参数列表.length; i++) {
        paramA[global.cfg.词缀配置.基础词缀规则.词缀参数列表[i]] =
            BigInt(global.cfg.词缀配置.基础词缀规则.基础词缀计算参数.小阶段参数[global.cfg.词缀配置.基础词缀规则.词缀参数列表[i]]);

        paramB[global.cfg.词缀配置.基础词缀规则.词缀参数列表[i]] =
            BigInt(global.cfg.词缀配置.基础词缀规则.基础词缀计算参数.大阶段参数[global.cfg.词缀配置.基础词缀规则.词缀参数列表[i]]);
    }

    //初始化基础词缀
    for (var i = 1; i <= global.func.LevelMax(); i++) {

        var affix = global.func.ObjectClone(global.cache.基础词缀[i - 1]);

        var paramTemp = {};

        if (i % global.cfg.全局配置.小阶段等级间隔 == 1 && i != 1) {

            /*for (var j = 0; j < global.cfg.词缀配置.基础词缀规则.词缀参数列表.length; j++) {
                //param[global.cfg.词缀配置.基础词缀规则.词缀参数列表[j]] =
                //    BigInt(param[global.cfg.词缀配置.基础词缀规则.词缀参数列表[j]]) +
                //    BigInt(param[global.cfg.词缀配置.基础词缀规则.词缀参数列表[j]]) * inc / BigInt(1000);

                paramTemp = paramA;

            }
            */

            if (i % global.cfg.全局配置.大阶段等级间隔 == 1) {
                paramTemp = paramB;
            }
            else {
                paramTemp = paramA;
            }
        }

        global.cache.基础词缀[i] = global.func.AffixCalc(affix, paramTemp, true, true);
    }
}

export function Exec() {

    var sAffixTableData = DumpAffixRem();

    sAffixTableData += DumpAffixTable();

    xml.Write("Affixs/AffixTable.xml", sAffixTableData);

    var sAffixRuleData = DumpAffixRules();

    xml.Write("Affixs/AffixRule.xml", sAffixRuleData);
}