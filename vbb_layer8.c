#include <assert.h>
#include "scene.h"

// ============ Vertical Battery Bar ==================================
ITULayer      *Vbb_Layer8;
ITUBackground *Vbb_Background1;
ITUContainer  *Vbb_img_Container;
ITUIcon       *Vbb_img_icon;
ITUText       *Vbb_Text1;
ITUText       *Vbb_Text2;  // 確認字型是否異常用

static uint8_t frame_indx;
static uint8_t frame_stay_indx;
static uint8_t battery_level;

static uint8_t Vbb_lowPower_enable;

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 255};

static uint8_t It_nearly_finished = 0;

static uint8_t finished = 0;

static uint8_t static_show_frame_cnt;  // 電量bar 靜待顯示時間
static uint8_t image_loading_cnt;      // 電量bar圖資 載入時間

void Vbb_RestFinished() {
    finished = 0;
}

uint8_t get_vbb_nearly_finished() {
    return It_nearly_finished;
}

void Vbb_init() {
    if (!Vbb_Layer8) {
        Vbb_Layer8 = ituSceneFindWidget(&theScene, "Vbb_Layer8");
        assert(Vbb_Layer8);
    }

    if (!Vbb_Background1) {
        Vbb_Background1 = ituSceneFindWidget(&theScene, "Vbb_Background1");
        assert(Vbb_Background1);

        Vbb_Background1->icon.widget.color.alpha = 0;  // 將黑色背景設成100%透明
    }

    if (!Vbb_Text1) {
        Vbb_Text1 = ituSceneFindWidget(&theScene, "Vbb_Text1");
        assert(Vbb_Text1);

        // 確認字型是否異常用
        ituTextClone((ITUWidget *)Vbb_Text1, (ITUWidget **)&Vbb_Text2);
        ituWidgetSetName(Vbb_Text2, "Vbb_Text2");
        ituWidgetAdd(Vbb_Background1, Vbb_Text2);

        ituWidgetSetPosition(Vbb_Text2, 240, 320);
    }

    if (!Vbb_img_Container) {
        Vbb_img_Container = ituSceneFindWidget(&theScene, "Vbb_img_Container");
        assert(Vbb_img_Container);
    }

    if (!Vbb_img_icon) {
        Vbb_img_icon = ituSceneFindWidget(&theScene, "Vbb_img_icon");
        assert(Vbb_img_icon);
    }
}

void Vbb_hide() {
    Vbb_init();

    if (ituWidgetIsVisible(Vbb_Layer8) == true) {
        // =========== Release Welcome Screen Layer =================
        if (Vbb_img_icon->surf) {
            ituDestroySurface(Vbb_img_icon->surf);
            Vbb_img_icon->surf = NULL;
        }

        Vbb_img_icon      = NULL;
        Vbb_img_Container = NULL;

        ituWidgetSetVisible(Vbb_Layer8, false);
        // =========== Release Welcome Screen Layer =================
    }

    finished = 1;
}

void Vbb_show(uint8_t batt_level, uint8_t assist_level) {
    if (batt_level <= 100)
        frame_stay_indx = batt_level / 4;  //  0 ~ 100 -> 0 ~ 25
    else
        frame_stay_indx = 0;               //  101 ~ 255 -> 0

    battery_level = batt_level;

    Vbb_init();

    if (finished == 0) {
        // 確認 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Vbb_img_icon->surf == NULL) {
            ituIconLoadPngFile(Vbb_img_icon, "B:/image/bat_bar_vertical.png");
        }

        // 透明度重置 (淡出效果)
        Vbb_Background1->icon.widget.alpha = 255;

        if (batt_level > 16 && batt_level <= 100) {
            Vbb_lowPower_enable = 0;
        }
        else {
            Vbb_lowPower_enable = 1;  // 紅色電量條 顯示條件 電量 <= 16 %
        }

        // 標題修改成當下電量百分比
        uint8_t bat_str[10];
        if (batt_level > 100) {
            sprintf(bat_str, "-- %%", batt_level);
            frame_stay_indx = 0;
        }
        else {
            sprintf(bat_str, "%d%%", batt_level);
        }
        ituTextSetString_SemiBold(Vbb_Text1, bat_str);

        // 修改剩餘里程 文字顏色
        Vbb_Text1->widget.color = *color_assist[assist_level];

        // 開機動畫 從第0幀開始
        frame_indx = 0;

        ituWidgetSetVisible(Vbb_Layer8, true);
    }
}

static void set_battery_sprite_byIndex(uint8_t index) {
    uint8_t i;
    uint8_t j;

    if (index >= 1 && index <= 3) {
        if (Vbb_lowPower_enable) {
            index += 24;
        }
    }

    j = index % 4;
    i = index / 4;

    if (Vbb_img_icon) {
        Vbb_img_icon->widget.rect.x = -j * (Vbb_img_Container->widget.rect.width);
        Vbb_img_icon->widget.rect.y = -i * (Vbb_img_Container->widget.rect.height);
    }
}

uint8_t Vbb_play() {
    static uint32_t t_cnt;
    static uint8_t  fade_out_cnt;

    uint8_t last_frame_stay_time = 18;                 // 開機logo顯示最後一幀停留的時間  預設: 18 * 34ms = 612 ms

    if (battery_level <= 64 || battery_level > 100) {  // 最短顯示 49 * 34ms = 1.6s
        last_frame_stay_time = 49 - frame_stay_indx;
    }

    if ((Vbb_Layer8 != NULL) && (ituWidgetIsVisible(Vbb_Layer8) == true)) {
        // 確認字型是否異常用
        ituTextSetString(Vbb_Text2, get_str_by_index(t_cnt % 100, LANG_ZH));

        // ========================= Play the vertical battery animation  ==============================================
        if (t_cnt % 2 == 0) {  // 一幀 34ms

            if (frame_stay_indx == 0) {
                set_battery_sprite_byIndex(0);
            }

            // 垂直 電池動畫 幀顯示
            if (frame_indx < frame_stay_indx) {
                set_battery_sprite_byIndex(frame_indx);

                finished = 0;
            }

            // 最後一幀停留顯示
            if (frame_indx < (frame_stay_indx + last_frame_stay_time)) {           // the last frame stay about 300ms

                if (frame_indx == (frame_stay_indx + last_frame_stay_time) - 1) {  // 最後一幀停留時間結束

                    fade_out_cnt       = sizeof(fade_out_alpha_table);             // 設置淡出效果 cnt
                    It_nearly_finished = 1;
                }
                frame_indx++;
            }
        }
        // ========================= Play the vertical battery animation  ==============================================

        // ======================= Hide Welecome Screen (fade out effect) ===============================
        if (fade_out_cnt > 0) {
            fade_out_cnt--;

            Vbb_Background1->icon.widget.alpha = fade_out_alpha_table[fade_out_cnt];  // 設定alpha->淡出效果

            if (fade_out_cnt == 0) {                                                  // 淡出結束

                // =========== Release Welcome Screen Layer =================
                if (Vbb_img_icon->surf) {
                    ituDestroySurface(Vbb_img_icon->surf);
                    Vbb_img_icon->surf = NULL;
                }

                Vbb_img_icon      = NULL;
                Vbb_img_Container = NULL;

                ituWidgetSetVisible(Vbb_Layer8, false);
                finished = 1;
                // =========== Release Welcome Screen Layer =================
            }
        }
        // ======================= Hide Welecome Screen (fade out effect) ===============================
    }

    t_cnt++;
    return finished;
}

// 設定 圖資讀取延遲時間
void set_Vbb_loading_time(uint8_t loading_cnt) {
    image_loading_cnt = loading_cnt;
}

// 確認 圖資是否讀取完成
uint8_t Is_Vbb_Image_loading_finished() {
    if (image_loading_cnt > 0) {
        image_loading_cnt--;
        return 0;
    }
    else if (image_loading_cnt == 0) {
        return 1;
    }
}

// 電量bar 靜態顯示(不跑動畫)
void Vbb_show_static(uint8_t batt_level, uint8_t assist_level, uint16_t show_cnt) {
    if (batt_level <= 100)
        frame_stay_indx = (batt_level / 4) > 0 ? ((batt_level / 4) - 1) : 0;  //  100 ~ 0 -> 24 ~ 0
    else
        frame_stay_indx = 0;                                                  //  101 ~ 255 -> 0

    battery_level = batt_level;

    Vbb_init();

    // 確認 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
    if (Vbb_img_icon->surf == NULL) {
        ituIconLoadPngFile(Vbb_img_icon, "B:/image/bat_bar_vertical.png");
    }

    // 透明度重置 (淡出效果)
    Vbb_Background1->icon.widget.alpha = 255;

    if (batt_level > 16 && batt_level <= 100) {
        Vbb_lowPower_enable = 0;
    }
    else {
        Vbb_lowPower_enable = 1;  // 紅色電量條 顯示條件 電量 <= 16 %
    }

    // 標題修改成當下電量百分比
    uint8_t bat_str[10];
    if (batt_level > 100) {
        sprintf(bat_str, "-- %%", batt_level);
        frame_stay_indx = 0;
    }
    else {
        sprintf(bat_str, "%d%%", batt_level);
    }
    ituTextSetString_SemiBold(Vbb_Text1, bat_str);

    // 修改剩餘里程 文字顏色
    Vbb_Text1->widget.color = *color_assist[assist_level];

    // 直接顯示指定電量bar
    set_battery_sprite_byIndex(frame_stay_indx);

    ituWidgetSetVisible(Vbb_Layer8, true);

    static_show_frame_cnt = show_cnt;  // 顯示 show_cnt * 17ms
}

// 確認設定 電量bar的靜態 顯示 是否完成
uint8_t Is_Vbb_show_static_finished() {
    if (static_show_frame_cnt > 0) {
        static_show_frame_cnt--;
        return 0;
    }
    else if (static_show_frame_cnt == 0) {
        return 1;
    }
}
// ============ Vertical Battery Bar ==================================
