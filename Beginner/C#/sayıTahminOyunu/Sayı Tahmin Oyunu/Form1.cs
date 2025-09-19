using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Sayı_Tahmin_Oyunu
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }
        Random rastgele = new Random();
        int puan = 0;
        int carkıfelekhakkı = 0;
        int sayaç = 0;

        private void tekmiciftmi()
        {
            int a = int.Parse(lblsayı.Text);
            if (a % 2 == 0)
            {
                lbltekcift.Text = ("Bahsedilen sayı çifttir.");
            }
            else
            {
                lbltekcift.Text = ("Bahsedilen sayı tektir.");
            }
        }
        private void hangiaralıkta()
        {
            int a = int.Parse(lblsayı.Text);
            int b = rastgele.Next(1, a);
            int c = rastgele.Next(1, 10);
            lblaralık.Text = (a - b + "-" + (a + c));
        }
        private void rakamlartoplamı()
        {
            int a = int.Parse(lblsayı.Text);
            int toplam = 0;
            while (a != 0)
            {
                toplam += a % 10;
                a /= 10;
            }
            lbltoplam.Text = toplam.ToString();

        }
        private void asalmı()
        {
            int sayi = int.Parse(lblsayı.Text);
            int i = 2;
            int kontrol = 0;
            while (i < sayi)
            {
                if (sayi % i == 0)
                    kontrol++;

                i++;
            }

            if (kontrol != 0)
                lblasal.Text = ("Girdiğiniz sayı asal değildir.");
            else
                lblasal.Text = ("Girdiğiniz sayı asaldır.");

            

        }
    
        
            private void button1_Click(object sender, EventArgs e)
        {
            int a = rastgele.Next(1, 51);
            lblsayı.Text = a.ToString();
            lblpuan.Text = puan.ToString();
            lblcarkıfelek.Text = carkıfelekhakkı.ToString();
            lblsayı.Visible = true;
            
        }

        private void Form1_Load(object sender, EventArgs e)
        {
           
        }

        private void button3_Click(object sender, EventArgs e)
        {
            if(textBox1.Text == lblsayı.Text)
            {
                textBox1.Clear();
                if (sayaç == 1)
                {
                    puan = puan + 400;
                }
                if (sayaç == 2)
                {
                    puan = puan + 300;
                }
                if (sayaç == 3)
                {
                    puan = puan + 200;
                }
                if (sayaç == 4)
                {
                    puan = puan + 100;
                }
                lblpuan.Text = puan.ToString();
            }
            else
            {
                textBox1.Clear();
                MessageBox.Show("Yanlış Cevap, Başka bir sayı deneyin.");
            }
        }

        private void timer1_Tick(object sender, EventArgs e)
        {
            
        }

        private void button2_Click(object sender, EventArgs e)
        {
            sayaç++;
            if (sayaç == 1)
            {
                lblaralık.Visible = false;
                lblasal.Visible = false;
                lbltoplam.Visible = false;
                tekmiciftmi();
            }
            if (sayaç == 2)
            {
                lblaralık.Visible = false;
                lblasal.Visible = true;
                lbltoplam.Visible = false;
                comboBox1.Enabled= false;
                asalmı();
                if (comboBox1.Text == lblasal.Text)
                {
                    carkıfelekhakkı = carkıfelekhakkı + 1;
                    lblcarkıfelek.Text = carkıfelekhakkı.ToString();
                }
            }
            if (sayaç == 3)
            {
                lblaralık.Visible = true;
                lblasal.Visible = true;
                lbltoplam.Visible = false;
                hangiaralıkta();
            }
            if (sayaç == 4)
            {
                lblaralık.Visible = true;
                lblasal.Visible = true;
                lbltoplam.Visible = true;
                comboBox2.Enabled = false;
                rakamlartoplamı();
                if (comboBox2.Text == lbltoplam.Text)
                {
                    carkıfelekhakkı = carkıfelekhakkı + 1;
                    lblcarkıfelek.Text = carkıfelekhakkı.ToString();
                }
            }

        }

        private void button4_Click(object sender, EventArgs e)
        {
            sayaç= 0;
            lblaralık.Visible = false;
            lblasal.Visible = false;
            lbltoplam.Visible = false;
            lbltekcift.Visible = true;
            int a = rastgele.Next(1, 51);
            lblsayı.Text = a.ToString();
            lblpuan.Text = puan.ToString();
            lblcarkıfelek.Text = carkıfelekhakkı.ToString();
            lblsayı.Visible = true;
            comboBox1.Enabled = true;
            comboBox2.Enabled= true;
            if (carkıfelekhakkı == 0)
            {
                btncevir.Enabled = false;
            }
            else
            {
                btncevir.Enabled= true;
            }
        }

        private void btncevir_Click(object sender, EventArgs e)
        {
            carkıfelekhakkı--;
            lblcarkıfelek.Text = carkıfelekhakkı.ToString();
            if (carkıfelekhakkı == 0)
            {
                btncevir.Enabled = false;
            }
            else
            {
                btncevir.Enabled = true;
            }
            int a = rastgele.Next(1, 7);
            if (a == 1)
            {
                lblcarkıfeleksonuc.Text = ("400 puan kazandınız.");
                puan = puan + 400;
                lblpuan.Text = puan.ToString();
            }
            if (a == 2)
            {
                lblcarkıfeleksonuc.Text = ("300 puan kazandınız.");
                puan = puan + 300;
                lblpuan.Text = puan.ToString();
            }
            if (a == 3)
            {
                lblcarkıfeleksonuc.Text = ("200 puan kazandınız.");
                puan = puan + 200;
                lblpuan.Text = puan.ToString();
            }
            if (a == 4)
            {
                lblcarkıfeleksonuc.Text = ("İflas ettiniz, tüm puanlar silindi.");
                puan = 0;
                lblpuan.Text = puan.ToString();
            }
            if (a == 5)
            {
                lblcarkıfeleksonuc.Text = ("Tekrar çevirin.");
                carkıfelekhakkı++;
                lblcarkıfelek.Text = carkıfelekhakkı.ToString();
            }
            if (a == 6)
            {
                lblcarkıfeleksonuc.Text = ("Pas.");
            }
        }
    }
}
