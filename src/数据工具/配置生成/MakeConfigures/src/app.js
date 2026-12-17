"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
const GlobalDefines_1 = require("./Base/GlobalDefines");
const utils = require("util");
var affix = require("./Affix/Affix");
var goods = require("./Goods/Goods");
var scene = require("./Scene/Scene");
var equip = require("./Equip/Equip");
var monster = require("./Monster/Monster");
var drop = require("./Drop/Drop");
function main() {
    (0, GlobalDefines_1.InitGlobalDefines)();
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
//# sourceMappingURL=app.js.map