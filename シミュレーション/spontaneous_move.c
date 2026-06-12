/* move.c
 * 1000ステップのループでエージェントを動かすメインプログラム
 */

#include <stdio.h>
#include "brain.h"

// step.c にある move_agent 関数を呼び出すための宣言
int move_agent(double *x, double *y, double *theta);

#define TOTAL_STEPS 1000 // 反復するステップ数

int main(void) {

    init_weights();
    init_spins();

    // 1. エージェントの初期状態（初期位置 x=0, y=0, 向き theta=0）
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;

    // データのヘッダーをCSV形式で出力（Pythonでのプロットを楽にするため）
    printf("step,x,y,theta\n");
    printf("0,%f,%f,%f\n", x, y, theta);

    // 2. 1000ステップの反復ループ
    for (int t = 1; t <= TOTAL_STEPS; t++) {
        
        // step.c のロジックを実行して、エージェントを1ステップ進める
        //（内部でメトロポリス更新が10回走り、ボタンのカウントが行われます）
        move_agent(&x, &y, &theta);

        // 毎ステップごとの位置と向きをリアルタイムに出力
        printf("%d,%f,%f,%f\n", t, x, y, theta);
    }

    return 0;
}