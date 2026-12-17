var fs = require('fs');
var path = require("path");

function mkdirsSync(dirname) {
    if (fs.existsSync(dirname)) {
        return true;
    } else {
        if (mkdirsSync(path.dirname(dirname))) {
            fs.mkdirSync(dirname);
            return true;
        }
    }
}

export function Write(sFile: string, sData: string) {

    var sXmlFile = global.cfg.全局配置.输出路径 + sFile;

    var sPath = path.dirname(sXmlFile);

    mkdirsSync(sPath);

    var sTemp = "<?xml version='1.0' encoding='utf-8' ?>";
    sTemp = sTemp + "\r\n<Root>";
    sTemp = sTemp + sData;
    sTemp = sTemp + "\r\n</Root>";

    fs.writeFile(sXmlFile, sTemp, function (err) {
        if (err) throw err;
        console.log('Write ', sFile, ' complete.');
    });
}

export function WriteBinary(sFile: string, buffer: Buffer) {

    var sBinaryFile = global.cfg.全局配置.输出路径 + sFile;

    fs.writeFile(sBinaryFile, buffer, function (err) {
        if (err) throw err;
        console.log('Write ', sFile, ' complete.');
    });
}