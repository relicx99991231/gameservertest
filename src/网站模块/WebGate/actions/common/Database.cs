using System;
using System.Collections;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Data.SqlClient;

namespace WebGate.actions.common
{
    public class DBException : ExceptionHandler
    {
        public DBException(string sError): base(sError)
        {

        }
    }

    public class Database
    {
        private SqlConnection m_dbConnection;
        private SqlCommand m_dbCommand;
        private DataSet m_dbDataSet;
        private int m_nDataIndex;

        

        public Database()
        {
            
        }

        ~Database()
        {
            try
            {
                this.m_dbDataSet.Clear();

                if (this.m_dbConnection.State != ConnectionState.Closed)
                {
                    this.m_dbConnection.Close();
                }
            }
            catch(Exception e)
            {
                throw new DBException("释放连接异常:" + e.Message);
            }

            
        }

        public void Release()
        {
            try
            {
                this.m_dbDataSet.Clear();

                if (this.m_dbConnection.State != ConnectionState.Closed)
                {
                    this.m_dbConnection.Close();
                }
            }
            catch (Exception e)
            {
                throw new DBException("释放连接异常:" + e.Message);
            }
        }

        public bool OpenConnection()
        {
            try
            {
                string sTemp = ConfigurationManager.ConnectionStrings["conn"].ConnectionString;

                string sConString = Interfaces.Decode(sTemp);

                this.m_dbConnection = new SqlConnection(sConString);
                this.m_dbCommand = new SqlCommand();
                this.m_dbDataSet = new DataSet();

                this.m_dbCommand.Connection = this.m_dbConnection;
                this.m_dbCommand.CommandType = CommandType.StoredProcedure;
            }
            catch(Exception e)
            {
                throw new DBException("连接异常:" + e.Message);
            }

            return true;
        }

        public void ResetParameter()
        {
            this.m_dbCommand.Parameters.Clear();

            this.m_nDataIndex = 0;
            this.m_dbDataSet.Clear();

            this.AddParameter("@ReturnValue", SqlDbType.Int, 0, ParameterDirection.ReturnValue);
        }

        public void AddParameter(string sName, SqlDbType eType, System.Object value, ParameterDirection eDirection)
        {
            try
            {
                SqlParameter sp = new SqlParameter(sName, eType);
                sp.Direction = eDirection;
                sp.Value = value;
                this.m_dbCommand.Parameters.Add(sp);
            }
            catch (Exception e)
            {
                throw new DBException("添加参数[" + sName + "]异常:" + e.Message);
            }
        }

        public void AddParameter(string sName, Byte cbValue)
        {
            this.AddParameter(sName, SqlDbType.TinyInt, cbValue, ParameterDirection.Input);
        }
        public void AddParameter(string sName, Int16 n16Value)
        {
            this.AddParameter(sName, SqlDbType.SmallInt, n16Value, ParameterDirection.Input);
        }

        public void AddParameter(string sName, Int32 n32Value)
        {
            this.AddParameter(sName, SqlDbType.Int, n32Value, ParameterDirection.Input);
        }

        public void AddParameter(string sName, Int64 n64Value)
        {
            this.AddParameter(sName, SqlDbType.BigInt, n64Value, ParameterDirection.Input);
        }

        public void AddParameter(string sName, string sValue)
        {
            this.AddParameter(sName, SqlDbType.NVarChar, sValue, ParameterDirection.Input);
        }

        public void AddParameter(string sName, System.DateTime time)
        {
            this.AddParameter(sName, SqlDbType.DateTime, time, ParameterDirection.Input);
        }

        public int ExecuteCommand(string sProc)
        {
            int nRet = -1;

            try
            {
                this.m_dbConnection.Open();

                this.m_dbCommand.CommandText = sProc;

                SqlDataAdapter dbDataAdapter = new SqlDataAdapter(this.m_dbCommand);
                
                dbDataAdapter.Fill(this.m_dbDataSet);

                nRet = this.GetReturnValue();
            }
            catch (Exception e)
            {
                throw new DBException("执行存储过程[" + sProc + "]异常:" + e.Message);
            }

            return nRet;
        }

        public int GetReturnValue()
        {
            int nRet = 0;

            try
            {
                nRet = Convert.ToInt32(this.m_dbCommand.Parameters["@ReturnValue"].Value);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取返回值异常:" + e.Message);
            }

            return nRet;
        }

        public ArrayList GetArrayList()
        {
            ArrayList arrayList = new ArrayList();

            DataTable dbTable = this.m_dbDataSet.Tables[1];

            foreach (DataRow dataRow in dbTable.Rows)
            {
                Dictionary<string, object> dictionary = new Dictionary<string, object>();
                foreach (DataColumn dataColumn in dbTable.Columns)
                {
                    dictionary.Add(dataColumn.ColumnName, dataRow[dataColumn.ColumnName]);
                }

                arrayList.Add(dictionary);
            }

            return arrayList;
        }

        public Byte GetValue_Byte(string sName)
        {
            Byte nRet = 0;

            try
            {
                nRet = Convert.ToByte(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return nRet;
        }

        public Int16 GetValue_Int16(string sName)
        {
            Int16 nRet = 0;

            try
            {
                nRet = Convert.ToInt16(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return nRet;
        }

        public Int32 GetValue_Int32(string sName)
        {
            Int32 nRet = 0;

            try
            {
                nRet = Convert.ToInt32(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return nRet;
        }

        public Int64 GetValue_Int64(string sName)
        {
            Int64 nRet = 0;

            try
            {
                nRet = Convert.ToInt64(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return nRet;
        }

        public string GetValue_String(string sName)
        {
            string nRet = "";

            try
            {
                nRet = Convert.ToString(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return nRet;
        }

        public DateTime GetValue_DateTime(string sName)
        {
            DateTime tm;

            try
            {
                tm = Convert.ToDateTime(this.m_dbDataSet.Tables[0].Rows[this.m_nDataIndex][sName]);
            }
            catch (Exception e)
            {
                throw new DBException("存储过程[" + this.m_dbCommand.CommandText + "]获取结果[" + sName + "]异常:" + e.Message);
            }

            return tm;
        }

        public int GetRecordCount()
        {
            return this.m_dbDataSet.Tables[0].Rows.Count;
        }

        public bool IsRecordSetEnd()
        {
            return this.m_nDataIndex >= this.m_dbDataSet.Tables[0].Rows.Count;
        }

        public void MoveToNext()
        {
            this.m_nDataIndex++;
        }
    }
}