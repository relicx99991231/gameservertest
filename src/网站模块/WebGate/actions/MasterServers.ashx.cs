using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Web;
using System.Web.Services;

namespace WebAdmin.actions
{
    /// <summary>
    /// MasterServers 的摘要说明
    /// </summary>
    public class MasterServers : IHttpHandler
    {

        [WebMethod(EnableSession = true)]
        public void ProcessRequest(HttpContext context)
        {
            context.Response.ContentType = "application/octet-stream";

            context.Response.ContentEncoding = Encoding.GetEncoding("unicode");

            string sKey = context.Request.Headers["Key"];

            string sResult = "";
            sResult += "1|萌宠传说-凡人界|47.108.129.217|18001|19001|10000|";
            //sResult += "\r\n一区|1|127.0.0.1|27001|27001|10000|";

            context.Response.Write(sResult);
        }

        public bool IsReusable
        {
            get
            {
                return false;
            }
        }
    }
}