namespace StringEncoder
{
    partial class Form1
    {
        /// <summary>
        /// 必需的设计器变量。
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// 清理所有正在使用的资源。
        /// </summary>
        /// <param name="disposing">如果应释放托管资源，为 true；否则为 false。</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows 窗体设计器生成的代码

        /// <summary>
        /// 设计器支持所需的方法 - 不要修改
        /// 使用代码编辑器修改此方法的内容。
        /// </summary>
        private void InitializeComponent()
        {
            this.EncodeString = new System.Windows.Forms.TextBox();
            this.StartEncode = new System.Windows.Forms.Button();
            this.StartDecode = new System.Windows.Forms.Button();
            this.SuspendLayout();
            // 
            // EncodeString
            // 
            this.EncodeString.Location = new System.Drawing.Point(13, 29);
            this.EncodeString.Name = "EncodeString";
            this.EncodeString.Size = new System.Drawing.Size(775, 21);
            this.EncodeString.TabIndex = 0;
            // 
            // StartEncode
            // 
            this.StartEncode.Location = new System.Drawing.Point(13, 66);
            this.StartEncode.Name = "StartEncode";
            this.StartEncode.Size = new System.Drawing.Size(775, 23);
            this.StartEncode.TabIndex = 1;
            this.StartEncode.Text = "加密";
            this.StartEncode.UseVisualStyleBackColor = true;
            this.StartEncode.Click += new System.EventHandler(this.StartEncode_Click);
            // 
            // StartDecode
            // 
            this.StartDecode.Location = new System.Drawing.Point(13, 108);
            this.StartDecode.Name = "StartDecode";
            this.StartDecode.Size = new System.Drawing.Size(775, 23);
            this.StartDecode.TabIndex = 2;
            this.StartDecode.Text = "解密";
            this.StartDecode.UseVisualStyleBackColor = true;
            this.StartDecode.Click += new System.EventHandler(this.StartDecode_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(797, 142);
            this.Controls.Add(this.StartDecode);
            this.Controls.Add(this.StartEncode);
            this.Controls.Add(this.EncodeString);
            this.Name = "Form1";
            this.Text = "Form1";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.TextBox EncodeString;
        private System.Windows.Forms.Button StartEncode;
        private System.Windows.Forms.Button StartDecode;
    }
}

