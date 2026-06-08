#include <assert.h>
#include "scene.h"

/* widgets:
Rr_Layer13
Rr_Background1
Rr_iconNpx_Container
Rr_iconNpx_offset_Container
Rr_iconNpx_icon
*/

ITULayer      *Rr_Layer13;
ITUBackground *Rr_Background1;

ITUContainer *Rr_iconNpx_Container;
ITUContainer *Rr_iconNpx_offset_Container;
ITUIcon      *Rr_iconNpx_icon;

ITUContainer *Rr_points_icon_Container;

ITUContainer *Rr_Top_Gradient_Container;
ITUContainer *Rr_Down_Gradient_Container;

ITUContainer *Rr_SideBar_Container;

ITUContainer *Rr_dots_Container[8];

ITUBackground *Rr_Top_Gradient_Background;
ITUBackground *Rr_Down_Gradient_Background;

uint8_t radar_show;
uint8_t radar_show_delay;

void Rr_Layer_init(){

    if (!Rr_Layer13) {
        Rr_Layer13 = ituSceneFindWidget(&theScene, "Rr_Layer13");
        assert(Rr_Layer13);
    }

    if (!Rr_Background1) {
        Rr_Background1 = ituSceneFindWidget(&theScene, "Rr_Background1");
        assert(Rr_Background1);

        Rr_Background1->icon.widget.color.alpha = 0;  // 將背景設成100%透明
    }

    if (!Rr_iconNpx_Container) {
        Rr_iconNpx_Container = ituSceneFindWidget(&theScene, "Rr_iconNpx_Container");
        assert(Rr_iconNpx_Container);
    }

    if (!Rr_points_icon_Container) {
        Rr_points_icon_Container = ituSceneFindWidget(&theScene, "Rr_points_icon_Container");
        assert(Rr_points_icon_Container);

        Rr_points_icon_Container->widget.alpha = 190;
    }

    //===== SideBar =====
    if (!Rr_SideBar_Container) {
        ituIconClone((ITUWidget*)Rr_iconNpx_Container, (ITUWidget**)&Rr_SideBar_Container);
        ituWidgetSetName(Rr_SideBar_Container, "Rr_SideBar_Container");
        ituWidgetAdd(Rr_Background1, Rr_SideBar_Container);

        //ituWidgetToTop(Rr_SideBar_Container);
    }

    //===== Dot ========
    if (!Rr_dots_Container[0]) {

        for (int i = 0; i < 8; i++) {
            if (!Rr_dots_Container[i]) {
                uint8_t widget_name[30];
                sprintf(widget_name, "Rr_dots_Container_%d", i);

                ituIconClone((ITUWidget*)Rr_points_icon_Container, (ITUWidget**)&Rr_dots_Container[i]);
                ituWidgetSetName(Rr_dots_Container[i], widget_name);
                ituWidgetAdd(Rr_Background1, Rr_dots_Container[i]);

                ituWidgetSetPosition(Rr_dots_Container[i], 217, 320);
                Rr_dots_Container[i]->widget.rect.width  = 18;
                Rr_dots_Container[i]->widget.rect.height = 18;
            }
        }

    }

    //===== 上漸層 =====
    if (!Rr_Top_Gradient_Background) {
        Rr_Top_Gradient_Background = ituSceneFindWidget(&theScene, "Rr_Top_Gradient_Background");
        assert(Rr_Top_Gradient_Background);
        ituWidgetToBottom(Rr_Top_Gradient_Background);
    }

    //===== 下漸層 =====
    if (!Rr_Down_Gradient_Background) {
        Rr_Down_Gradient_Background = ituSceneFindWidget(&theScene, "Rr_Down_Gradient_Background");
        assert(Rr_Down_Gradient_Background);
        ituWidgetToBottom(Rr_Down_Gradient_Background);
    }


}

uint8_t Is_Radar_Layer_show(){ // 確認 Radar Layer 畫面顯示中

    if (!Rr_Layer13) {
        Rr_Layer13 = ituSceneFindWidget(&theScene, "Rr_Layer13");
        assert(Rr_Layer13);
    }

    return ituWidgetIsVisible(Rr_Layer13);
}


void Rr_hide(){

    Rr_Layer_init();

    ituWidgetSetPosition(Rr_Top_Gradient_Background, 240, 320);
    ituWidgetSetVisible(Rr_Top_Gradient_Background, false);

    ituWidgetSetPosition(Rr_Down_Gradient_Background, 240, 320);
    ituWidgetSetVisible(Rr_Down_Gradient_Background, false);

    destroy_container_icon(Rr_SideBar_Container);

    for (int i = 0; i < 8; i++) {
        destroy_Internal_container_icon(Rr_dots_Container[i]);
    }

    ituWidgetSetVisible(Rr_Layer13, false);

    printf("Rr_hide\n");

    radar_show = false;
}


void Rr_show(){

    Rr_Layer_init();

    //===== SideBar =====
    extractIcon_toContainer_fromSprite_byIndex(Rr_SideBar_Container, radar_side_bar, 0); //  0: radarSideBar_01_background.png

    Rr_SideBar_Container->widget.rect.x = 217;
    Rr_SideBar_Container->widget.rect.y = 35;

    Rr_SideBar_Container->widget.rect.width = 18;
    Rr_SideBar_Container->widget.rect.height = 250;

    if (radar_show == false) {
        radar_show_delay = 10;
        radar_show = true;
    }

    printf("Rr_show\n");

}

void set_Radar_Alarm_Gradient_visible(uint8_t enable){

    if (enable) {
        //===== 上漸層 =====
        ituWidgetSetVisible(Rr_Top_Gradient_Background, true);
        ituWidgetSetPosition(Rr_Top_Gradient_Background, 0, 0);

        //===== 下漸層 =====
        ituWidgetSetVisible(Rr_Down_Gradient_Background, true);
        ituWidgetSetPosition(Rr_Down_Gradient_Background, 0, 224);
    } else {
        ituWidgetSetPosition(Rr_Top_Gradient_Background, 240, 320);
        ituWidgetSetVisible(Rr_Top_Gradient_Background, false);

        ituWidgetSetPosition(Rr_Down_Gradient_Background, 240, 320);
        ituWidgetSetVisible(Rr_Down_Gradient_Background, false);
    }

}

void Refresh_RadarData(UIRadarData_t radar){

    // 確認是否需要顯示 Level 1 的警報 上下高亮紅色漸層
    static uint8_t radar_alarm_chk;

    if (radar.visible == true) {

        for (int i = 0; i < 8; i++) {
            uint8_t radar_alarm_level = radar.obj[i].alarm_lvl;
            uint8_t object_dist = radar.obj[i].dist_m;

            if (radar_alarm_level >= 1 && radar_alarm_level <= 3) {
                // 依照 偵測物件的警報等級 載入對應顏色之dot
                extract_InternalIcon_toContainer_fromSprite_byIndex(Rr_dots_Container[i], radar_points, radar_alarm_level - 1);

                // 計算 物件距離本體的距離 0 ~ 200 (公尺) -> 0 ~ 213 (y_pos) 
                Rr_dots_Container[i]->widget.rect.y = 53 + (object_dist * 213) / 200;

                //printf("Rr_dots_Container [%d] -> lv%d\n", i, radar_alarm_level);
            } else {
                // 0xF 或不等於 LV1~LV3 把 dot 移到畫面外  (直接Release 有機率造成死當)
                Rr_dots_Container[i]->widget.rect.y = 320;
            }
        }

        if (radar.alarm != radar_alarm_chk) {
            radar_alarm_chk = radar.alarm;
            set_Radar_Alarm_Gradient_visible(radar.alarm);
        }
    }

    // 確認雷達Layer是否要顯示
    static uint8_t radar_visible_chk;

    if (radar_visible_chk != radar.visible) {

        if (radar.visible == true)       Rr_show();
        else if (radar.visible == false) {
            Rr_hide();
            radar_alarm_chk = 0xFF;
        }

        radar_visible_chk = radar.visible;
    }

}


void Rr_ui_process(){

    Rr_Layer_init();

    // 延遲顯示處理 ( 外部圖檔載入 需要時間
    if (radar_show == true) {

        if (radar_show_delay == 0) {  // 延遲結束 顯示 Rr_Layer13

            if (ituWidgetIsVisible(Rr_Layer13) == false) {
                ituWidgetSetVisible(Rr_Layer13, true);
            }

            radar_show = false;
        } else if (radar_show_delay > 0) {
            radar_show_delay--;
        }

    }

    Rr_SideBar_Container->widget.alpha = 190;
}
