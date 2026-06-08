#include <assert.h>
#include "scene.h"

// ============ Welcome Screen Layer ===================================

static Sprite_t *logo;

ITULayer      *Wlcm_Layer5;
ITUBackground *Wlcm_Background1;
ITUContainer  *Wlcm_logo_Container;
ITUContainer  *Wlcm_offset_Container;
ITUIcon       *Wlcm_logo_icon;

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 255};

static uint8_t frame_indx;
static uint8_t wlcm_logo_type = 0;

static uint8_t  finished = 0;

void Wlcm_finished_reset(){
    finished = 0;
}

void Wlcm_init(){

    if (!Wlcm_Layer5) {
        Wlcm_Layer5 = ituSceneFindWidget(&theScene, "Wlcm_Layer5");
        assert(Wlcm_Layer5);
    }

    if (!Wlcm_Background1) {
        Wlcm_Background1 = ituSceneFindWidget(&theScene, "Wlcm_Background1");
        assert(Wlcm_Background1);
        Wlcm_Background1->icon.widget.color.alpha = 0;   // 將黑色背景設成100%透明
    }

    if (!Wlcm_logo_Container) {

        if (wlcm_logo_type == 0) {
            logo = &rush_logo;
        }

        if (wlcm_logo_type == 1) {
            logo = &liv_logo;
        }

        if (wlcm_logo_type == 2) {
            logo = &momentum_logo;
        }

        Wlcm_logo_Container = ituSceneFindWidget(&theScene, "Wlcm_logo_Container");
        assert(Wlcm_logo_Container);

        ituWidgetSetPosition(Wlcm_logo_Container, logo->pos_x, logo->pos_y);
        Wlcm_logo_Container->widget.rect.width = logo->origin_width;
        Wlcm_logo_Container->widget.rect.height = logo->origin_height;
    }

    if (!Wlcm_offset_Container) {

        Wlcm_offset_Container = ituSceneFindWidget(&theScene, "Wlcm_offset_Container");
        assert(Wlcm_offset_Container);

        ituWidgetSetPosition(Wlcm_offset_Container, logo->posRect[0].offsetX, logo->posRect[0].offsetY);

        Wlcm_offset_Container->widget.rect.width = logo->posRect[0].width;
        Wlcm_offset_Container->widget.rect.height = logo->posRect[0].height;
    }

    if (!Wlcm_logo_icon) {
        Wlcm_logo_icon = ituSceneFindWidget(&theScene, "Wlcm_logo_icon");
        assert(Wlcm_logo_icon);

        Wlcm_logo_icon->widget.rect.width = logo->src_width;
        Wlcm_logo_icon->widget.rect.height = logo->src_height;

        Wlcm_logo_icon->widget.rect.x = -logo->posRect[0].x;
        Wlcm_logo_icon->widget.rect.y = -logo->posRect[0].y;
    }

}

static uint8_t Wlcm_logo_icon_first_loaded = 0;

uint8_t Is_Wlcm_logo_icon_first_loaded(){ // 開機第一次Load logo PNG動畫圖

    Wlcm_init();

    if (Wlcm_logo_icon->surf) {
        Wlcm_logo_icon_first_loaded = 1;
    } 

    return Wlcm_logo_icon_first_loaded;
}

void Wlcm_hide(){

    Wlcm_init(wlcm_logo_type);

    if (ituWidgetIsVisible(Wlcm_Layer5) == true) {

        // =========== Release Welcome Screen Layer =================
        if (Wlcm_logo_icon->surf) {
            ituDestroySurface(Wlcm_logo_icon->surf);
            Wlcm_logo_icon->surf = NULL;
        }

        Wlcm_logo_icon        = NULL;
        Wlcm_offset_Container = NULL;
        Wlcm_logo_Container   = NULL;

        ituWidgetSetVisible(Wlcm_Layer5, false);
        // =========== Release Welcome Screen Layer =================
    }

    finished = 1;
}

void Wlcm_show(uint8_t logo_type){

    wlcm_logo_type = logo_type;

    Wlcm_init(wlcm_logo_type);

    if (finished == 0) {

        // 確認 Wlcm_logo_icon 的 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Wlcm_logo_icon->surf == NULL) {
            ituIconLoadPngFile(Wlcm_logo_icon, logo->filePath);
        }

        // 開機動畫 從第0幀開始
        frame_indx = 0;

        // 透明度重置 (淡出效果)
        Wlcm_Background1->icon.widget.alpha = 255;

        ituWidgetSetVisible(Wlcm_Layer5, true);
    }

}

uint8_t Wlcm_play(){

    static uint32_t t_cnt;
    static uint8_t  fade_out_cnt;

    uint8_t last_frame_stay_time = 19; // 開機logo顯示最後一幀停留的時間 19 * 17ms = 323 ms 

    if ((Wlcm_Layer5 != NULL) && (ituWidgetIsVisible(Wlcm_Layer5) == true)) {

        // ========================= Play the turn ON animation  ====================================================================
        if (t_cnt % 2 == 0) {

            // 開機 logo 動畫幀顯示
            if (frame_indx < (logo->frames) ) {
                ituWidgetSetPosition(Wlcm_offset_Container, logo->posRect[frame_indx].offsetX, logo->posRect[frame_indx].offsetY);

                Wlcm_offset_Container->widget.rect.width  = logo->posRect[frame_indx].width;
                Wlcm_offset_Container->widget.rect.height = logo->posRect[frame_indx].height;

                Wlcm_logo_icon->widget.rect.x = -logo->posRect[frame_indx].x;
                Wlcm_logo_icon->widget.rect.y = -logo->posRect[frame_indx].y;

                finished = 0;
            }

            // 最後一幀停留顯示
            if (frame_indx < (logo->frames + last_frame_stay_time)) { // the last frame stay about 300ms

                if (frame_indx == (logo->frames + last_frame_stay_time) - 1) { // 最後一幀停留時間結束

                    fade_out_cnt = sizeof(fade_out_alpha_table); // 設置淡出效果 cnt
                }
                frame_indx++;
            }
        }
        // ========================= Play the turn ON animation  ====================================================================

        // ======================= Hide Welecome Screen (fade out effect) ===============================
        if (fade_out_cnt > 0) {
            fade_out_cnt--;

            Wlcm_Background1->icon.widget.alpha = fade_out_alpha_table[fade_out_cnt]; // 設定alpha->淡出效果

            if (fade_out_cnt == 0) { // 淡出結束

                // =========== Release Welcome Screen Layer =================
                if (Wlcm_logo_icon->surf) {
                    ituDestroySurface(Wlcm_logo_icon->surf);
                    Wlcm_logo_icon->surf = NULL;
                }

                Wlcm_logo_icon        = NULL;
                Wlcm_offset_Container = NULL;
                Wlcm_logo_Container   = NULL;

                ituWidgetSetVisible(Wlcm_Layer5, false);
                finished = 1;
                // =========== Release Welcome Screen Layer =================

            }
        }
        // ======================= Hide Welecome Screen (fade out effect) ===============================

    }
    t_cnt++;

    return finished;
}
// ============ Welcome Screen Layer ===================================
