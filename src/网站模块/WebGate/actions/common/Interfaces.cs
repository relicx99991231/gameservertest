using System;
using System.Collections;
using System.Collections.Generic;
using System.Text.RegularExpressions;
using System.Web;
using System.Web.Script.Serialization;
using System.Web.SessionState;

namespace WebGate.actions.common
{
    public enum ErrCodes
    {
        Success,
        NotLogin,
        NoAuth
    }

    public class Interfaces
    {
        /// <summary>
        /// 您将需要在网站的 Web.config 文件中配置此模块
        /// 并向 IIS 注册它，然后才能使用它。有关详细信息，
        /// 请参阅以下链接: https://go.microsoft.com/?linkid=8101007
        /// 

        public static char[] HexToArray(string sHex)
        {
            string[] chars = sHex.Split(new char[] { '%' }, StringSplitOptions.RemoveEmptyEntries);
            char[] b = new char[chars.Length];

            for (int i = 0; i < chars.Length; i++)
            {
                b[i] = (char)Convert.ToByte(chars[i], 16);
            }

            return b;
        }

        public static string Decode(string sDecode)
        {
            int nCode = 0x6E3D5F67;

            char[] arrDecode = Interfaces.HexToArray(sDecode);

            for (int i = 0; i < arrDecode.Length; i++)
            {
                arrDecode[i] = (char)((byte)((byte)arrDecode[i] - (byte)nCode));
            }

            string sRet = new string(arrDecode);

            return sRet;
        }
    }
}
