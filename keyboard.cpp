#include "keyboard.h"
#include "ui_keyboard.h"
#include <QLineEdit>

QLineEdit *le;
KeyBoard::KeyBoard(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::KeyBoard)
{
    resize(700, 280);
    // 设置对话框的窗口标志，去掉最大化、最小化、关闭按钮
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);// 设置窗口为无边框，允许拖动
    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
    setWindowModality(Qt::ApplicationModal);
    // 获取屏幕的尺寸
    //QDesktopWidget *desktop = QApplication::desktop();
    QRect screenGeometry = QGuiApplication::screens().at(0)->availableGeometry();

    // 计算新窗口的位置，使其居中
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);

    setAttribute(Qt::WA_DeleteOnClose);       // 窗口关闭时自动删除
    setWindowTitle("数字键盘");
    ui->setupUi(this);
}

KeyBoard::~KeyBoard()
{
    delete ui;
}

void KeyBoard::on_backspace_clicked()
{
    le->backspace();
}

void KeyBoard::on_enter_clicked()
{
    this->hide();
}

void KeyBoard::on_Btn_1_clicked()
{
    QString key = ui->Btn_1->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_2_clicked()
{
    QString key = ui->Btn_2->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_3_clicked()
{
    QString key = ui->Btn_3->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_4_clicked()
{
    QString key = ui->Btn_4->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_5_clicked()
{
    QString key = ui->Btn_5->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_6_clicked()
{
    QString key = ui->Btn_6->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_7_clicked()
{
    QString key = ui->Btn_7->text();
    // 处理文本中的快捷键标记
    if (key.startsWith("&")) {
        key.remove(0, 1);  // 移除第一个 '&'
    }
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_8_clicked()
{
    QString key = ui->Btn_8->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_9_clicked()
{
    QString key = ui->Btn_9->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_0_clicked()
{
    QString key = ui->Btn_0->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_01_clicked()
{
    QString key = ui->Btn_01->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_Btn_02_clicked()
{
    QString key = ui->Btn_02->text();
    le->setText(le->text() + key);
}


void KeyBoard::on_q_Btn_clicked()
{
    QString key = ui->q_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_w_Btn_clicked()
{
    QString key = ui->w_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_e_Btn_clicked()
{
    QString key = ui->e_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_r_Btn_clicked()
{
    QString key = ui->r_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_t_Btn_clicked()
{
    QString key = ui->t_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_y_Btn_clicked()
{
    QString key = ui->y_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_u_Btn_clicked()
{
    QString key = ui->u_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_i_Btn_clicked()
{
    QString key = ui->i_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_o_Btn_clicked()
{
    QString key = ui->o_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_p_Btn_clicked()
{
    QString key = ui->p_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_p2_Btn_clicked()
{
    QString key = ui->p2_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_p3_Btn_clicked()
{
    QString key = ui->p3_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_a_Btn_clicked()
{
    QString key = ui->a_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_s_Btn_clicked()
{
    QString key = ui->s_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_d_Btn_clicked()
{
    QString key = ui->d_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_f_Btn_clicked()
{
    QString key = ui->f_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_g_Btn_clicked()
{
    QString key = ui->g_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_h_Btn_clicked()
{
    QString key = ui->h_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_j_Btn_clicked()
{
    QString key = ui->j_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_k_Btn_clicked()
{
    QString key = ui->k_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_l_Btn_clicked()
{
    QString key = ui->l_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_l2_Btn_clicked()
{
    QString key = ui->l2_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_l3_Btn_clicked()
{
    QString key = ui->l3_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_z_Btn_clicked()
{
    QString key = ui->z_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_x_Btn_clicked()
{
    QString key = ui->x_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_c_Btn_clicked()
{
    QString key = ui->c_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_v_Btn_clicked()
{
    QString key = ui->v_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_b_Btn_clicked()
{
    QString key = ui->b_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_n_Btn_clicked()
{
    QString key = ui->n_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_m_Btn_clicked()
{
    QString key = ui->m_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_m2_Btn_clicked()
{
    QString key = ui->m2_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_m3_Btn_clicked()
{
    QString key = ui->m3_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_m4_Btn_clicked()
{
    QString key = ui->m4_Btn->text();
    le->setText(le->text() + key);
}

void KeyBoard::on_maxMin_Btn_clicked()
{
    if(ui->maxMin_Btn->text() == "大写")
    {
        ui->maxMin_Btn->setText("小写");
        ui->q_Btn->setText("Q");
        ui->w_Btn->setText("W");
        ui->e_Btn->setText("E");
        ui->r_Btn->setText("R");
        ui->t_Btn->setText("T");
        ui->y_Btn->setText("Y");
        ui->u_Btn->setText("U");
        ui->i_Btn->setText("I");
        ui->o_Btn->setText("O");
        ui->p_Btn->setText("P");
        ui->a_Btn->setText("A");
        ui->s_Btn->setText("S");
        ui->d_Btn->setText("D");
        ui->f_Btn->setText("F");
        ui->g_Btn->setText("G");
        ui->h_Btn->setText("H");
        ui->j_Btn->setText("J");
        ui->k_Btn->setText("K");
        ui->l_Btn->setText("L");
        ui->z_Btn->setText("Z");
        ui->x_Btn->setText("X");
        ui->c_Btn->setText("C");
        ui->v_Btn->setText("V");
        ui->b_Btn->setText("B");
        ui->n_Btn->setText("N");
        ui->m_Btn->setText("M");
    }
    else
    {
        ui->maxMin_Btn->setText("大写");
        ui->q_Btn->setText("q");
        ui->w_Btn->setText("w");
        ui->e_Btn->setText("e");
        ui->r_Btn->setText("r");
        ui->t_Btn->setText("t");
        ui->y_Btn->setText("y");
        ui->u_Btn->setText("u");
        ui->i_Btn->setText("i");
        ui->o_Btn->setText("o");
        ui->p_Btn->setText("p");
        ui->a_Btn->setText("a");
        ui->s_Btn->setText("s");
        ui->d_Btn->setText("d");
        ui->f_Btn->setText("f");
        ui->g_Btn->setText("g");
        ui->h_Btn->setText("h");
        ui->j_Btn->setText("j");
        ui->k_Btn->setText("k");
        ui->l_Btn->setText("l");
        ui->z_Btn->setText("z");
        ui->x_Btn->setText("x");
        ui->c_Btn->setText("c");
        ui->v_Btn->setText("v");
        ui->b_Btn->setText("b");
        ui->n_Btn->setText("n");
        ui->m_Btn->setText("m");
    }
}


void KeyBoard::on_shift_Btn_clicked()
{
    if(ui->shift_Btn->text() == "字符")
    {
        ui->shift_Btn->setText("数字");
        ui->Btn_1->setText("!");
        ui->Btn_2->setText("@");
        ui->Btn_3->setText("#");
        ui->Btn_4->setText("$");
        ui->Btn_5->setText("%");
        ui->Btn_6->setText("^");
        ui->Btn_7->setText("&&");
        ui->Btn_8->setText("*");
        ui->Btn_9->setText("(");
        ui->Btn_0->setText(")");
        ui->Btn_01->setText("_");
        ui->Btn_02->setText("+");
        ui->p2_Btn->setText("{");
        ui->p3_Btn->setText("}");
        ui->l2_Btn->setText(":");
        ui->m2_Btn->setText("<");
        ui->m3_Btn->setText(">");
        ui->m4_Btn->setText("?");
    }
    else
    {
        ui->shift_Btn->setText("字符");
        ui->Btn_1->setText("1");
        ui->Btn_2->setText("2");
        ui->Btn_3->setText("3");
        ui->Btn_4->setText("4");
        ui->Btn_5->setText("5");
        ui->Btn_6->setText("6");
        ui->Btn_7->setText("7");
        ui->Btn_8->setText("8");
        ui->Btn_9->setText("9");
        ui->Btn_0->setText("0");
        ui->Btn_01->setText("-");
        ui->Btn_02->setText("=");
        ui->p2_Btn->setText("[");
        ui->p3_Btn->setText("]");
        ui->l2_Btn->setText(";");
        ui->m2_Btn->setText(",");
        ui->m3_Btn->setText(".");
        ui->m4_Btn->setText("/");
    }
}
