/* move.c
 * Agent movement based on Ising NN spontaneous dynamics
 */

#include <math.h>
#include "brain.h"

// 旋回1回あたりの基本角度（必要に応じて調整してください）
#define ALPHA (M_PI / 4) 

/* 10回のメトロポリス更新（ボタンの連打）を1ステップとしてエージェントを動かす
 * x, y, theta: エージェントの状態（位置と向き）
 * 戻り値: 移動したら1、左右どちらも一度も押されなければ0
 */
int move_agent(double *x, double *y, double *theta, double *inputs) {
    int l_press_count = 0; // 左ボタンが押された回数 (spin == 1)
    int r_press_count = 0; // 右ボタンが押された回数 (spin == 1)

    // 10回のメトロポリス更新（10回のチャンス）
    for (int k = 0; k < N_MC_PER_STEP; k++) {
        set_input(inputs);
        metropolis_sweep();

        // スピンが 1（活性化）なら「ボタンが押された」とみなしてカウント
        if (spin[IDX_L] == 1) {
            l_press_count++;
        }
        if (spin[IDX_R] == 1) {
            r_press_count++;
        }
    }

    // 【ルール1】どっちも10回のうち一度も押されなかったら動かない
    if (l_press_count == 0 && r_press_count == 0) {
        return 0; 
    }

    // 【ルール2＆3】押された回数の差で旋回角度が決まる
    // 💡 左右どちらも同じ回数（例: どっちも10回）押されたら、
    //     差が 0 になるので delta_theta = 0 となり「直進」します！
    double delta_theta = (l_press_count - r_press_count) * ALPHA;

    // 状態の更新
    *theta += delta_theta;
    *x += cos(*theta)*3;
    *y += sin(*theta)*3;

    return 1; // 移動成功
}