// 学籍番号：
// 氏名：
// 使用した前景画像：player.png（自作）
// 使用した背景画像：background.jpg（自作）
//
// 前景画像について
// ① 著作権者：自分
// ② 入手元：自作

#include "DxLib.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // ウィンドウモードで起動
    ChangeWindowMode(TRUE);

    // DXライブラリ初期化
    if (DxLib_Init() == -1) {
        return -1;
    }

    // 描画先を裏画面に設定（ちらつき防止）
    SetDrawScreen(DX_SCREEN_BACK);

    // -----------------------------------------------
    // 課題1・課題2 共通：画像の読み込み
    // -----------------------------------------------

    // 前景画像（課題1で動かすキャラクター）
    int hForeground = LoadGraph("player.png");

    // 背景画像（課題2で追加）
    int hBackground = LoadGraph("background.jpg");

    // 前景画像の初期座標
    int x = 320;
    int y = 240;

    // 1フレームあたりの移動量
    int speed = 4;

    // -----------------------------------------------
    // メインループ
    // while (ProcessMessage() == 0) の形を使う
    // -----------------------------------------------
    while (ProcessMessage() == 0) {

        // ESCキーが押されたら終了
        if (CheckHitKey(KEY_INPUT_ESCAPE)) {
            break;
        }

        // -----------------------------------------------
        // 課題1：矢印キーで前景画像の座標を変える
        // -----------------------------------------------
        if (CheckHitKey(KEY_INPUT_UP)) {
            y -= speed;  // 上キー：y座標を減らす（上に移動）
        }
        if (CheckHitKey(KEY_INPUT_DOWN)) {
            y += speed;  // 下キー：y座標を増やす（下に移動）
        }
        if (CheckHitKey(KEY_INPUT_LEFT)) {
            x -= speed;  // 左キー：x座標を減らす（左に移動）
        }
        if (CheckHitKey(KEY_INPUT_RIGHT)) {
            x += speed;  // 右キー：x座標を増やす（右に移動）
        }

        // -----------------------------------------------
        // 発展課題（任意）：画面外に出ないように移動範囲を制限
        // -----------------------------------------------
        // 画面サイズ（デフォルト 640x480）を基準に制限
        if (x < 0)   x = 0;
        if (y < 0)   y = 0;
        if (x > 600) x = 600;
        if (y > 440) y = 440;

        // -----------------------------------------------
        // 毎フレームの再描画処理
        // -----------------------------------------------

        // 画面を消去（これを入れないと前フレームの画像が残り続ける）
        ClearDrawScreen();

        // -----------------------------------------------
        // 課題2：背景を先に描く → 前景をその上に描く
        // （描画順が重要：背景 → 前景の順）
        // -----------------------------------------------

        // 背景画像を固定位置（0, 0）に描画
        DrawGraph(0, 0, hBackground, FALSE);

        // 前景画像を現在の座標に描画（透過あり）
        DrawGraph(x, y, hForeground, TRUE);

        // 裏画面を表画面に反映（画面更新）
        ScreenFlip();
    }

    // DXライブラリ終了処理
    DxLib_End();

    return 0;
}
