#include <assert.h>
#include "scene.h"

/* widgets:
Ld_Layer15
Ld_Background1
Ld_Ellipsis_Container
*/

// ============================= Loading Layer 15 ==========================================
ITULayer      *Ld_Layer15;
ITUBackground *Ld_Background1;

ITUContainer  *Ld_Ellipsis_Container;
ITUIcon       *Ld_Ellipsis_dot_Icon[3];

static uint8_t assist_level_chk = 0xFF;
static uint8_t step_idx = 0;

static void Ld_init(){

    if (!Ld_Layer15) {
        Ld_Layer15 = ituSceneFindWidget(&theScene, "Ld_Layer15");
        assert(Ld_Layer15);
    }

    if (!Ld_Background1) {
        Ld_Background1 = ituSceneFindWidget(&theScene, "Ld_Background1");
        assert(Ld_Background1);

        Ld_Background1->icon.widget.color.alpha = 180;   // 將黑色背景設成70%透明
    }
}

static void Ld_Ellipsis_init(uint8_t assist_level){

    if (!Ld_Ellipsis_Container) {
        Ld_Ellipsis_Container = ituSceneFindWidget(&theScene, "Ld_Ellipsis_Container");
        assert(Ld_Ellipsis_Container);

        //ituWidgetSetPosition(Ld_Ellipsis_Container, 240, 320);
    }

    // 初始化7個助力等級dot Icon樣版
    for (int i = 0; i < 7; i++) {
        if (!Rd_Ellipsis_tmpl_dot_Icon[i]) {
            uint8_t icon_name[30];
            sprintf(icon_name, "Rd_Ellipsis_tmpl_dot_Icon_%d", i);
            Rd_Ellipsis_tmpl_dot_Icon[i] = ituSceneFindWidget(&theScene, icon_name);
            assert(Rd_Ellipsis_tmpl_dot_Icon[i]);
            Rd_Ellipsis_tmpl_dot_Icon[i]->widget.color.alpha = 0x4D; // 透明度調整成30%
        }
    }

    // 如果 助力等級 切換
    if (assist_level_chk != assist_level) {
        assist_level_chk = assist_level;

        // dots 如果已經存在 先釋放掉
        if (Ld_Ellipsis_dot_Icon[2]) {
            Ld_Ellipsis_Container->widget.tree.child->sibling->sibling = NULL;
            free(Ld_Ellipsis_dot_Icon[2]);
            Ld_Ellipsis_dot_Icon[2] = NULL;
        }

        if (Ld_Ellipsis_dot_Icon[1]) {
            Ld_Ellipsis_Container->widget.tree.child->sibling = NULL;
            free(Ld_Ellipsis_dot_Icon[1]);
            Ld_Ellipsis_dot_Icon[1] = NULL;
        }

        if (Ld_Ellipsis_dot_Icon[0]) {
            Ld_Ellipsis_Container->widget.tree.child = NULL;
            free(Ld_Ellipsis_dot_Icon[0]);
            Ld_Ellipsis_dot_Icon[0] = NULL;
        }

        // 依照 assist_level 複製3個新的
        for (int i = 0; i < 3; i++) {
            uint8_t name[50];
            sprintf(name, "Ld_Ellipsis_dot_Icon_%d", i);
            ituIconClone((ITUWidget*)Rd_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Ld_Ellipsis_dot_Icon[i]);
            ituWidgetSetName(Ld_Ellipsis_dot_Icon[i], name);
            ituWidgetAdd(Ld_Ellipsis_Container, Ld_Ellipsis_dot_Icon[i]);
        }

        // dot 調整到 正確位置
        if (Ld_Ellipsis_dot_Icon[0]) Ld_Ellipsis_dot_Icon[0]->widget.rect.x = 0;
        if (Ld_Ellipsis_dot_Icon[1]) Ld_Ellipsis_dot_Icon[1]->widget.rect.x = 23;
        if (Ld_Ellipsis_dot_Icon[2]) Ld_Ellipsis_dot_Icon[2]->widget.rect.x = 45;
    }
}

static void Ld_Ellipsis_goto(uint8_t step){

    step = step % 5;

    if (step == 0) {
        Ld_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
    }
    if (step == 1) {
        Ld_Ellipsis_dot_Icon[0]->widget.color.alpha = 0xFF;
        Ld_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
    }
    if (step == 2) {
        Ld_Ellipsis_dot_Icon[0]->widget.color.alpha = 0xFF;
        Ld_Ellipsis_dot_Icon[1]->widget.color.alpha = 0xFF;
        Ld_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
    }
    if (step == 3) {
        Ld_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[1]->widget.color.alpha = 0xFF;
        Ld_Ellipsis_dot_Icon[2]->widget.color.alpha = 0xFF;
    }
    if (step == 4) {
        Ld_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
        Ld_Ellipsis_dot_Icon[2]->widget.color.alpha = 0xFF;
    }
}

uint8_t Is_Loading_ui_show(){
    Ld_init();
    return ituWidgetIsVisible(Ld_Layer15);
}

void Ld_hide(){

    if (Is_Loading_ui_show() == true) {
        ituWidgetSetVisible(Ld_Layer15, false);
    }
}

void Ld_show(uint8_t assist_level){

    if (Is_Loading_ui_show() == false) {
        ituWidgetSetVisible(Ld_Layer15, true);
        Ld_Ellipsis_init(assist_level);
        step_idx = 0;
        Ld_Ellipsis_goto(step_idx);
    }
}

void Ld_ui_process(uint8_t assist_level){

    static uint32_t t_cnt;
    t_cnt++;

    //初始化UI物件
    Ld_init(); 
    Ld_Ellipsis_init(assist_level);

    if (Is_Loading_ui_show() == true) {
        //================ dot Ellipsis ================================
        if (t_cnt % 6 == 0) { // 100 ms
            Ld_Ellipsis_goto(step_idx);
            step_idx++;
        }
        //================ dot Ellipsis ================================
    }
}
// ============================= Loading Layer 15 ==========================================
