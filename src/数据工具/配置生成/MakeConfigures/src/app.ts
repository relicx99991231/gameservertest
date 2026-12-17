import { InitGlobalDefines } from "./Base/GlobalDefines";

import * as utils from "util";

var affix = require("./Affix/Affix");
var goods = require("./Goods/Goods");
var scene = require("./Scene/Scene");
var equip = require("./Equip/Equip");
var monster = require("./Monster/Monster");
var drop = require("./Drop/Drop");

function main() {
    InitGlobalDefines();

    global.func.Format = utils.format;

    affix.Init();
    goods.Init();

    affix.Exec();
    equip.Exec();
    goods.Exec();
    scene.Exec();
    drop.Exec();
    monster.Exec();
}

main();