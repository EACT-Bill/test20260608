#include <assert.h>
#include "scene.h"
/* widgets:
Etb_Layer18
Etb_Background1
Etb_Ellipsis_Sprite1
Etb_Ellipsis_Sprite1_Icon5
Etb_Ellipsis_Sprite1_Icon4
Etb_Ellipsis_Sprite1_Icon3
Etb_Ellipsis_Sprite1_Icon2
Etb_Ellipsis_Sprite1_Icon1
Etb_Status_Text2
Etb_Mode_Text1
Etb_Main_Icon1
*/
ITULayer *Etb_Layer18;

ITUText *Etb_Mode_Text1   = NULL;
ITUText *Etb_Status_Text2 = NULL;

uint8_t Is_ETB_ui_show(){

    if (!Etb_Layer18) {
        Etb_Layer18 = ituSceneFindWidget(&theScene, "Etb_Layer18");
        assert("Etb_Layer18");
    }

    return ituWidgetIsVisible(Etb_Layer18);
}

void Etb_Layer18_init(){

    if (!Etb_Layer18) {
        Etb_Layer18 = ituSceneFindWidget(&theScene, "Etb_Layer18");
        assert(Etb_Layer18);
    }

    if (!Etb_Mode_Text1) {
        Etb_Mode_Text1 = ituSceneFindWidget(&theScene, "Etb_Mode_Text1");
        assert(Etb_Mode_Text1);
    }
    ituTextSetString_SemiBold(Etb_Mode_Text1, "E-TUBE");

    if (!Etb_Status_Text2) {
        Etb_Status_Text2 = ituSceneFindWidget(&theScene, "Etb_Status_Text2");
        assert(Etb_Status_Text2);
    }
}

void Etb_ui_show() {

    Etb_Layer18_init();

    ituWidgetSetVisible(Etb_Layer18, true);
}


void Etb_ui_hide() {

    Etb_Layer18_init();

    ituWidgetSetVisible(Etb_Layer18, false);
}

