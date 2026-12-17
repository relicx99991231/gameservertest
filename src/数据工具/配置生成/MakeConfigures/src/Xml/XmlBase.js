"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.WriteBinary = exports.Write = void 0;
var fs = require('fs');
var path = require("path");
function mkdirsSync(dirname) {
    if (fs.existsSync(dirname)) {
        return true;
    }
    else {
        if (mkdirsSync(path.dirname(dirname))) {
            fs.mkdirSync(dirname);
            return true;
        }
    }
}
function Write(sFile, sData) {
    var sXmlFile = global.cfg.全局配置.输出路径 + sFile;
    var sPath = path.dirname(sXmlFile);
    mkdirsSync(sPath);
    var sTemp = "<?xml version='1.0' encoding='utf-8' ?>";
    sTemp = sTemp + "\r\n<Root>";
    sTemp = sTemp + sData;
    sTemp = sTemp + "\r\n</Root>";
    fs.writeFile(sXmlFile, sTemp, function (err) {
        if (err)
            throw err;
        console.log('Write ', sFile, ' complete.');
    });
}
exports.Write = Write;
function WriteBinary(sFile, buffer) {
    var sBinaryFile = global.cfg.全局配置.输出路径 + sFile;
    fs.writeFile(sBinaryFile, buffer, function (err) {
        if (err)
            throw err;
        console.log('Write ', sFile, ' complete.');
    });
}
exports.WriteBinary = WriteBinary;
//# sourceMappingURL=XmlBase.js.map