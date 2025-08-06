#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <QMainWindow>
#include <QScreen>
#include <QMouseEvent>

namespace Ui {
class KeyBoard;
}

class KeyBoard : public QMainWindow
{
    Q_OBJECT

public:
    explicit KeyBoard(QWidget *parent = nullptr);
    ~KeyBoard();

public slots:

signals:


private slots:


    void on_Btn_1_clicked();

    void on_Btn_2_clicked();

    void on_Btn_3_clicked();

    void on_Btn_4_clicked();

    void on_Btn_5_clicked();

    void on_Btn_6_clicked();

    void on_Btn_7_clicked();

    void on_Btn_8_clicked();

    void on_Btn_9_clicked();

    void on_Btn_0_clicked();

    void on_Btn_01_clicked();

    void on_Btn_02_clicked();

    void on_backspace_clicked();

    void on_q_Btn_clicked();

    void on_w_Btn_clicked();

    void on_e_Btn_clicked();

    void on_r_Btn_clicked();

    void on_t_Btn_clicked();

    void on_y_Btn_clicked();

    void on_u_Btn_clicked();

    void on_i_Btn_clicked();

    void on_o_Btn_clicked();

    void on_p_Btn_clicked();

    void on_p2_Btn_clicked();

    void on_p3_Btn_clicked();

    void on_a_Btn_clicked();

    void on_s_Btn_clicked();

    void on_d_Btn_clicked();

    void on_f_Btn_clicked();

    void on_g_Btn_clicked();

    void on_h_Btn_clicked();

    void on_j_Btn_clicked();

    void on_k_Btn_clicked();

    void on_l_Btn_clicked();

    void on_l2_Btn_clicked();

    void on_l3_Btn_clicked();

    void on_enter_clicked();

    void on_shift_Btn_clicked();

    void on_z_Btn_clicked();

    void on_x_Btn_clicked();

    void on_c_Btn_clicked();

    void on_v_Btn_clicked();

    void on_b_Btn_clicked();

    void on_n_Btn_clicked();

    void on_m_Btn_clicked();

    void on_m2_Btn_clicked();

    void on_m3_Btn_clicked();

    void on_m4_Btn_clicked();

    void on_maxMin_Btn_clicked();

private:
    Ui::KeyBoard *ui;

    bool dragging;  // 是否正在拖动

    QPoint dragStartPos;  // 鼠标按下的位置

protected:

    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            dragging = true;
            dragStartPos = event->pos();  // 记录鼠标按下的位置
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (dragging) {
            move(event->globalPos() - dragStartPos);  // 移动窗口到新的位置
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        dragging = false;
        if (dragging) {
            move(event->globalPos() - dragStartPos);  // 移动窗口到新的位置
        }
    }
};

#endif // KEYBOARD_H
