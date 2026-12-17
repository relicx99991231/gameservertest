using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;

namespace WebGate.actions.common
{
    public class ExceptionHandler : SystemException
    {
        private string m_sErrMsg;
        public ExceptionHandler(string sError)
        {
            this.m_sErrMsg = sError;

            System.Diagnostics.Debug.WriteLine(this.m_sErrMsg);
        }

        public string GetErrorMsg()
        {
            return this.m_sErrMsg;
        }
    }
}