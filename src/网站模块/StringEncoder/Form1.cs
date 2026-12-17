using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Windows.Forms;

namespace StringEncoder
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }

        public string ArrayToHex(byte [] arr)
        {
            string sResult = "";

            for(int i = 0; i < arr.Length; i++)
            {
                sResult += Convert.ToString(arr[i], 16);
                sResult += "%";
            }

            return sResult;
        }

        public char [] HexToArray(string sHex)
        {
            string[] chars = sHex.Split(new char[] { '%' }, StringSplitOptions.RemoveEmptyEntries);
            char[] b = new char[chars.Length];
            //逐个字符变为16进制字节数据
            for (int i = 0; i < chars.Length; i++)
            {
                b[i] = (char)Convert.ToByte(chars[i], 16);
            }
            //按照指定编码将字节数组变为字符串
            return b;
        }

        public string Encode(string sEncode)
        {
            int nCode = 0x70891122;

            char[] arrEncodeTemp = sEncode.ToCharArray();

            byte[] arrEncode = new byte[arrEncodeTemp.Length];

            for (int i = 0; i < sEncode.Length; i++)
            {
                arrEncode[i] = (byte)((byte)arrEncodeTemp[i] + (byte)nCode);
            }

            string sRet = ArrayToHex(arrEncode);

            return sRet;
        }

        public string Decode(string sDecode)
        {
            int nCode = 0x70891122;

            char[] arrDecode = HexToArray(sDecode);

            for (int i = 0; i < arrDecode.Length; i++)
            {
                arrDecode[i] = (char)((byte)((byte)arrDecode[i] - (byte)nCode));
            }

            string sRet = new string(arrDecode);

            return sRet;
        }

        private void StartEncode_Click(object sender, EventArgs e)
        {
            string sEncode = EncodeString.Text;
            string sEncodeEx = Encode(sEncode);
            EncodeString.Text = sEncodeEx;
        }

        private void StartDecode_Click(object sender, EventArgs e)
        {
            string sDecode = EncodeString.Text;
            string sDecodeEx = Decode(sDecode);
            EncodeString.Text = sDecodeEx;
        }
    }
}
